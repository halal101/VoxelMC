# Job scheduler

A fixed pool owns native C++ threads. Submission is thread safe and bounded;
queue overflow returns an exception instead of allocating an unbounded backlog.
Readiness is evaluated under one queue mutex. Among ready jobs, urgent wins over
normal and background; equal-priority jobs retain submission order.

Dependencies must be valid handles originating in the same pool. Since handles
exist only after submission, normal API use cannot create dependency cycles.
Workers never wait on an unresolved dependency: they choose another ready task
or sleep on a condition variable. Completion wakes workers. Dependency exceptions
prevent dependent execution and propagate through its shared future.

Handle cancellation requests a stop token. Jobs cancelled before execution
complete with an exception. Running work must observe the token; tasks that
ignore cancellation still finish normally. Graceful shutdown stops submission,
drains queued work, propagates exceptions, joins all workers, and is idempotent.
Do not call shutdown from a worker or synchronously wait inside a worker for a
newly submitted task from this same pool. Do not run jobs that wait forever.

Current tradeoffs: linear scans over a bounded queue, one mutex, no work stealing
or aging/fairness guarantee. These are deliberate foundation choices pending
measurement on actual streaming workloads. Completion handles remain readable
after shutdown. Task exceptions do not terminate worker threads.
