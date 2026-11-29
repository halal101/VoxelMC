#include <voxelmc/core/engine.hpp>

#include <exception>
#include <iostream>

int main(int argc, char **argv) {
    try {
        voxelmc::EngineConfig config;
        if (argc > 1) {
            auto loaded = voxelmc::load_config(argv[1]);
            if (!loaded) {
                std::cerr << loaded.error() << '\n';
                return 1;
            }
            config = *loaded;
        }
        voxelmc::Engine engine(config);
        engine.start();
        auto job = engine.jobs().submit([](const std::stop_token &) {});
        job.get();
        std::size_t ticks = 0;
        const auto frame = engine.advance(0.05, [&](double) { ++ticks; }, [](double) {});
        std::cout << "VoxelMC headless diagnostic: " << ticks
                  << " fixed ticks; interpolation=" << frame.interpolation << '\n';
        engine.stop();
        return 0;
    } catch (const std::exception &error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
