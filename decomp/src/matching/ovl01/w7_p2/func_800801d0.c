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
    u8 pad[0x28];
    s32 f28;
} S801d0Other;

typedef struct {
    s32 f00;
    union {
        s32 f04;
        struct {
            u8 pad[2];
            u8 f06;
            u8 f07;
        } b;
    } u04;
    u8 pad1[0x30 - 8];
    s32 f30;
    u8 pad2[0x1AC - 0x34];
    s32 f1ac;
    u8 pad3[0x1F4 - 0x1B0];
    s16 f1f4;
    u8 pad4[0x260 - 0x1F6];
    s16 f260;
    s16 f262;
    u8 pad5[0x2BA - 0x264];
    u16 f2ba;
} S801d0Obj;

extern void func_80032dbc(S801d0Obj *, s32, s32, s32);
extern S801d0Other *D_8011b54c;
extern u16 D_8011b560;

void func_800801d0(S801d0Obj *arg0) {
    S801d0Other *other = D_8011b54c;
    u32 dist = D_8011b560;

    if (arg0->u04.b.f06 == 0) {
        arg0->f1f4 = 0x32;
    }
    if (arg0->f1f4 != 0) {
        arg0->f1f4--;
    }
    if (arg0->f2ba < 100) {
        arg0->u04.f04 = 0x010B0000;
        return;
    }
    if (arg0->f1f4 < 30 && arg0->f2ba > 1000) {
        arg0->u04.f04 = 0x010D0000;
        return;
    }
    if (arg0->f1f4 == 0) {
        arg0->u04.f04 = 0x010D0000;
    }
    if (dist < 1500 && !(arg0->f1ac & 1)) {
        if (other != NULL) {
            func_80032dbc(arg0, other->f28, arg0->f30, 0x30);
        }
    } else {
        func_80032dbc(arg0, arg0->f260, arg0->f262, -0x30);
    }
}
