# Testing

Normal workflow:

```sh
cmake --preset linux-debug
cmake --build --preset linux-debug --parallel 4
ctest --preset linux-debug
python3 scripts/check_format.py
```

clang-format 19.1.7 is required for formatting checks. Repeat configure/build/test
with linux-release, linux-asan and linux-ubsan as appropriate. UBSan verification
uses UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1. First-party targets carry
sanitizer flags; fetched dependencies keep their upstream compile flags.
CTest imposes a 30-second per-test timeout. No test needs a display or GPU.

Current tests cover core lifecycle, configuration failures, event mutation,
job scheduling/dependencies/cancellation, concurrent producers, coordinate
boundaries including INT64_MIN/MAX, packed index crossings, palette history,
chunk revisions, generation order, unload/reload identity, mesh coverage,
archive truncation/checksum/semantic errors, and file replacement. The headless
world executable is also a CTest integration check.

Randomized tests use fixed seeds for reproduction. Random-byte archive tests
are bounded smoke checks, not coverage-guided fuzzing. Dedicated libFuzzer,
packet/config fuzzing, Vulkan runtime validation, Android hardware tests,
network integration and plugin integration remain future work.

Static analysis uses clang-tidy 19.1.0 against compile_commands.json:

```sh
clang-tidy engine/src/world/section.cpp -p build/linux-debug
```

Do not mark CI or Windows as verified until the actual workflows have completed.
See DEVELOPMENT_STATUS.md for observed evidence and KNOWN_ISSUES.md for blockers.

Public headers were also compiled individually with GCC 14.2, C++23 and warnings
as errors, confirming that each includes its own required declarations. Optional
API documentation can be generated with `doxygen Doxyfile` when Doxygen is
installed; documentation generation has not been executed in this environment.
