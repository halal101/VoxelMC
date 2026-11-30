# ADR 0001: headless-first module boundaries

Status: accepted.

World storage, generation, meshing, and persistence must not include graphics or
window headers. The core owns worker lifetime; application code owns the engine.
Graphics dependencies are introduced only alongside functional rendering code.
This keeps tests and future dedicated servers usable on machines without a GPU.

Use exact upstream dependency commits through CMake FetchContent. Source builds
need Git/network once; cached source overrides permit offline rebuilds. This
trades initial configure time for a small, reviewable dependency surface.

Use a portable bounded priority queue before considering work stealing. Workers
select ready dependencies without blocking other workers. Tasks never submit
and wait on work from the same pool; shutdown is called from the owner thread.
