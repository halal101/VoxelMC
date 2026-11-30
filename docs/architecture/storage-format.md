# VXCHUNK version 1: bounded single-section archive

This is a prototype section interchange/save format, not the planned region
container. It stores one 16³ section, seed and signed section position. There is
no world manifest, entity record, dimension ID, light data or migration tool yet.
New versions are rejected until an explicit migration is implemented.
All multi-byte integers are little endian. There is no struct-layout dependency.

| Offset | Bytes | Field |
| --- | --- | --- |
| 0 | 8 | ASCII `VXCHUNK` followed by zero |
| 8 | 4 | Version, currently 1 |
| 12 | 8 | Unsigned world seed |
| 20 | 8 | Section X, two's-complement signed 64-bit |
| 28 | 8 | Section Y |
| 36 | 8 | Section Z |
| 44 | 4 | Uncompressed payload size, at most 1 MiB |
| 48 | 4 | Compressed frame size |
| 52 | variable | Exactly one Zstandard frame, including known content size |
| 52 + compressed size | 4 | IEEE CRC32 of every previous byte |

Total file size is at most 2 MiB. CRC32 uses reflected polynomial `0xEDB88320`,
initial `0xFFFFFFFF` and final bitwise complement. It detects accidental damage;
it does not authenticate content. No trailing bytes or concatenated frames are
accepted. The decoder validates size and checksum before decompression.

Payload:

1. Unsigned 16-bit palette count, 1–4096.
2. For each palette entry: unsigned 16-bit UTF-8 byte length (1–255), then the
   namespaced block name. Names must resolve to unique blocks in the supplied
   registry. Unknown or duplicate names fail rather than silently becoming air.
3. One byte: bits per index, exactly bit_width(palette_count - 1). Uniform is 0.
4. Exactly 4096 * bits / 8 packed index bytes. Index order is X + 16*Z + 256*Y.
   Indices and bytes store least significant bits first. Indices must be below
   palette count. No padding or trailing payload bytes occur.

Runtime IDs are never persistent identity: names remap correctly when registry
registration order changes. Encoder compacts unused palette entries. An unusually
large name palette exceeding 1 MiB is rejected by the encoder as well.

Atomic saves create an exclusive temporary directory beside the destination,
write/flush/close a file, then replace the destination by same-filesystem rename
(POSIX) or MoveFileExW with replacement (Windows). An existing save survives a
pre-rename failure. Load measures and reads a single open file descriptor.
Concurrent saves use distinct temporary paths; the last successful rename wins.

This protects readers from partial files, but does not promise power-loss
durability: POSIX file and directory fsync/journaling policy is not implemented.
No automatic corruption recovery or previous-generation backup is available;
errors are reported and existing files are never silently repaired.
