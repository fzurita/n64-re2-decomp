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
    u8 pad08[0x20];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x66 - 0x34];
    u16 f66;
    u8 pad68[0x1AC - 0x68];
    u32 f1AC;
    u8 pad1B0[0x1F4 - 0x1B0];
    s16 f1F4;
    u8 pad1F6[0x260 - 0x1F6];
    s16 f260;
    s16 f262;
    u8 pad264[0x2B8 - 0x264];
    u16 f2B8;
    u16 f2BA;
    s16 f2BC;
    u16 pad2BE;
    s16 f2C0;
} Obj7fb80;

typedef struct {
    u8 pad0[0x19A85];
    u8 f19A85;
} GlobalC76B0;

extern s16 func_80032d14(s32, s32, s32, s32);
extern void func_80032dbc(Obj7fb80 *, s32, s32, s32);
extern s32 func_80032e74(Obj7fb80 *, s32, s32, s32);
extern u8 func_80033160(Obj7fb80 *, void *);
extern u32 func_80033604(void);
extern void func_8004e774(Obj7fb80 *);
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e1130;
extern Obj7fb80 *D_8011b54c;
extern u16 D_8011b560;

static __inline__ void split_cse2(Obj7fb80 *arg0, s32 flag) {
    s32 a = (flag != 0 && arg0 != NULL) ? 1 : 0;
    s32 b = (a != 0 && arg0 != NULL) ? 1 : 0;
    if (b) {
        arg0->f1F4 = 1;
    }
}

void func_8007fb80(Obj7fb80 *arg0) {
    Obj7fb80 *target = D_8011b54c;
    u32 dist = D_8011b560;
    u16 v;

    if ((arg0->f1AC & 1) && !(arg0->f2B8 & 0x1000)) {
        if (++arg0->f2C0 >= 61) {
            s32 r;
            arg0->f2B8 |= 0x1000;
            r = ((((s32)(func_80033604() & 0xFF) >> (func_80033604() & 3)) & 1) << 8) - 0x880;
            arg0->f2C0 = 15;
            arg0->f2BC = arg0->f66 - r;
            if (target != NULL && dist < 3000) {
                arg0->f2BC = func_80032d14((s16)arg0->x, (s16)arg0->z, (s16)target->x, (s16)target->z);
                arg0->f2C0 = 30;
            }
            arg0->f04 = 0x01020000;
            return;
        }
    }
    if (!(arg0->f1AC & 1) && !(arg0->f2B8 & 0x1000)) {
        arg0->f2C0 = 0;
    }
    if (arg0->f2B8 & 0x2000) {
        if (target != NULL) {
            if (dist < 5000) {
                arg0->f04 = 0x01020000;
                return;
            }
            if (dist > 7000) {
                arg0->f04 = 0x01000000;
                return;
            }
            func_80032dbc(arg0, target->x, target->z, -40);
        }
        if (arg0->f2BA < 4000) {
            arg0->f2B8 &= ~0x2000;
        }
        return;
    }
    v = arg0->f2BA;
    if (v > 8000) {
        arg0->f1F4 = 0;
        arg0->f2B8 |= 0x2000;
        split_cse2(arg0, 0);
        {
            u32 c04;
            v = arg0->f2B8;
            do { c04 = 0x01000000; } while (0);
            do { v &= ~0x1000; } while (0);
            arg0->f04 = c04;
            arg0->f2B8 = v;
        }
        return;
    }
    if (v < 150) {
        arg0->f04 = 0x010B0000;
        return;
    }
    if (v > 2000) {
        arg0->f04 = 0x01020000;
        return;
    }
    if (v < 2000 && D_800c76b0.f19A85 == 2 && func_80033160(arg0, &D_800e1130) == 0) {
        arg0->f04 = 0x01030000;
        return;
    }
    if (target != NULL && dist < 1500 && func_80032e74(arg0, target->x, target->z, 1200) == 0 && !(arg0->f1AC & 1)) {
        func_80032dbc(arg0, target->x, target->z, -40);
    } else {
        func_80032dbc(arg0, arg0->f260, arg0->f262, 40);
    }
    func_8004e774(arg0);
}
