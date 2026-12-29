/* Merged Pure-C TU: boot/app/boot_app_05 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_debug.h"

typedef struct { u8 pad[0x19a5c]; u32 flags; } GameState4954;
typedef struct {
    u8 pad[0x19a5c];
    u32 flags;
} GameState4a20;
typedef struct {
    u8 pad[0x19a5c];
    u32 flags;
} GameState4a6c;
typedef struct {
    u8 pad[0x19a5c];
    u32 flags;
} GameState4be4;
typedef struct {
    u8 pad[0x19a5c];
    u32 flags;
} GameState4c6c;
typedef struct { s32 off; s32 len; } Entry4c9c;
typedef struct FileEntry {
    s32 off;
    s32 size;
} FileEntry;

extern u8 *D_80012860;
extern s32 D_80012864;
extern s32 D_80012868;
extern u8 *D_8001286c;
extern s32 D_80012870;
extern s32 D_80012884;
extern s32 D_80012878;
extern u8 D_80012888;
extern u8 D_8012a28f;
extern u16 *D_8012a718;
extern void (*D_8001288c[])(void);
extern void *D_8010b6f8;
extern u16 *D_8001289c;
extern u32 D_800128a0;
extern s32 D_800128a4;
extern u8 *D_800c52d8;

extern s32 *func_80001180(s32);
extern u8 *func_8008af80(s32);
extern s32 func_800b3704(u32, s32, s32, u8, s32, s32, s32);
extern s32 func_800b431c();
extern s32 func_800b43a0();
extern void func_800044f0(void *);
extern void func_80004594(void *, s32);
extern s32 func_800045dc(void *, u32, void *, s32);
void func_80004bac(void);
s32 func_80004fb4(u8 *dst, u8 *src);
s32 func_80005074(u16 *dst, u16 *src);
s32 func_80005134(s32 *dst, s32 *src);

s32 func_80004930(s32 arg0) {
    extern s32 D_80012874;
    extern s32 D_800128a8;

    return D_800128a8 + (*(s32 *)(((arg0 * 8) + D_80012874)));
}

void func_80004954(void) {
    extern void func_800888ec(s32, void *, s32);
    extern u8 *D_80012874;
    extern s32 D_800128a8;
    extern GameState4954 D_800c76b0;

    s32 buf[64];
    s32 *p = (s32 *)((u32)buf | (((u32)buf << 1) & 1U));
    s32 rom = *func_80001180(0x43);
    s32 count;
    s32 sz;

    D_800128a8 = rom;
    func_800888ec(rom, p, 0x28);
    count = *p;
    sz = count * 8 + 0x28;
    D_80012868 = count;
    D_80012864 = sz;
    D_80012860 = func_8008af80(sz);
    func_800888ec(D_800128a8, D_80012860, sz);
    D_80012870 = 0;
    D_80012874 = D_80012860 + 0x28;
    D_8001286c = D_80012860 + 8;
    D_800c76b0.flags &= ~0x20;
}

void func_80004a20(void) {
    extern GameState4a20 D_800c76b0;

    D_80012884 = 0;
    D_800c76b0.flags &= ~0x20;
}

void func_80004a50(void) {
    func_80004bac();
}

void func_80004a6c(s32 arg0, s32 arg1) {
    extern GameState4a6c D_800c76b0;

    u16 val;
    if (D_8012a718 == NULL) {
        return;
    }
    D_800c76b0.flags |= 0x20;
    D_80012884 = 1;
    val = D_8012a718[arg1];
    if (val & 0x8000) {
        D_80012878 = func_800b3704(val & 0x7fff, 8000, 127, (u8)((u32)(D_80012888 * D_8012a28f) / 100U), 63, 0, 0);
    } else {
        D_80012878 = func_800b3704(val, 16000, 127, (u8)((u32)(D_80012888 * D_8012a28f) / 100U), 63, 0, 0);
    }
}

void func_80004b5c(void) {
    if (func_800b43a0(D_80012878) & 0xFF) {
        func_800b431c(D_80012878);
    }
    D_80012884 = 3;
}

void func_80004bac(void) {
    D_8001288c[D_80012884]();
}

void func_80004be4(void) {
    extern GameState4be4 D_800c76b0;

    D_80012884 = 0;
    D_800c76b0.flags &= ~0x20;
}

void func_80004c14(void) {
    D_80012884 = 2;
}

void func_80004c24(void) {

}

void func_80004c2c(void) {

}

void func_80004c34(void) {
    if (!(func_800b43a0(D_80012878) & 0xFF)) {
        D_80012884 = 3;
    }
}

void func_80004c6c(void) {
    extern GameState4c6c D_800c76b0;

    D_80012884 = 0;
    D_800c76b0.flags &= ~0x20;
}

s32 func_80004c9c(s32 arg0) {
    extern void func_800888ec(s32, void *, s32);
    extern Entry4c9c *D_80012874;
    extern s32 D_800128a8;

    s32 buf[2];
    Entry4c9c *e = (Entry4c9c *)((u32)(arg0 * 8) + (u32)D_80012874);
    s32 base = D_800128a8 + e->off;
    s32 len = e->len;
    if (len == 0) return 0;
    if (len & 1) len++;
    func_800888ec(base + len, buf, 8);
    return buf[1];
}

s32 func_80004cfc(s32 arg0, void *arg1, s32 arg2, s32 arg3) {
    extern u32 D_800128a8;
    extern FileEntry *D_80012874;
    extern void func_800888ec(u32, void *, s32);

    u8 ctx[0x58];
    u16 hdr[4];
    s32 size;
    s32 off;
    u32 base;

    func_800044f0(ctx);
    if (arg0 == 0xFFFF || arg0 == -1 || (size = D_80012874[arg0].size) == 0) {
        func_80004594(ctx, 2);
        return 0;
    }
    off = D_80012874[arg0].off;
    base = D_800128a8;
    if (off < 0) {
        RE2_BREAK0();
    }
    base += off;
    if (size & 1) {
        size++;
    }
    func_800888ec(base + size, hdr, 8);
    switch ((s16)(hdr[0] - 1)) {
        case 0:
            func_800888ec(base, arg1, size);
            size = D_80012874[arg0].size;
            break;
        case 1:
            func_800888ec(base, D_8010b6f8, size);
            size = func_80004fb4(arg1, D_8010b6f8);
            break;
        case 3:
            func_800888ec(base, D_8010b6f8, size);
            size = func_80005074(arg1, D_8010b6f8);
            break;
        case 7:
            func_800888ec(base, D_8010b6f8, size);
            size = func_80005134(arg1, D_8010b6f8);
            break;
        case 15:
            size = func_800045dc(ctx, base, arg1, D_80012874[arg0].size);
            break;
    }
    func_80004594(ctx, 2);
    return size;
}

void func_80004ec4(s32 arg0, void *arg1, s32 arg2, s32 arg3) {

    func_80004cfc(arg0, arg1, arg2, arg3);
}

s32 func_80004ee0(s32 arg0, void *arg1, s32 arg2, s32 arg3) {
    extern u32 D_800128a8;
    extern FileEntry *D_80012874;
    extern void func_800888ec(u32, void *, s32);

    u32 base;
    s32 size;

    if (arg0 == 0xFFFF || arg0 == -1) {
        return 0;
    }
    base = D_800128a8;
    size = D_80012874[arg0].size;
    if (D_80012874[arg0].off < 0 || size == 0) {
        RE2_BREAK0();
    }
    base += D_80012874[arg0].off + arg2;
    if (size & 1) {
        size++;
    }
    func_800888ec(base, arg1, arg3);
    return size;
}

void func_80004f80(void) {

}

void func_80004f88(void) {

}

void func_80004f90(void) {

}

void func_80004f98(void) {

}

void func_80004fa0(u8 arg0) {
    D_80012888 = arg0;
}

void func_80004fac(void) {

}

s32 func_80004fb4(u8 *dst, u8 *src) {
    u8 *start = dst;
    s8 n;
    do {
        n = *src++;
        if (n > 0) {
            while (--n != -1) {
                *dst++ = *src++;
            }
        } else if (n < 0) {
            u8 val = *src++;
            while (++n != 1) {
                *dst++ = val;
            }
        }
    } while (n != 0);
    return (s32)dst - (s32)start;
}

s32 func_80005074(u16 *dst, u16 *src) {
    u16 *start = dst;
    s16 n;
    do {
        n = *src++;
        if (n > 0) {
            while (--n != -1) {
                *dst++ = *src++;
            }
        } else if (n < 0) {
            u16 val = *src++;
            while (++n != 1) {
                *dst++ = val;
            }
        }
    } while (n != 0);
    return (s32)dst - (s32)start;
}

s32 func_80005134(s32 *dst, s32 *src) {
    s32 *start = dst;
    s32 n;
    do {
        n = *src++;
        if (n > 0) {
            while (--n != -1) {
                *dst++ = *src++;
            }
        } else if (n < 0) {
            s32 val = *src++;
            while (++n != 1) {
                *dst++ = val;
            }
        }
    } while (n != 0);
    return (s32)dst - (s32)start;
}

u32 func_800051b8(u16 arg0) {
    extern u32 D_800128ac;

    u32 size = func_80004c9c(arg0);
    D_800128ac = (D_800128ac - size) & ~7U;
    if (func_80004cfc(arg0, (void *)D_800128ac, 0, 0) == 0) {
        RE2_BREAK0();
    }
    return size;
}

u32 *func_8000521c(u16 arg0, u32 *arg1) {
    extern u16 *D_800128ac;

    u32 *dst;
    u16 *src;
    s32 count;
    u32 stride;

    func_800051b8(arg0);
    dst = arg1;
    {
        u16 *p = D_800128ac;
        u32 a = p[0] | (p[1] << 16);
        p += 2;
        *dst++ = a;
        *dst++ = p[0] | (p[1] << 16);
        p += 2;
        src = p;
    }
    count = *src++;
    stride = *(u16 *)((u8 *)arg1 + 4);

    while (1) {
        u32 idx;
        u32 rep;
        if (--count == -1) {
            break;
        }
        idx = *src++;
        rep = (idx >> 12) + 1;
        idx &= 0xFFF;

        if (idx == 0) {
            s32 n = (u32)(rep * stride) >> 2;
            while (--n != -1) {
                *dst++ = 0;
            }
        } else {
            u32 *start = dst;
            s32 len;

            dst = (u32 *)(((u32)start + 7) & ~7U);
            len = func_80004cfc(idx, dst, 0, 0);
            if (dst != start) {
                s32 n = len >> 2;
                u32 *q = start;
                while (--n != -1) {
                    *q++ = *dst++;
                }
                dst = start + (len >> 2);
            } else {
                dst = dst + (len >> 2);
            }
            if (rep >= 2U) {
                s32 n = (u32)((rep - 1) * len) >> 2;
                while (--n != -1) {
                    *dst++ = *start++;
                }
            }
        }
    }
    if ((u32)D_800128ac < (u32)dst) {
        RE2_BREAK0();
    }
    return dst;
}

void func_800053f4(u16 *arg0) {
    D_8001289c = arg0;
    D_800128a0 = *D_8001289c++;
    D_800128a0 |= (*D_8001289c++) << 16;
    D_800128a4 = 32;
}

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
    extern u16 *D_800128ac;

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

u8 *func_80005e84(u16 arg0, u8 *arg1) {
    extern u8 *D_800128ac;

    u8 *ret;

    if (arg0 == 0xFFFF) {
        return arg1;
    }
    D_800128ac = D_800c52d8 + 0xAF800;
    ret = func_80005438(arg0, arg1);
    if (ret > D_800128ac) {
        RE2_BREAK0();
    }
    return ret;
}

u8 *func_80005ee8(u16 arg0, u8 *arg1) {
    extern u8 *D_800128ac;

    u8 *ret;

    if (arg0 == 0xFFFF) {
        return arg1;
    }
    D_800128ac = D_800c52d8 + 0xAF800;
    ret = func_8000521c(arg0, arg1);
    if (ret > D_800128ac) {
        RE2_BREAK0();
    }
    return ret;
}

u32 *func_80005f4c(u16 arg0, u32 *arg1) {
    extern u32 *D_800128ac;

    u32 *ptrs1[6];
    u32 *ptrs0[6];
    u32 *dst;
    u32 *base;
    u32 *saved;
    u32 *src;
    s32 total;
    s32 i;
    s32 k;

    if (arg0 == 0xFFFF) {
        return arg1;
    }
    D_800128ac = (u32 *)(D_800c52d8 + 0xAF800);
    func_800051b8(arg0);
    dst = arg1;
    base = dst;
    saved = D_800128ac;
    dst++;
    src = saved;
    total = *src++;
    *dst++ = total;
    k = 0;
    i = total;
    while (1) {
        u32 pair;
        u32 val;
        u32 lo;
        if (--i == -1) {
            break;
        }
        D_800128ac = saved;
        pair = *src++;
        val = *src++;
        ptrs0[k] = dst;
        *dst++ = val;
        lo = pair & 0xFFFF;
        dst = func_8000521c((u16)((pair >> 16) + 0x49B), dst);
        ptrs1[k] = dst;
        dst = func_80005438((u16)(lo + 0x49B), dst);
        k++;
    }
    *base = (dst - base) << 2;
    for (i = 0; i < total; i++) {
        *dst++ = (ptrs0[i] - base) << 2;
        *dst++ = (ptrs1[i] - base) << 2;
    }
    if ((u32)D_800128ac < (u32)dst) {
        RE2_BREAK0();
    }
    return dst;
}
