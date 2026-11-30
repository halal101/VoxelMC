#include <voxelmc/core/engine.hpp>

#include <gtest/gtest.h>

#include <array>
#include <atomic>
#include <cmath>
#include <fstream>
#include <limits>
#include <vector>

using namespace voxelmc;

TEST(Config, RejectsInvalidValues) {
    EngineConfig config;
    config.workers = 0;
    EXPECT_FALSE(validate_config(config));
    config.workers = 2;
    config.tick_seconds = std::numeric_limits<double>::quiet_NaN();
    EXPECT_FALSE(validate_config(config));
}
TEST(Engine, FixedTicksAndBoundedCatchup) {
    Engine engine({1, 16, 0.01, 4});
    std::vector<EngineState> states;
    engine.events().subscribe([&](auto event) { states.push_back(event.state); });
    EXPECT_THROW(engine.jobs(), std::logic_error);
    engine.start();
    EXPECT_THROW(engine.start(), std::logic_error);
    int ticks = 0;
    auto frame = engine.advance(
        0.025,
        [&](double dt) {
            EXPECT_EQ(dt, 0.01);
            ++ticks;
        },
        [](double alpha) { EXPECT_NEAR(alpha, 0.5, 1e-10); });
    EXPECT_EQ(ticks, 2);
    EXPECT_EQ(frame.ticks, 2);
    frame = engine.advance(1, [](double) {}, [](double) {});
    EXPECT_LE(frame.ticks, 4);
    EXPECT_NEAR(frame.dropped_seconds, 0.96, 1e-10);
    EXPECT_LT(frame.interpolation, 1.0);
    EXPECT_THROW(engine.advance(-1, {}, {}), std::invalid_argument);
    engine.stop();
    engine.stop();
    EXPECT_EQ(states, (std::vector{EngineState::running, EngineState::stopped}));
    engine.start();
    engine.stop();
}
TEST(Events, MutationDuringDispatchUsesSnapshot) {
    EventBus<int> events;
    int calls = 0;
    EventBus<int>::Token token{};
    token = events.subscribe([&](int value) {
        calls += value;
        events.unsubscribe(token);
        events.subscribe([&](int) { calls += 10; });
    });
    events.dispatch(2);
    EXPECT_EQ(calls, 2);
    events.dispatch(2);
    EXPECT_EQ(calls, 12);
}
TEST(Jobs, DependenciesExceptionsAndDrain) {
    JobSystem jobs(2);
    std::atomic<int> value = 0;
    const auto first = jobs.submit([&](std::stop_token) { value = 7; });
    const std::array dependencies{first};
    auto second = jobs.submit(
        [&](std::stop_token) {
            EXPECT_EQ(value.load(), 7);
            ++value;
        },
        JobPriority::urgent, dependencies);
    second.get();
    EXPECT_EQ(value.load(), 8);
    const auto failure = jobs.submit([](std::stop_token) { throw std::runtime_error("failure"); });
    const std::array failed_dependencies{failure};
    const auto skipped =
        jobs.submit([&](std::stop_token) { value = 99; }, JobPriority::normal, failed_dependencies);
    EXPECT_THROW(skipped.get(), std::runtime_error);
    jobs.shutdown();
    EXPECT_EQ(value.load(), 8);
    EXPECT_THROW(jobs.submit([](std::stop_token) {}), std::runtime_error);
}
TEST(Jobs, PriorityCapacityAndCancellation) {
    JobSystem jobs(1, 2);
    std::promise<void> gate;
    std::promise<void> entered;
    auto blocked = jobs.submit([&](std::stop_token) {
        entered.set_value();
        gate.get_future().wait();
    });
    entered.get_future().wait();
    std::vector<int> order;
    auto low = jobs.submit([&](std::stop_token) { order.push_back(1); }, JobPriority::background);
    auto high = jobs.submit([&](std::stop_token) { order.push_back(2); }, JobPriority::urgent);
    EXPECT_THROW(jobs.submit([](std::stop_token) {}), std::runtime_error);
    low.cancel();
    gate.set_value();
    blocked.get();
    high.get();
    EXPECT_THROW(low.get(), std::runtime_error);
    EXPECT_EQ(order, (std::vector{2}));
}
TEST(Jobs, ConstHandleCopyCancelsRunningJob) {
    JobSystem jobs(1);
    std::promise<void> entered;
    std::promise<void> release;
    auto gate = release.get_future();
    const auto original = jobs.submit([&](const std::stop_token &stop) {
        entered.set_value();
        gate.wait();
        EXPECT_TRUE(stop.stop_requested());
    });
    entered.get_future().wait();
    const auto copy = original;
    copy.cancel();
    EXPECT_TRUE(original.cancellation.stop_requested());
    release.set_value();
    original.get();
    EXPECT_NO_THROW(copy.get());
}
TEST(Jobs, StressMultipleProducers) {
    JobSystem jobs(4, 4096);
    std::atomic<int> count = 0;
    std::vector<std::thread> producers;
    for (int i = 0; i < 4; ++i)
        producers.emplace_back([&] {
            for (int j = 0; j < 250; ++j)
                jobs.submit([&](std::stop_token) { ++count; });
        });
    for (auto &producer : producers)
        producer.join();
    jobs.shutdown();
    EXPECT_EQ(count.load(), 1000);
}

TEST(Jobs, RejectsCrossPoolDependencies) {
    JobSystem first(1), second(1);
    const std::array dependencies{first.submit([](std::stop_token) {})};
    EXPECT_THROW(second.submit([](std::stop_token) {}, JobPriority::normal, dependencies),
                 std::invalid_argument);
}
TEST(Config, ParsesTypedTomlAndRejectsMalformedInput) {
    const auto path =
        std::filesystem::temp_directory_path() /
        ("voxelmc-config-" +
         std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()) + ".toml");
    {
        std::ofstream out(path);
        out << "workers = 3\ntick_seconds = 0.02\n";
    }
    auto result = load_config(path);
    ASSERT_TRUE(result) << result.error();
    EXPECT_EQ(result->workers, 3);
    EXPECT_DOUBLE_EQ(result->tick_seconds, 0.02);
    {
        std::ofstream out(path);
        out << "workers = \"three\"\n";
    }
    EXPECT_FALSE(load_config(path));
    {
        std::ofstream out(path);
        out << "workers = -2\n";
    }
    EXPECT_FALSE(load_config(path));
    {
        std::ofstream out(path);
        out << "[ broken";
    }
    EXPECT_FALSE(load_config(path));
    std::filesystem::remove(path);
    EXPECT_FALSE(load_config(path));
}
