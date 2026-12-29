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
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x19D3C];
    void *unk_19D3C;
} GlobalC76B0;

extern s32 func_80032b5c();
extern s32 func_80032d14();
extern s32 func_80033604(void);
extern s32 func_80040e58();
extern s32 func_8004276c();
extern s32 func_80089d54();
extern s32 ovl17_80166b04();
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e1130;

void ovl17_80162d9c(void *arg0, s32 arg1, s32 arg2) {
    MATRIX sp10;
    SVECTOR sp30;
    void *a3;
    s32 s0;

    if (*(u8 *)((s8 *)arg0 + 0x2D3) != 0) {
        a3 = D_800c76b0.unk_19D3C;
    } else {
        a3 = &D_800e1130;
    }
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x08000300;
        *(u8 *)((s8 *)arg0 + 6) = 1;
        sp30.vy = func_80032d14(
            *(s16 *)((s8 *)arg0 + 0x2A),
            *(s16 *)((s8 *)arg0 + 0x32),
            *(s16 *)((s8 *)a3 + 0x2A),
            *(s16 *)((s8 *)a3 + 0x32));
        sp30.vx = 0;
        { s32 r1 = func_80033604(); s32 r2 = func_80033604(); s32 t = (r1 & 0xFF) + 0x380; sp30.vy += t + ((r2 & 1) << 0xB); }
        sp30.vz = 0;
        *(s16 *)((s8 *)arg0 + 0x1F4) = sp30.vy;
        func_80040e58(&sp30, &sp10);
        sp30.vx = (func_80033604() & 0x3F) + 0x190;
        sp30.vy = 0;
        sp30.vz = 0;
        func_8004276c(&sp10, &sp30, (s8 *)arg0 + 0x1E0);
    case 1:
        *(u16 *)((s8 *)arg0 + 0x66) += ovl17_80166b04(arg0, 0x60);
        func_80032b5c(arg0, *(s16 *)((s8 *)arg0 + 0x2B6) + *(s16 *)((s8 *)arg0 + 0x1F4), *(s16 *)((s8 *)arg0 + 0x2B6));
        *(u8 *)((s8 *)arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x400);
        break;
    case 2:
        *(s32 *)((s8 *)arg0 + 4) = 0x01000000;
        *(s16 *)((s8 *)arg0 + 0x2BA) = 0;
        break;
    }
}
