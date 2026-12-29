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
    u8 pad0[4];
    u32 f04;
    u8 pad08[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x41];
    u8 f1ED;
    u8 pad1EE[4];
    s16 f1F2;
    u8 pad1F4[10];
    s16 f1FE;
    u8 pad200[0x8C];
    u32 f28C;
    u8 pad290[0x24];
    s16 f2B4;
    s16 f2B6;
    u16 f2B8;
    u16 f2BA;
} Obj7c724;

typedef struct {
    u8 pad0[6];
    u8 f06;
} Obj7c724_06;

typedef struct {
    u8 pad0[8];
    u8 f08;
} Target7c724;

typedef struct {
    u8 pad0[0x19A7A];
    u16 f19A7A;
    u8 pad19A7C[9];
    u8 f19A85;
    u8 pad19A86[0x22];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x7EAB];
    u8 f2195F;
} GlobalC76B0;

extern s32 func_80032e74(void *, s32, s32, s32);
extern u32 func_80033160(void *, void *);
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e1130;
extern u8 D_8011b220[];
extern void (*D_8011b250[])(void *, u16);
extern Target7c724 *D_8011b54c;

void func_8007c724(Obj7c724 *arg0) {
    s32 res;
    s32 ok;

    if (((Obj7c724_06 *)arg0)->f06 == 0) {
        s32 ratio;
        arg0->f1ED = 0;
        ratio = (arg0->f1F2 << 12) / arg0->f1FE;
        if (D_800c76b0.f2195F & 1) {
            arg0->f1ED = 1;
        }
        if (ratio < 2000) {
            arg0->f1ED = 1;
        }
        if (ratio < 800) {
            arg0->f1ED = 2;
        }
    }
    if (D_8011b54c != NULL && (D_800c76b0.f19A7A & 1)) {
        D_8011b250[D_8011b220[D_8011b54c->f08 - 16]](arg0, arg0->f1AA);
    }
    res = func_80032e74(arg0, arg0->f2B4, arg0->f2B6, 0x400);
    if (arg0->f2B8 & 0x8000) {
        u32 cmd = 0x01010000;
        if (res != 0) cmd = 0x010C0000;
        arg0->f04 = cmd;
        return;
    }
    if ((arg0->f1AA & 0xF) == 10 && arg0->f2BA > 500) {
        u32 cmd = 0x01010000;
        if (res != 0) cmd = 0x010C0000;
        arg0->f04 = cmd;
        return;
    }
    if (arg0->f2BA > 3000) {
        u32 cmd = 0x01010000;
        if (res != 0) cmd = 0x010C0000;
        arg0->f04 = cmd;
        return;
    }
    if (arg0->f2BA > 6000) {
        u32 cmd = 0x01020000;
        if (res != 0) cmd = 0x010D0000;
        arg0->f04 = cmd;
        return;
    }
    ok = 0;
    if (arg0->f28C < 4000 && D_800c76b0.f19A85 == 2 && !(func_80033160(arg0, &D_800e1130) & 0xFF)) {
        ok = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x200) == 0;
    }
    if (ok) {
        arg0->f04 = 0x01030000;
        return;
    }
    {
        s32 ok2 = 0;
        if (arg0->f28C < 1000 && D_800c76b0.f19A85 == 1 && !(func_80033160(arg0, &D_800e1130) & 0xFF)) {
            ok2 = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x200) == 0;
        }
        if (ok2) {
            arg0->f04 = 0x01030000;
        }
    }
}
