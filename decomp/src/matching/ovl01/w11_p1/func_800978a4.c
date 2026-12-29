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
    u8 pad0[0xA];
    u16 fA;
    void *fC;
    u32 pad10;
} Spr978a4;

typedef struct {
    s16 x;
    s16 y;
} Coord978a4;

typedef struct {
    u8 pad0[0x21488];
    u8 f21488;
    u8 pad21489[0x3B7];
    u8 f21840;
} S_c76b0;

typedef struct {
    u8 pad0[0x204];
    void *f204;
} S_df6b0;

typedef struct {
    u8 pad0[0x1840];
    u8 f1840;
} S_e76b0;

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0x23];
    s16 f34;
    s16 f36;
} S_bf98;

extern void func_80043620(void);
extern void *func_80043988(void *, Spr978a4 *, s32, s32);
extern void func_800478ac(Spr978a4 *, s32, s32);
extern void func_800478b8(Spr978a4 *, u16, u16);
extern void func_800479bc(Spr978a4 *, s32, u16);

extern u32 D_800c52dc;
extern S_c76b0 D_800c76b0;
extern S_df6b0 D_800df6b0;
extern S_e76b0 D_800e76b0;
extern S_bf98 D_8012bf98;
extern s32 D_8012f530;
extern Coord978a4 D_801313c8[];

void func_800978a4(void) {
    u32 p1 = D_800c52dc + 0x3C004;
    u32 p0 = D_800c52dc + 0x3BB64;
    Spr978a4 *spr;
    u32 i;
    s32 bx;
    s32 by;
    u32 mode;

    if (p0 < p1) {
        p0 = p1;
    }
    spr = (Spr978a4 *)(p0 + 1740);
    i = 7;
    bx = D_8012bf98.f34;
    by = D_8012bf98.f36;
    mode = D_800c76b0.f21488;
    D_801313c8[4].y = (mode - 6) * 15 + 93;
    do {
        i--;
        func_800479bc(spr, 5, (mode >> 1) * 30);
        func_800478b8(spr, D_801313c8[i].x + bx, D_801313c8[i].y + by);
        func_80043620();
        D_800df6b0.f204 = func_80043988(D_800df6b0.f204, spr, 0, 0);
        spr++;
    } while (i >= 6);

    do {
        i--;
        func_800478b8(spr, D_801313c8[i].x + bx, D_801313c8[i].y + by);
        if (D_8012bf98.f10 != 1 || i != 2) {
            D_800df6b0.f204 = func_80043988(D_800df6b0.f204, spr, 0, 0);
        }
        spr++;
    } while (i >= 3);

    do {
        i--;
        func_800478b8(spr, D_801313c8[i].x + bx, D_801313c8[i].y + by);
        if (i != 0) {
            func_800479bc(spr, 80, (mode >> 1) * 30);
        } else {
            if (D_800e76b0.f1840 == 78) {
                func_800478ac(spr, 80, 90);
            }
            if (D_800e76b0.f1840 == 82) {
                func_800478ac(spr, 80, 120);
            }
        }
        spr->fC = &D_8012f530;
        spr->fA = 512;
        D_800df6b0.f204 = func_80043988(D_800df6b0.f204, spr, 0, 0);
        spr++;
    } while (i != 0);
}
