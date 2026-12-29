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
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A5C];
        u32 f1A5C;
    } s18000;
} GameState;

extern void func_80032b5c(void *, s32);
extern void func_800334c8(void *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, void *);
extern void func_80066288(void *, void *);
extern void func_80077d18(s32, void *);
extern s32 func_80089d54(void *, s32, s32, s32);

extern GameState D_800c76b0;

void ovl29_801649ac(u8 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv;
    u8 *p;
    u8 *p2;

    *(s8 *)(arg0 + 0x2B5) = 0;
    *(u16 *)(arg0 + 0x2B8) |= 0x80;
    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(s32 *)(arg0 + 0x1E8) = 0x0E000F00;
        *(u8 *)(arg0 + 6) = 1;
        {
            u8 *q = *(u8 **)(arg0 + 0x234);
            sv.vx = 0x190;
            sv.vy = 0x64;
            sv.vz = 0;
            func_80037780(0x13D0, *(s16 *)(arg0 + 0x66), q + 0x4A0, &sv);
        }
        *(u8 *)(arg0 + 0x25C) |= 2;
        *(u16 *)(arg0 + 0x1F6) = *(u16 *)(arg0 + 0x1F2);
        func_80077d18(0xC, arg0);
        D_800c76b0.s18000.f1A5C &= ~8;
        /* fallthrough */
    case 1:
        if (*(u8 *)(arg0 + 0x1E9) == 0x1E || *(u8 *)(arg0 + 0x1E9) == 0x23 || *(u8 *)(arg0 + 0x1E9) == 0x32) {
            u8 *q = *(u8 **)(arg0 + 0x234);
            sv.vx = 0x12C;
            sv.vy = 0;
            sv.vz = 0;
            func_80037780(0x13D0, *(s16 *)(arg0 + 0x66), q + 0x4A0, &sv);
        }
        if (*(u8 *)(arg0 + 0x1E9) >= 6 && *(u8 *)(arg0 + 0x1E9) < 0x19) {
            p2 = *(u8 **)(arg0 + 0x234);
            sv.vx = 0x190;
            sv.vy = -0x2C - (s32)((func_80033604() & 0xFF) * 2);
            sv.vz = 0x80 - (func_80033604() & 0xFF);
            p = p2 + 0x2F0;
            func_80037780(0x17B8, (func_80033604() & 0xFF) * 0x10, p2 + 0x328, &sv);
            sv.vy = -0x2C - (s32)((func_80033604() & 0xFF) * 2);
            sv.vz = 0x80 - (func_80033604() & 0xFF);
            func_80037780(0x117B8, (func_80033604() & 0xFF) * 0x10, p2 + 0x328, &sv);
            if (*(u8 *)(arg0 + 0x1E9) == 0xF) {
                *(u32 *)(p) |= 0x80;
                *(s32 *)(p + 0x130) = 0x101030;
                *(s32 *)(p + 0x134) = 0x101020;
            }
        }
        if (*(u16 *)(arg0 + 0x136) < 0x44CU) {
            *(u16 *)(arg0 + 0x136) += 5;
            *(u16 *)(arg0 + 0x138) += 5;
            *(u16 *)(arg0 + 0x12C) += 5;
            *(u16 *)(arg0 + 0x12E) += 5;
        }
        p = *(u8 **)(arg0 + 0x234) + 0x2F0;
        *(u16 *)(*(u8 **)(p + 0x120) + 0x10) -= (*(u8 *)(arg0 + 0x1E9) & 1) << 7;
        if (*(u8 *)(arg0 + 0x1E9) >= 0x3D && *(u8 *)(arg0 + 0x1E9) < 0x5C) {
            *(u16 *)(*(u8 **)(p + 0x120) + 0x10) += 0x40;
            *(u16 *)(*(u8 **)(p + 0x120) + 0xC) += 0x80;
        }
        func_80066288(arg0, p);
        *(u16 *)(*(u8 **)(p + 0x120) + 0x10) += (*(u8 *)(arg0 + 0x1E9) & 1) << 7;
        if (*(u8 *)(arg0 + 0x1E9) >= 0x15) {
            p = *(u8 **)(arg0 + 0x234) + 0x178;
            *(u16 *)(*(u8 **)(p + 0x120) + 0xC) += 0x40;
            if (*(s16 *)(*(u8 **)(p + 0x120) + 0xC) > 0x1000) {
                *(u16 *)(*(u8 **)(p + 0x120) + 0xC) = 0x1000;
                *(u16 *)(arg0 + 0x2B8) |= 0x20;
            }
            func_80066288(arg0, p);
        }
        if (*(u8 *)(arg0 + 0x1E9) >= 0x15 && *(u8 *)(arg0 + 0x1E9) < 0x3E && !(*(u8 *)(arg0 + 0x1E9) & 3)) {
            u8 *q = *(u8 **)(arg0 + 0x234);
            sv.vx = 0x16C - (func_80033604() & 0x7F);
            sv.vy = 0xC8;
            sv.vz = 0x16C - (func_80033604() & 0x7F);
            q += 0x328;
            func_80037780(0x13D0, *(s16 *)(arg0 + 0x66), q, &sv);
            sv.vz = -0xEC - (func_80033604() & 0x7F);
            func_80037780(0x13D0, *(s16 *)(arg0 + 0x66), q, &sv);
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0x28) {
            p = *(u8 **)(arg0 + 0x234) + 0x178;
            *(u32 *)(p) |= 0x80;
            *(s32 *)(p + 0x130) = 0x101040;
            *(s32 *)(p + 0x134) = 0x101020;
        }
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            *(s32 *)(arg0 + 4) = 0x01010000;
            *(s8 *)(arg0 + 0x2B6) = 0xA;
            *(u8 *)(arg0 + 0x25C) &= 0xFD;
            *(u16 *)(arg0 + 0x2B8) = (*(u16 *)(arg0 + 0x2B8) & 0xFF7F) | 0x100;
            *(u16 *)(arg0 + 0x1F2) = *(u16 *)(arg0 + 0x1F6);
            if (*(s16 *)(arg0 + 0x1F2) > 0x64) {
                *(u16 *)(arg0 + 0x1F2) = 0x64;
            }
            return;
        }
        func_80032b5c(arg0, 0);
        break;
    }
    *(u16 *)(arg0 + 0x1F2) = 0x2328;
}
