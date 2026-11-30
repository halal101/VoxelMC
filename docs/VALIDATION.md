# Executed validation

Source commit: `11fb85e658b315a2b1166593623c0bad66e5df9d`.
Environment: Linux x86-64, GCC 14.2.0, libstdc++ 14, CMake 3.31.6,
Ninja 1.11.1.4, three exposed virtual Intel Xeon Platinum 8573C CPUs.

| Check | Actual result |
| --- | --- |
| Linux Debug configure/build/CTest | 29/29 passed |
| Linux Release configure/build/CTest | 29/29 passed |
| Linux AddressSanitizer build/CTest | 29/29 passed; no reported ASan/leak error |
| Linux UndefinedBehaviorSanitizer build/CTest | 29/29 passed, halt_on_error enabled |
| clang-format 19.1.7 | All first-party C++ files pass |
| clang-tidy 19.1.0, project warnings as errors | 13/13 runtime/benchmark translation units pass |
| Public-header self-containment | All 12 headers compile independently with GCC warnings as errors |
| Documentation entry-point links | README and ARCHITECTURE relative links resolve |
| Google Benchmark Release executable | 5 datasets × 5 repetitions; raw JSON retained |
| Git whitespace validation | git diff --check passed |
| Headless demo, seed 42 | 9 sections; edit/mesh/save/reload passed |
| Headless demo, seed UINT64_MAX | 9 sections; edit/mesh/save/reload passed |

The final source ownership cleanup was followed by all four complete CTest
runs above. Tests use bounded deterministic random datasets and real temporary
files. ASan/UBSan flags instrument first-party code; fetched libraries retain
their upstream build flags. Compilation and runtime assertions are distinct.

Commands:

```sh
cmake --preset linux-debug
cmake --build --preset linux-debug --parallel 2
ctest --preset linux-debug
# Repeat with linux-release and linux-asan.
cmake --preset linux-ubsan
cmake --build --preset linux-ubsan --parallel 2
UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1 ctest --preset linux-ubsan
python3 scripts/check_format.py
python3 scripts/check_tidy.py build/linux-release
```

Independent build directories reused already populated FetchContent source trees
via FETCHCONTENT_SOURCE_DIR_* overrides. Those overrides do not change dependency
commits. No graphics dependencies were required.

At the baseline above, not executed: GitHub Actions, Windows runtime/compiler, Android cross-build or
hardware runtime, Vulkan validation, Doxygen generation, ThreadSanitizer, or
coverage-guided fuzzing. No stable release qualification is claimed.

The initial strict analysis reported index-widening expressions and a shared
optional-access warning. These were corrected without disabling checks. The full
run verified the first 12 translation units; its final World unit passed after
local snapshot ownership made the validation path explicit. The exact final
World command was:

```sh
clang-tidy engine/src/world/world.cpp -p build/linux-release --quiet --warnings-as-errors='*'
```

Final per-preset CTest totals: Debug 29/29, Release 29/29, ASan 29/29 and UBSan
29/29. The final source delta has no uncommitted code changes.

## Windows cancellation portability regression

The first published CI run (46440994820) passed six jobs but failed Windows
compilation with MSVC C2662 in JobHandle::cancel: request_stop is non-const in the
standard stop_source interface. GCC accepted the original const call. The fix
copies the source (sharing its stop state) before requesting cancellation, with
no const_cast or platform conditional. Jobs.ConstHandleCopyCancelsRunningJob
verifies cancellation reaches both the original handle and the running token.
The corrected Linux Debug build passed all 30 checks; formatting/whitespace checks
passed. Windows compilation/testing is verified by the corresponding remote CI run.

Verified remote correction: [https://github.com/halal101/VoxelMC/actions/runs/46442539595](https://github.com/halal101/VoxelMC/actions/runs/46442539595), commit
`0e5228c32c89fbcc5bfbd01c44db6413db4f0586`. All seven jobs succeeded:
Windows Debug and the four Linux configurations each passed 30/30 checks;
formatting and static analysis passed. Windows used MSVC 14.44 and the headless
lifecycle smoke test also passed. No Windows graphical runtime is claimed.

MSVC additionally warned C4319 on implicit widening of an inverted CRC32 in the
test helper. An explicit uint32_t digest now makes that intended width clear;
all five archive tests were re-executed successfully after this cleanup.
