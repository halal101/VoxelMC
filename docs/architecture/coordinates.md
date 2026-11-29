# Coordinates

Global block and section coordinates are distinct signed 64-bit structs.
Sections contain 16³ cells; columns share X/Z but an explicit column container
is not implemented yet. Each World instance is an independent dimension.
WorldLimits bounds vertical section coordinates and resident/pending counts.

Division uses floor semantics. Block (-1,-16,-17) maps to section (-1,-1,-2)
and local (15,0,15). No negation of INT64_MIN is performed. Joining validates
section ranges before multiplication; the complete signed 64-bit block domain
round trips. Local indices use X + 16*Z + 256*Y and reject invalid coordinates.

Camera-relative conversion subtracts in unsigned integer arithmetic before
converting the magnitude to double, so nearby positions at INT64_MIN/MAX retain
precision without overflowing signed subtraction. A future renderer converts
these relative values to its GPU representation. No Vulkan renderer exists yet.

Noise computes lattice coordinates and remainders in integers before converting
local fractions to double. Seed/hash arithmetic is unsigned. Generation is
independent of request order and thread scheduling in tested configurations;
bit-identical results across different floating-point implementations have not
been certified. Do not enable fast-math for persisted-world compatibility.
