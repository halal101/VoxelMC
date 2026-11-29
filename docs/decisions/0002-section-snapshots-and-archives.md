# ADR 0002: section snapshots and stable persistence identity

Status: accepted for the headless foundation.

Mutable chunk/world objects stay on their owner thread. Generation jobs receive
immutable generator ownership and a value output slot, rather than locks around
live chunks. Completion futures publish results. Weak identity distinguishes
unload/reload instances; revision counters distinguish edits within one instance.
This costs snapshot copies but removes worker lifetime races and stale commits.
Benchmark before adding pooled or copy-on-write storage.

Palette block IDs are runtime-local 16-bit values. Save stable names and remap
through the receiving registry. Reject unknown names rather than losing edits.
The initial archive deliberately stores one bounded section so parsing and
replacement semantics can be tested before region indexing is added. It is not
called a complete world-save implementation. Use Zstandard, little-endian fields,
a format version, bounded lengths and CRC32. A future region container must add
index validation, transactional updates and migrations without changing the
meaning of existing archive version 1.

Mesh output is CPU quad data. Do not freeze a Vulkan vertex layout before the
rendering pipeline exists. Lighting/AO/state attributes must extend merge keys
when those systems are implemented; currently only BlockId and orientation apply.
