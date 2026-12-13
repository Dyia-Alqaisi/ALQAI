#pragma once
#include <stdint.h>
#include <stddef.h>

// WHY: a generated 96x96 pattern exercises the callback without a large fixture.
// This is NOT a trained example and must not be used to claim model accuracy.
// Trainer: replace knownSamplePixel() with lookups in 9216 raw packed 0xRRGGBB
// features copied from a real 96x96 RGB Studio sample (before DSP normalization).
// Set the flag false, record the Studio INT8 scores, and compare on the board.
static constexpr bool KNOWN_SAMPLE_IS_PLACEHOLDER = true;
static uint32_t knownSamplePixel(size_t index) {
  uint32_t x = index % 96, y = index / 96;
  uint32_t r = x * 255 / 95, g = y * 255 / 95;
  uint32_t b = ((x / 12 + y / 12) & 1) ? 255 : 0;
  return (r << 16) | (g << 8) | b;
}
