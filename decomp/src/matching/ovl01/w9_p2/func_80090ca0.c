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

extern void func_80043620(void);
extern s32 func_80043988(s32, void *, s32, s32);
extern void func_8004786c(void *, s32, s32, s32);
extern s32 func_800837ac(void *, s32);

typedef struct {
    u8 f0, f1, f2, f3;
    u16 f4, f6;
} Entry8;

typedef struct {
    u8 pad[0x28];
} Sprt40;

typedef struct {
    u8 pad0[0x1A];
    u8 f1A;
    u8 pad1B[0xE];
    u8 f29;
} S_8012bf98;

typedef struct {
    u8 pad0[0x110];
    u8 f110[4];
} S_800e8db0;

typedef struct {
    u8 pad0[0x208];
    s32 f208;
    u8 pad20C[0x1850];
    s32 f1A5C;
} S_800df6b0;

extern u8 *D_800c52dc;
extern S_800df6b0 D_800df6b0;
extern S_800e8db0 D_800e8db0;
extern S_8012bf98 D_8012bf98;
extern Entry8 D_8012f9a0[14];

void func_80090ca0(void) {
    u8 *b;
    u8 *a;
    Sprt40 *p;
    s32 i;

    func_80043620();
    b = D_800c52dc + 0x3C004;
    a = D_800c52dc + 0x3BB64;
    if (a < b) {
        a = b;
    }
    p = (Sprt40 *)(a + 0xA64);
    i = 14;
    do {
        i--;
        if (D_8012bf98.f29 != 0) {
            func_8004786c(p, 0x80, 0x80, 0x80);
        } else {
            func_8004786c(p, 0x50, 0x50, 0x50);
        }
        if (func_800837ac(&D_800e8db0, D_8012bf98.f1A) != 0 && D_8012f9a0[i].f1 == D_8012bf98.f1A && func_800837ac(D_800e8db0.f110, D_8012f9a0[i].f0) == 0) {
            if (!(D_800df6b0.f1A5C & 0x40000000)) {
                if (!(D_8012f9a0[i].f2 & 0x40)) {
                    D_800df6b0.f208 = func_80043988(D_800df6b0.f208, p, 0, 0);
                }
            } else {
                if ((D_800df6b0.f1A5C >= 0 || !(D_8012f9a0[i].f2 & 0x40)) && !(D_8012f9a0[i].f2 & 0x80)) {
                    D_800df6b0.f208 = func_80043988(D_800df6b0.f208, p, 0, 0);
                }
            }
        }
        p++;
    } while (i != 0);
}
