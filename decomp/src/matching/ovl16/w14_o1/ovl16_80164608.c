typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x1828C];
    u8 ***f1828C;
    u8 pad18290[0x17D0];
    u32 f19A60;
} GlobalC76B0;

extern s32 func_80033648();
extern s32 func_80040e58();
extern s32 func_8004d3a0();
extern s32 func_8004da40();
extern s32 func_8004dcb8();
extern s32 func_800653d0();
extern s32 func_80082200();
extern void func_800837d0();
extern s32 func_800838c0();
extern s32 ovl16_8016237c();
extern s32 ovl16_80162e10();
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e1158;
extern u8 **D_800e13e8[];
extern void (*ovl16_D_80167488[])(void *, s32, s32);
extern SVECTOR ovl16_D_80167538;

void ovl16_80164608(u8 *arg0) {
    VECTOR sp10;
    VECTOR sp20;
    SVECTOR sp30;
    SVECTOR sp38;
    u8 *parts;
    u8 ***pp;

    parts = *(u8 **)(arg0 + 0x234);
    func_800653d0(arg0, &D_800e1158, 0, 0);
    if (D_800c76b0.f19A60 & 0x20000000) {
        return;
    }
    *(s32 *)&ovl16_D_80167538.vx = 0;
    ovl16_D_80167538.vz = 0;
    if (*(u8 *)(arg0 + 0x26F) & 0x7F) {
        *(u8 *)(arg0 + 0x26F) -= 1;
    }
    if (*(u8 *)(arg0 + 0x2CA) != 0) {
        *(u8 *)(arg0 + 0x2CA) -= 1;
    }
    ovl16_D_80167488[*(u8 *)(arg0 + 4)](arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218));
    ovl16_80162e10(arg0, *(u8 *)(arg0 + 0x2CE));
    if (ovl16_D_80167538.vx != 0 || ovl16_D_80167538.vy != 0 || ovl16_D_80167538.vz != 0) {
        func_800838c0(arg0 + 0x28, arg0 + 0x1D8, arg0 + 0x1B8, &ovl16_D_80167538);
        *(u16 *)(arg0 + 0x1D8) = (*(u16 *)(arg0 + 0x1D8) + 0x40) & ~0x7F;
        *(u16 *)(arg0 + 0x1DA) = (*(u16 *)(arg0 + 0x1DA) + 0x40) & ~0x7F;
        *(u16 *)(arg0 + 0x1DC) = (*(u16 *)(arg0 + 0x1DC) + 0x40) & ~0x7F;
        func_80040e58(arg0 + 0x1D8, *(void **)(arg0 + 0x70));
    }
    ovl16_8016237c(arg0);
    if (!(*(u16 *)(arg0 + 0x2C8) & 4)) {
        func_80033648(arg0);
    }
    if (*(void (**)(u8 *))(arg0 + 0x2D8) != NULL) {
        (*(void (**)(u8 *))(arg0 + 0x2D8))(arg0);
    }
    sp10.vx = *(s32 *)(parts + 0x4C);
    sp10.vy = *(s32 *)(parts + 0x50);
    sp10.vz = *(s32 *)(parts + 0x54);
    func_8004da40(arg0, &sp10);
    *(u8 *)(arg0 + 0xD) = 0xFF;
    for (pp = (u8 ***)D_800e13e8; pp != D_800c76b0.f1828C; pp++) {
        u8 *other = (u8 *)*pp;
        if (arg0 != other && (*(u32 *)other & 1)) {
            func_8004d3a0(other, arg0);
        }
    }
    func_80082200(&sp38, 0, 8);
    sp38.vx = *(s16 *)(arg0 + 0x2D6);
    sp30 = sp38;
    func_800837d0(*(s16 *)(arg0 + 0x66), &sp30, &sp30);
    sp20.vx = *(s32 *)(parts + 0x1C4) + sp30.vx;
    sp20.vy = *(s32 *)(parts + 0x1C8) + sp30.vy;
    sp20.vz = *(s32 *)(parts + 0x1CC) + sp30.vz;
    func_8004da40(arg0, &sp20);
    if (*(u16 *)(arg0 + 0x2C8) & 0x100) {
        *(u16 *)(arg0 + 0x2C8) &= 0xFEFF;
        *(u16 *)(arg0 + 0x1B4) = *(u16 *)(arg0 + 0x122);
        *(u16 *)(arg0 + 0x1B6) = *(u16 *)(arg0 + 0x12A);
    } else {
        func_8004dcb8(arg0, 0x400);
    }
    func_8004da40(arg0, &sp10);
}
