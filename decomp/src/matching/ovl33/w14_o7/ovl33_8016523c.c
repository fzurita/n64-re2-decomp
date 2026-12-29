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
        u8 pad0[0x1D38];
        u32 *f1D38[16];
    } s18000;
} GameState;

extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, void *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80077d18(s32, void *);
extern u32 func_800844e4(s32);
extern s32 func_80089d54(void *, s32, s32, s32);

extern GameState D_800c76b0;

void ovl33_8016523c(u8 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv;
    u8 *p;

    p = *(u8 **)(arg0 + 0x234);
    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        p = *(u8 **)(arg0 + 0x234);
        *(s32 *)(arg0 + 0x1E8) = 0;
        *(u8 *)(arg0 + 6) = 1;
        *(u32 *)(p) |= 1;
        *(s16 *)(arg0 + 0x68) = 0;
        *(s16 *)(arg0 + 0x66) = 0;
        *(s16 *)(arg0 + 0x64) = 0;
        *(u8 *)((u8 *)D_800c76b0.s18000.f1D38[2] + 0x2C4) |= 1 << (*(u8 *)(arg0 + 0x2B4) + 4);
        *(u32 *)(arg0) |= 2;
        *D_800c76b0.s18000.f1D38[*(u8 *)(arg0 + 0x2B4) + 7] |= 2;
        /* fallthrough */
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x40);
        *(s16 *)(p + 0x124) += 0x100;
        if (*(s16 *)(p + 0x124) > 0x800) {
            *(u8 *)(arg0 + 6) = 2;
            *(s32 *)(arg0 + 0x1E8) = (((func_80033604() & 3) + 0x11) << 24) + 0x1F00;
        }
        if (!(*(u8 *)(arg0 + 0x1E9) & 1)) {
            sv.vx = 0x80 - (func_80033604() & 0xFF);
            sv.vy = 0x80 - (func_80033604() & 0xFF);
            sv.vz = 0x80 - (func_80033604() & 0xFF);
            func_80037780((((func_80033604() & 1) + 0x10) << 16) | (((func_80033604() & 0xFF) * 8) + 0x2770), *(s16 *)(arg0 + 0x66), p + 0x38, &sv);
        }
        break;
    case 2:
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x80);
        *(s16 *)(p + 0x124) += 0x100;
        if (*(s16 *)(p + 0x124) > 0x1000) {
            *(u8 *)(arg0 + 6) = 3;
            *(s32 *)(arg0 + 0x1E8) = (((func_80033604() & 1) + 0x11) << 24) + 0x1F00;
            *(s8 *)(arg0 + 0x2B5) = 1;
            *(s16 *)(arg0 + 0x1F4) = (func_80033604() & 0x1F) + 0x64;
            *(s16 *)(arg0 + 0x1F6) = 0;
            *(u8 *)(arg0 + 0x206) = 3;
        }
        if (!(*(u8 *)(arg0 + 0x1E9) & 3)) {
            sv.vx = 0x80 - (func_80033604() & 0xFF);
            sv.vy = 0x80 - (func_80033604() & 0xFF);
            sv.vz = 0x80 - (func_80033604() & 0xFF);
            func_80037780((((func_80033604() & 1) + 0x10) << 16) | (((func_80033604() & 0xFF) * 8) + 0x1FA0), *(s16 *)(arg0 + 0x66), p + 0x38, &sv);
        }
        break;
    case 3:
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            *(s32 *)(arg0 + 0x1E8) = (((func_80033604() & 1) + 0x11) << 24) + 0x1F00;
        }
        if (--(*(s16 *)(arg0 + 0x1F4)) == -1) {
            *(u8 *)(arg0 + 6) = 4;
            *(s32 *)(arg0 + 0x1E8) = (((func_80033604() & 1) + 0x13) << 24) + 0x3F00;
            *(u8 *)(arg0 + 0x206) = 3;
        }
        if (!(*(u8 *)(arg0 + 0x1E9) & 7)) {
            sv.vx = 0x80 - (func_80033604() & 0xFF);
            sv.vy = 0x80 - (func_80033604() & 0xFF);
            sv.vz = 0x80 - (func_80033604() & 0xFF);
            func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x1FA0), *(s16 *)(arg0 + 0x66), p + 0x38, &sv);
        }
        break;
    case 4:
        func_80089d54(arg0, arg1, arg2, 0x40);
        *(s32 *)(arg0 + 0x2C) += *(s16 *)(arg0 + 0x1F4);
        *(s16 *)(arg0 + 0x1F4) += 2;
        if (*(s16 *)(arg0 + 0x1F4) > 0x3C) {
            *(s16 *)(arg0 + 0x1F4) += 0x1E;
        } else {
            if (!(*(u8 *)(arg0 + 0x1E9) & 1)) {
                func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x1FA0), *(s16 *)(arg0 + 0x66), p + 0x38, NULL);
            }
            if (!(*(u8 *)(arg0 + 0x1E9) & 7)) {
                sv.vx = 0x80 - (func_80033604() & 0xFF);
                sv.vy = 0x80 - (func_80033604() & 0xFF);
                sv.vz = 0x80 - (func_80033604() & 0xFF);
                func_80037780((((func_80033604() & 1) + 0x10) << 16) | (((func_80033604() & 0xFF) * 8) + 0x1FA0), *(s16 *)(arg0 + 0x66), p + 0x38, &sv);
            }
        }
        if (*(s32 *)(arg0 + 0x2C) >= -0x31) {
            *(s32 *)(arg0 + 0x2C) -= *(s16 *)(arg0 + 0x1F4);
            *(s16 *)(arg0 + 0x1F4) = (s16)(*(s16 *)(arg0 + 0x1F4) * -1) >> 4;
            if (--(*(s8 *)(arg0 + 0x206)) == -1) {
                *(u8 *)(arg0 + 6) = 5;
                *(s16 *)(arg0 + 0x1F4) = 0x96;
            }
            func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x1FA0), *(s16 *)(arg0 + 0x66), p + 0x38, NULL);
            func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x1FA0), *(s16 *)(arg0 + 0x66), p + 0x1B0, NULL);
            func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x1FA0), *(s16 *)(arg0 + 0x66), p + 0x328, NULL);
            func_80077d18(1, arg0);
            func_80052bd0(3, 0);
            func_80052c6c(0xA, 0xFA, 0);
        }
        break;
    case 5:
        if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
            *(s32 *)(arg0 + 0x1E8) = (((func_80033604() & 1) + 0x13) << 24) + 0x3F00;
        }
        if (--(*(s16 *)(arg0 + 0x1F4)) == -1) {
            s32 r = (s32)(func_80033604() & 0xFF) + (s32)(func_80033604() & 0xFF);
            *(u8 *)(arg0 + 6) = 6;
            *(s32 *)(arg0 + 0x1E8) = (((r % 3) + 9) << 24) + 0x7F00;
        }
        if (!(*(u16 *)(arg0 + 0x1F4) & 3)) {
            *(s32 *)(p + 0x60) -= 0x010101;
            *(u32 *)(p + 0xCC) = func_800844e4(*(s32 *)(p + 0x60)) | 0xFF;
        }
        if (!(*(u8 *)(arg0 + 0x1E9) & 1)) {
            sv.vx = 0x80 - (func_80033604() & 0xFF);
            sv.vy = 0x80 - (func_80033604() & 0xFF);
            sv.vz = 0x80 - (func_80033604() & 0xFF);
            func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x1FA0), *(s16 *)(arg0 + 0x66), p + 0x38, &sv);
        }
        break;
    case 6:
        func_80089d54(arg0, arg1, arg2, 0x20);
        *(s16 *)(p + 0x124) -= 6;
        *(s16 *)(p + 0x126) -= 0x20;
        *(s16 *)(p + 0x128) += 0x10;
        if ((*(s32 *)(p + 0x60) & 0xFF) != 0x20) {
            *(s32 *)(p + 0x60) -= 1;
        }
        if (*(s32 *)(p + 0x60) & 0xFF00) {
            *(s32 *)(p + 0x60) -= 0x100;
        }
        if ((*(s32 *)(p + 0x60) & 0xFF0000) != 0x300000) {
            *(s32 *)(p + 0x60) -= 0x10000;
        }
        *(u32 *)(p + 0xCC) = func_800844e4(*(s32 *)(p + 0x60)) | 0xFF;
        if (*(u8 *)(arg0 + 0x1EA) == 0x40) {
            *(u8 *)(arg0 + 6) = 7;
        }
        break;
    case 7:
        break;
    }
}
