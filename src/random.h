#pragma once

#include <stdint.h>

#define RNG_MAX 255

// emitted numbers are deterministic
uint8_t RNG_gen(void);
uint8_t RNG_in_range(uint8_t min, uint8_t max);
float RNG_normalized(void);
