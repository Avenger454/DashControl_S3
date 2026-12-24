#include <assert.h>
#include <stdio.h>
#include "../main/cst820_point.h"

int main(void)
{
    uint16_t x, y;
    uint8_t r[] = {1, 1, 223, 0, 42};
    assert(cst820_point(r, &x, &y) && x == 479 && y == 42);
    r[1] = 0x81;
    assert(cst820_point(r, &x, &y));
    r[2]++;
    assert(!cst820_point(r, &x, &y));
    r[1] = 0x40;
    assert(!cst820_point(r, &x, &y));
    r[1] = 0;
    r[0] = 0;
    assert(!cst820_point(r, &x, &y));
    puts("PASS CST820 down, contact, bounds, release and idle");
}
