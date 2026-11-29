# Chunk ownership and lifecycle

```mermaid
stateDiagram-v2
    Unloaded --> Requested
    Requested --> Loading
    Requested --> Generating
    Loading --> Generating: cache miss
    Loading --> Generated: accepted loaded snapshot
    Generating --> Generated: accepted generated snapshot
    Generated --> Lighting
    Generated --> Meshing
    Lighting --> Meshing
    Meshing --> UploadPending: accepted mesh token
    UploadPending --> Ready: accepted upload token
    Ready --> Lighting
    Ready --> Meshing
    Ready --> Generated: batch edit
    UploadPending --> Generated: batch edit
    Meshing --> Generated: batch edit
    Unloading --> Unloaded
```

Every resident state can enter Unloading. State transitions are explicit;
completion paths require the current revision token. Requests, unloads and edit
batches advance the revision, invalidating older results. Each batch is prepared
on a section copy and committed once. Invalid coordinates or allocation failure
cannot partially update the owned data.

World is owner-thread only. It holds shared resident chunks; pending records
hold weak references to the exact chunk instance. Workers capture immutable
generator ownership and a value result slot, never World or Chunk pointers.
Future completion synchronizes result access. Poll checks completion without
waiting and propagates failures after removing failed work. Unload cancels
cooperatively and destroys the resident instance. A request for the same position
creates a different instance, so an old result cannot modify it even if revisions
coincide. World destruction cancels work without waiting for worker snapshots.

World requires the job pool to outlive it. Poll regularly to retire completed
requests. Budgets apply to resident section count and outstanding jobs (including
cancelled jobs not yet polled). Automatic camera-distance selection, eviction,
column management, neighbor mesh invalidation and async meshing are future work.
The upload states are guards tested on CPU, not a claim of implemented GPU work.
