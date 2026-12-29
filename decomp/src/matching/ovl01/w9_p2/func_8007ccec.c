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

extern void func_80032dbc(void *, s32, s32, s32);
extern s32 func_80032e74(void *, s32, s32, s32);
extern void func_80032ef4(void *, s32, s32);
extern u8 func_80033160(void *, void *);
extern u32 func_80033604(void);
extern void func_8004e774(void *);

typedef struct {
    u8 pad0[0x19A85];
    u8 f19A85;
} S_800c76b0;

typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9[0x1F];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
} Sub_b54c;

typedef struct {
    u8 pad0[4];
    u32 f4;
    u8 pad8[0x5E];
    u16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u32 f1AC;
    u8 pad1B0[0x3D];
    s8 f1ED;
    u8 pad1EE[0x72];
    s16 f260;
    s16 f262;
    u8 pad264[0x28];
    u32 f28C;
    u8 pad290[0x28];
    u16 f2B8;
    u16 f2BA;
    s16 f2BC;
    u16 pad2BE;
    s16 f2C0;
} Arg_7ccec;

extern S_800c76b0 D_800c76b0;
extern s32 D_800e1130;
extern u8 D_8011b220[];
extern void (*D_8011b268[])(void *, u16);
extern Sub_b54c *D_8011b54c;
extern u16 D_8011b560;

void func_8007ccec(Arg_7ccec *arg0) {
    Sub_b54c *p = D_8011b54c;
    u32 dist = D_8011b560;

    if (arg0->f1AC & 1) {
        if (!(arg0->f2B8 & 0x1000)) {
            if (++arg0->f2C0 > 60) {
                s32 r1;
                s32 r2;
                s32 off;
                arg0->f2B8 |= 0x1000;
                r1 = func_80033604();
                r2 = func_80033604();
                off = ((((s32)(r1 & 0xFF) >> (r2 & 3)) & 1) << 8) - 0x880;
                arg0->f2C0 = 30;
                arg0->f2BC = arg0->f66 - off;
                return;
            }
        }
    }
    if (!(arg0->f1AC & 1) && !(arg0->f2B8 & 0x1000)) {
        arg0->f2C0 = 0;
    }
    if ((arg0->f2B8 & 0x1000) && arg0->f2C0 != 0) {
        func_80032ef4(arg0, arg0->f2BC, 40);
        if (--arg0->f2C0 == 0) {
            arg0->f2B8 &= ~0x1000;
        }
        return;
    }
    if (p != NULL) {
        if (arg0->f1ED != 0) {
            D_8011b268[D_8011b220[p->f8 - 16]](arg0, arg0->f1AA);
        }
        if (dist < 2000 && dist < arg0->f28C) {
            D_8011b268[D_8011b220[p->f8 - 16]](arg0, arg0->f1AA);
        }
    }
    if (arg0->f2BA < 300) {
        arg0->f4 = 0x010B0000;
        return;
    }
    if (arg0->f2BA > 5000) {
        arg0->f4 = 0x01020000;
        return;
    }
    if (arg0->f2BA < 2000 && D_800c76b0.f19A85 == 2 && !func_80033160(arg0, &D_800e1130)) {
        arg0->f4 = 0x01030000;
        return;
    }
    if (dist < 1500 && func_80032e74(arg0, p->f28, p->f30, 1200) == 0 && !(arg0->f1AC & 1)) {
        func_80032dbc(arg0, p->f28, p->f30, -40);
    } else {
        func_80032dbc(arg0, arg0->f260, arg0->f262, 40);
    }
    func_8004e774(arg0);
}
