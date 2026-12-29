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
    u8 a;
    u8 b;
    u8 c;
    u8 pad;
} Slot4;

typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad19A60[0x21818 - 0x19A60];
    Slot4 f21818[12];
} GlobalC76B0;

typedef struct {
    u8 f00;
    u8 f01;
    u8 pad02[0xA];
    u8 f0C;
    u8 pad0D[0x26 - 0xD];
    u8 f26;
    u8 f27;
} S_12bf98;

typedef struct {
    u8 pad0[0x5C];
    s16 f5C;
    s16 pad5E;
    s16 f60;
} S_1302d0;

extern void func_800274f8(s32, s32, s32, s32);
extern s32 func_8002767c(s32);
extern void func_80043620(void);
extern void func_8004cd88(s32);
extern void func_8006c070(s32);
extern s32 func_800837ac(void *, s32);
extern void func_8008c25c(s32, s32, s32, s32);
extern s32 func_8008c3a0(void);
extern void func_80095c34(void);
extern void func_800962fc(s32);
extern void func_800969a4(void);
extern void func_80096d90(void);
extern void func_80097174(void);
extern void func_800978a4(void);
extern void func_80097c4c(void);
extern void func_800981d8(s32);
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e8ce0[];
extern s32 D_800e8d98[];
extern S_12bf98 D_8012bf98;
extern S_1302d0 D_801302d0;

void func_8008d370(void) {
    S_12bf98 *m = &D_8012bf98;

    m->f00 = 1;
    m->f01 = 3;
    m->f26 = 0;
    m->f27 = 0;
    if (D_800c76b0.f19A5C >= 0) {
        if (D_800c76b0.f19A5C & 0x04000000) {
            D_801302d0.f5C = 2;
            if (func_800837ac(D_800e8ce0, 0xF) != 0) {
                D_801302d0.f5C = 3;
            }
            if (func_800837ac(D_800e8d98, 0x40) != 0) {
                D_801302d0.f5C = 5;
            }
            if (func_800837ac(D_800e8d98, 0x3C) != 0) {
                D_801302d0.f5C = 6;
            }
            if (func_800837ac(D_800e8d98, 0x4F) != 0) {
                D_801302d0.f5C = 8;
            }
            if (func_800837ac(D_800e8d98, 0x5A) != 0) {
                D_801302d0.f5C = 9;
            }
            if (func_800837ac(D_800e8d98, 0x69) != 0) {
                D_801302d0.f5C = 11;
            }
            if (func_800837ac(D_800e8d98 - 0xC, 0x2B) != 0) {
                D_801302d0.f5C = 12;
            }
            if (func_800837ac(D_800e8d98 - 0x36, 0x24) != 0) {
                D_801302d0.f5C = 14;
            }
        }
    } else if (D_800c76b0.f19A5C & 0x04000000) {
        D_801302d0.f60 = 2;
        if (func_800837ac(D_800e8ce0, 0) != 0) {
            D_801302d0.f60 = 4;
        }
        if (func_800837ac(D_800e8ce0 + 0x2E, 0x40) != 0) {
            D_801302d0.f60 = 6;
        }
        if (func_800837ac(D_800e8ce0 + 0x2E, 0x4F) != 0) {
            D_801302d0.f60 = 9;
        }
        if (func_800837ac(D_800e8ce0 + 0x22, 0x2B) != 0) {
            D_801302d0.f60 = 10;
        }
        if (func_800837ac(D_800e8ce0 - 8, 0x43) != 0) {
            D_801302d0.f60 = 14;
        }
    }
    func_800274f8(0x200, -0x1800, 7, 1);
    do {
        func_8004cd88(1);
        func_80043620();
        func_80096d90();
        func_800978a4();
        func_80097c4c();
        func_800981d8(func_8008c3a0());
        func_800969a4();
        func_80097174();
        func_8008c25c(0x10, 0xAF, 2, D_800c76b0.f21818[m->f0C].a);
        func_80095c34();
        func_800962fc(D_800c76b0.f21818[m->f0C].c);
    } while (func_8002767c(0) == 0);
    func_8006c070(1);
}
