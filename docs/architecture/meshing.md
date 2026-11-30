# CPU section meshing

Three algorithms share a public entry point:

- Reference emits six unit quads per non-air block, including internal faces.
- Culled emits unit faces visible against neighboring blocks.
- Greedy merges rectangular runs of equal BlockId within one orientation/plane.

A neighbor callback samples the one-cell halo; an absent neighbor is air. Opaque
neighbors hide a face; identical transparent/cutout blocks hide their internal
faces. Different transparent materials keep their interface. Results have
separate opaque, cutout and transparent quad lists; sorting transparent geometry
belongs to the future renderer.

Quads use integer section-relative positions, two byte-sized extents, normal
axis/sign and block ID. U=(axis+1)%3 and V=(axis+2)%3. Positive winding is
O, O+U, O+U+V, O+V; reverse for negative normals. A backend can expand these
rectangles into its chosen vertex/index buffers; no GPU layout is frozen yet.

Merging identical IDs preserves currently implemented material identity. Lighting,
AO, per-face textures and block state do not exist yet; their compatible values
must become part of the merge key before those features are enabled. Do not
reuse the current key unchanged once lighting is added.

Tests expand greedy quads into unit faces and compare exact position, normal,
material and multiplicity with culled output on random material sections. A
uniform isolated solid section has 24576 reference quads, 1536 culled quads and
6 greedy quads. These are exact geometry counts, not timing or FPS claims.
