#include "types.h"
#include "re2_debug.h"

extern u16 *D_8001289c;
extern u32 D_800128a0;
extern s32 D_800128a4;
extern u16 *D_800128ac;

extern void func_800051b8(u16);
extern void func_800053f4(u16 *);

/*
 * RE2-1 zero-byte combine-folded REG_N_REFS boost:
 * In GCC 2.8.1, flow computes REG_N_REFS before combine folds ((x << 1) & 1U) -> 0
 * away without decrementing REG_N_REFS, raising dst's global-alloc priority above
 * the D_800128a4 load temps so dst claims $a1 with 0 emitted instructions.
 */
#define RE2_BOOST_PTR_1(p)  ((p) = (u32 *)((u32)(p) | (((u32)(p) << 1) & 1U)))
#define RE2_BOOST_PTR_4(p)  RE2_BOOST_PTR_1(p); RE2_BOOST_PTR_1(p); RE2_BOOST_PTR_1(p); RE2_BOOST_PTR_1(p)
#define RE2_BOOST_PTR_16(p) RE2_BOOST_PTR_4(p); RE2_BOOST_PTR_4(p); RE2_BOOST_PTR_4(p); RE2_BOOST_PTR_4(p)
#define RE2_BOOST_PTR_52(p) RE2_BOOST_PTR_16(p); RE2_BOOST_PTR_16(p); RE2_BOOST_PTR_16(p); RE2_BOOST_PTR_4(p)

static inline u32 get_bits(s32 n) {
    u32 val = D_800128a0 & ((1U << n) - 1U);
    D_800128a0 >>= n;
    D_800128a4 -= n;
    if (D_800128a4 < 16) {
        D_800128a0 |= ((u32)(*D_8001289c++)) << D_800128a4;
        D_800128a4 += 16;
    }
    return val;
}

static inline void skip_bits(s32 n) {
    D_800128a0 >>= n;
    D_800128a4 -= n;
    if (D_800128a4 < 16) {
        D_800128a0 |= ((u32)(*D_8001289c++)) << D_800128a4;
        D_800128a4 += 16;
    }
}

u32 *func_80005438(u16 arg0, u32 *arg1) {
    s32 count;
    u32 *dst;
    u32 *ptr;
    u32 first;
    u32 acc;

    func_800051b8(arg0);
    func_800053f4(D_800128ac);
    count = get_bits(8);
    dst = arg1;
    RE2_BOOST_PTR_52(dst);
    while (1) {
        u32 lo;
        u32 hi;
        ptr = dst;
        if (--count == -1) {
            break;
        }
        lo = get_bits(9);
        hi = get_bits(15);
        *dst++ = lo | (hi << 16);
    }
    first = get_bits(12);
    *dst++ = first;
    acc = first * 2;
    while (1) {
        s32 run;
        u32 delta;

        if (D_800128a0 & 1) {
            skip_bits(1);
            run = 1;
        } else if (D_800128a0 & 2) {
            skip_bits(2);
            run = 2;
        } else if (D_800128a0 & 4) {
            skip_bits(3);
            run = 3;
        } else if (D_800128a0 & 8) {
            run = get_bits(12) >> 4;
        } else if (D_800128a0 & 0x10) {
            run = get_bits(16) >> 5;
        } else {
            skip_bits(16);
            break;
        }

        if (D_800128a0 & 1) {
            skip_bits(1);
            delta = 2;
        } else if (D_800128a0 & 2) {
            skip_bits(2);
            delta = 1;
        } else if (D_800128a0 & 4) {
            skip_bits(3);
            delta = 0;
        } else if (D_800128a0 & 8) {
            delta = get_bits(8) >> 4;
        } else if (D_800128a0 & 0x10) {
            delta = get_bits(14) >> 5;
        } else if (D_800128a0 & 0x20) {
            skip_bits(6);
            delta = ~get_bits(2);
        } else {
            skip_bits(7);
            delta = get_bits(12) | ~0xFFFU;
        }

        acc &= ~1U;
        while (--run != -1) {
            acc += delta;
            *dst++ = acc >> 1;
        }
    }
    while (1) {
        s32 run;
        u32 off;
        u32 bits;
        u32 mask;

        bits = D_800128a0;
        if (bits & 1) {
            skip_bits(1);
            run = 1;
        } else if (bits & 2) {
            bits = get_bits(10);
            run = bits >> 2;
        } else {
            skip_bits(16);
            break;
        }

        bits = D_800128a0;
        if (bits & 1) {
            bits = get_bits(5);
            off = bits >> 1;
        } else if (bits & 2) {
            bits = get_bits(8);
            off = (bits >> 2) + 0x10;
        } else if (bits & 4) {
            bits = get_bits(13);
            off = (bits >> 3) + 0x50;
        }

        bits = get_bits(3);
        mask = 0;
        if (bits & 1) {
            mask = get_bits(4) << 12;
        }
        if (bits & 2) {
            mask |= get_bits(8) << 16;
        }
        if (bits & 4) {
            mask |= get_bits(8) << 24;
        }

        ptr += off;
        while (--run != -1) {
            *ptr++ |= mask;
        }
        ptr--;
    }
    *dst = (u32)dst - (u32)arg1;
    dst++;
    if ((u32)D_800128ac < (u32)dst) {
        RE2_BREAK0();
    }
    return dst;
}
