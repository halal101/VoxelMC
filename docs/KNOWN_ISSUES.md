# Known issues and limitations

- Issue/milestone creation is blocked by GitHub integration permission (HTTP 403).
- The current application is a headless diagnostic, not a playable sandbox or
  multiplayer server. Rendering, Android, physics, networking, plugins, Lua,
  ECS and editor remain future work.
- Windows CI is configured but has not yet been observed running.
- Jobs require cooperative cancellation and same-pool acyclic dependencies;
  blocking on newly submitted work from a worker is unsupported.
