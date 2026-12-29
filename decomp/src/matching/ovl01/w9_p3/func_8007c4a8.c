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

typedef struct S_obj {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x26];
    u16 f2E;
    u8 pad30[0x1C0];
    u16 f1F0;
    s16 f1F2;
    u8 pad1F4[0x5C];
    struct S_obj *f250;
} S_obj;

extern S_obj *func_80080c68(S_obj *);
extern S_obj *func_80080d64(S_obj *, S_obj *);
extern S_obj *D_8011b54c;
extern u16 D_8011b560;

void func_8007c4a8(S_obj *arg0, s32 arg1) {
    S_obj *target = D_8011b54c;
    u32 dist = D_8011b560;

    if ((arg1 & 0xF) == 10) {
        target = func_80080c68(arg0);
        if (target != NULL && target->f1F2 < 0) {
            target = func_80080d64(arg0, target);
        }
    }
    if (target != NULL) {
        s16 dy = target->f2E - arg0->f2E;
        if (target->f1F2 >= 0 && dist < 1500) {
            if (dy > -5000) {
                if (dy < 2000) {
                    arg0->f4 = 0x01050000;
                    arg0->f250 = target;
                    arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x4000;
                    if (dy < -2000 && dy > -5000) {
                        arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x8000;
                    }
                    if (dy > -500 && dy < 2000) {
                        arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x2000;
                    }
                }
            }
        }
    }
}
