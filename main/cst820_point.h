#pragma once
#include <stdbool.h>
#include <stdint.h>

/* Registers 02..06, one finger in native 480 x 480 orientation. */
static inline bool cst820_point(const uint8_t raw[5], uint16_t *x, uint16_t *y)
{
    unsigned event = raw[1] >> 6;
    if (raw[0] != 1 || (event != 0 && event != 2)) return false;
    *x = ((raw[1] & 15) << 8) | raw[2];
    *y = ((raw[3] & 15) << 8) | raw[4];
    return *x < 480 && *y < 480;
}
