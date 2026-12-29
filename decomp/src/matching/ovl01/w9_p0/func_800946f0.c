typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad0[0x11];
    s8 f11;
    s8 f12;
    u8 f13;
} GlobalBF98;

typedef struct {
    u8 pad0[0x21944];
    u8 f21944[31];
    u8 f21963[16];
} GlobalC76B0;

extern u16 func_80004cfc(u16, u8 *, s32, void *);
extern void func_8004cdd4(void);
extern s32 D_800ba0f0;
extern GlobalC76B0 D_800c76b0;
extern GlobalBF98 D_8012bf98;
extern u16 *D_8012fcc0[];
extern u16 *D_8012fdc4[];
extern u8 D_8012fe04;
extern u8 *D_8013a3a0[15];
extern u8 D_8017b410[];

void func_800946f0(void) {
    GlobalBF98 *bf = &D_8012bf98;
    s32 i;
    u8 idx;
    u16 *entry;
    u8 *p;
    u8 *end;

    for (i = 14; i >= 0; i--) {
        D_8013a3a0[i] = NULL;
    }
    if (D_8012fe04 == 0) {
        idx = D_800c76b0.f21944[bf->f11 * 8 + bf->f12];
        entry = D_8012fcc0[idx];
    } else {
        s8 x = (u8)bf->f12;
        u8 q = x / 2;
        u8 r = x % 2;
        if (r == 0) {
            idx = D_800c76b0.f21963[q] >> 4;
        } else {
            idx = D_800c76b0.f21963[q] & 0xF;
        }
        entry = D_8012fdc4[idx];
    }
    end = D_8017b410 + func_80004cfc(entry[bf->f13], D_8017b410, 0, &D_800ba0f0);
    p = D_8017b410;
    i = 0;
    while (p < end) {
        D_8013a3a0[i++] = p;
        while (p < end && *p != 0xD) {
            p++;
        }
        if (p >= end) {
            break;
        }
        if (*p == 0xD) {
            *p = 0;
            p += 2;
        }
    }
    if (i >= 15) {
        func_8004cdd4();
    }
    *p = 0;
}
