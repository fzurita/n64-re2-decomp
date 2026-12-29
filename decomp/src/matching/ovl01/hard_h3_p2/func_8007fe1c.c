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
    u32 f4;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x144];
    u32 f1AC;
    u8 pad1B0[0x44];
    s16 f1F4;
    u8 pad1F6[0x6A];
    s16 f260;
    s16 f262;
    u8 pad264[0x54];
    u16 f2B8;
    u16 f2BA;
    s16 f2BC;
    u8 pad2BE[2];
    s16 f2C0;
} S_en;

typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
} S_tgt;

extern s16 func_80032d14(s16, s16, s16, s16);
extern void func_80032dbc(S_en *, s32, s32, s32);
extern s32 func_80032e74(S_en *, s32, s32, s32);
extern void func_80032ef4(S_en *, s16, s32);
extern s32 func_80033604(void);
extern void func_8004e774(S_en *);
extern S_tgt *D_8011b54c;
extern u16 D_8011b560;

void func_8007fe1c(S_en *arg0) {
    S_tgt *tgt;
    u32 dist;
    u8 r;
    s32 ang;
    u16 fl;
    u32 res;

    tgt = D_8011b54c;
    dist = D_8011b560;
    if ((arg0->f1AC & 1) && !(arg0->f2B8 & 0x1000)) {
        arg0->f2C0++;
        if (arg0->f2C0 >= 0x3D) {
            arg0->f2B8 |= 0x1000;
            r = func_80033604();
            ang = ((((s32)r >> (func_80033604() & 3)) & 1) << 8) - 0x880;
            arg0->f2C0 = 0xF;
            arg0->f2BC = arg0->f66 - ang;
            if (tgt != NULL && dist < 0xBB8) {
                arg0->f2BC = func_80032d14((s16)arg0->f28, (s16)arg0->f30, (s16)tgt->f28, (s16)tgt->f30);
                arg0->f2C0 = 0x1E;
            }
            arg0->f4 = 0x01020000;
            return;
        }
    }
    if (!(arg0->f1AC & 1) && !(arg0->f2B8 & 0x1000)) {
        arg0->f2C0 = 0;
    }
    if ((arg0->f2B8 & 0x1000) && arg0->f2C0 != 0) {
        func_80032ef4(arg0, arg0->f2BC, 0x50);
        arg0->f2C0--;
        if (arg0->f2C0 == 0) {
            arg0->f2B8 &= ~0x1000;
        }
        return;
    }
    if (arg0->f2B8 & 0x2000) {
        if (tgt != NULL) {
            if (dist >= 0x1B59) {
                arg0->f4 = 0x01000000;
                return;
            }
            func_80032dbc(arg0, tgt->f28, tgt->f30, -0x38);
        }
        if (arg0->f2BA < 0xBB8) {
            arg0->f2B8 &= ~0x2000;
        }
        return;
    }
    if (arg0->f2BA >= 0x1F41) {
        arg0->f1F4 = 0;
        arg0->f2B8 |= 0x2000;
        arg0->f4 = 0x01000000;
        fl = arg0->f2B8;
        res = fl & 0xEFFF;
        arg0->f2B8 = res;
        return;
    }
    if (arg0->f2BA < 0x3E8) {
        arg0->f4 = 0x01010000;
        return;
    }
    if (tgt != NULL && dist < 0x7D0 && func_80032e74(arg0, tgt->f28, tgt->f30, 0x400) == 0 && !(arg0->f1AC & 1)) {
        func_80032dbc(arg0, tgt->f28, tgt->f30, -0x48);
    } else {
        func_80032dbc(arg0, arg0->f260, arg0->f262, 0x48);
    }
    if (((u32)arg0 << 1) & 1U) {
        u32 t = arg0->f4;
        fl = arg0->f2B8;
        res = fl & 0xEFFF;
        arg0->f2BA = res + t;
    }
    func_8004e774(arg0);
}
