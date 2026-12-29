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
    s32 x;
    s32 y;
    s32 z;
} Vec32;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVec4;

typedef struct {
    s16 a0, a1, a2;
    s16 b0, b1, b2;
} EntryC;

typedef struct {
    u8 pad0[8];
    u8 f08;
    u8 pad09[0x28 - 9];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x254 - 0x34];
    void *f254;
    u8 pad258[0x274 - 0x258];
    s16 f274;
    s16 f276;
    u8 pad278[0x2B4 - 0x278];
    s16 f2B4;
    s16 f2B6;
    u16 f2B8;
    s16 f2BA;
} Obj7ba00;

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x19AA8 - 0x19A60];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x19D3C - 0x19AB4];
    Obj7ba00 *f19D3C;
} GlobalC76B0;

extern s32 func_80040bb4(s32);
extern void func_800653d0(Obj7ba00 *, Vec32 *, s32, s32);
extern u8 func_8006568c(s32, s32);
extern void func_800805fc(s32, s32, s32, SVec4 *);
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e1130;
extern EntryC D_8011af30[];

void func_8007ba00(Obj7ba00 *arg0) {
    Vec32 sp10;
    SVec4 sp20;
    s32 idx;
    s32 dx, dz;

    idx = 0;
    if (arg0->f08 == 0x45 || arg0->f08 == 0x4F) {
        idx = 1;
    }
    if (!(D_800c76b0.f19A5C & 0x10000000) || arg0 != D_800c76b0.f19D3C) {
        sp10.x = arg0->f274;
        sp10.z = arg0->f276;
        sp10.y = 0;
        func_800653d0(arg0, &sp10, 0, 0);
        return;
    }
    switch (arg0->f2B8 & 3) {
    case 0:
        func_800805fc(D_8011af30[idx].a0, D_8011af30[idx].a1, D_8011af30[idx].a2, &sp20);
        arg0->f2B4 = sp10.x = sp20.x;
        sp10.y = sp20.y;
        arg0->f2B6 = sp10.z = sp20.z;
        break;
    case 1:
        sp10.x = arg0->f2B4;
        sp10.y = 0;
        sp10.z = arg0->f2B6;
        break;
    case 2:
        func_800805fc(D_8011af30[idx].b0, D_8011af30[idx].b1, D_8011af30[idx].b2, &sp20);
        arg0->f2B4 = sp10.x = sp20.x;
        sp10.y = sp20.y;
        arg0->f2B6 = sp10.z = sp20.z;
        break;
    }
    if (func_8006568c((s16)sp10.x, (s16)sp10.z) == 0xFF) {
        arg0->f2B4 = D_800c76b0.f19AA8;
        arg0->f2B6 = D_800c76b0.f19AB0;
        sp10.x = D_800c76b0.f19AA8;
        sp10.z = D_800c76b0.f19AB0;
    }
    func_800653d0(arg0, &sp10, 0, 0);
    dx = arg0->x - arg0->f2B4;
    dz = arg0->z - arg0->f2B6;
    arg0->f254 = &D_800e1130;
    arg0->f2BA = func_80040bb4(dx * dx + dz * dz);
}
