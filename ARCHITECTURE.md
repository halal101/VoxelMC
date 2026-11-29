# Architecture

The engine exposes platform-independent C++23 interfaces under `voxelmc`.
Applications own the engine. Engine owns the job pool; stop drains and joins it
before publishing the stopped event. Lifecycle and event APIs are owner-thread
operations. Worker jobs never manipulate GPU objects.

```mermaid
flowchart TD
    Application --> Core
    Core --> Configuration
    Core --> Events
    Core --> Jobs
    Application --> World
    World --> Coordinates
    World --> Blocks
    World --> Sections
    World --> Generation
    World --> Meshing
    World --> Persistence
```

World nodes describe the next implementation increment. Rendering, platform
windows, scripting, plugins, physics, ECS, and networking are not implemented.
The finite server diagnostic does not open a network socket.

The fixed-step loop accepts elapsed monotonic time from the application, limits
catch-up, returns dropped time, and renders with interpolation. It does not own
a platform clock or an uninterruptible application loop.

Jobs use a bounded queue, priority and FIFO ordering among equally ranked ready
jobs. Completion carries exceptions. Cancellation is cooperative; queued
cancelled tasks complete exceptionally. Tasks must not synchronously wait for
new work submitted to the same pool, and shutdown runs on the owner thread.
