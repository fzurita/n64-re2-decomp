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
    u8 pad8[0xC];
    s32 f14;
} S_tex;

typedef struct {
    u8 pad0[3];
    u8 f3;
    u8 pad4[4];
    u8 f8;
    u8 f9;
    u8 padA[0x18];
    u16 f22;
    S_tex *f24;
} S_item;

extern s32 func_80044548(s32, S_item *);
extern s32 D_800efd94;
extern s32 D_800efd9c;
extern s32 D_800efda0;

s32 func_80043648(s32 arg0, S_item *arg1, S_item *arg2) {
    S_item *q;
    S_item *saved;
    S_tex *tex;
    s32 key;

    D_800efd94 = -1;
    D_800efda0 = 0;
    D_800efd9c = 0;
    saved = arg1;
    for (q = arg1; arg1 != arg2; arg1++, q = arg1) {
        tex = arg1->f24;
        if (tex != NULL && arg1->f22 != 0 && arg1->f3 != 2) {
            key = tex->f14 + (arg1->f8 >> 1) + (tex->f4 >> 1) * arg1->f9;
            for (; q != arg2; q++) {
                tex = q->f24;
                if (tex != NULL && (tex->f14 + (q->f8 >> 1) + (tex->f4 >> 1) * q->f9) == key) {
                    arg0 = func_80044548(arg0, q);
                }
            }
        }
    }
    D_800efd94 = -1;
    D_800efda0 = 0;
    D_800efd9c = 0;
    arg1 = saved;
    for (q = arg1; arg1 != arg2; arg1++, q = arg1) {
        tex = arg1->f24;
        if (tex != NULL && arg1->f22 != 0) {
            key = tex->f14 + (arg1->f8 >> 1) + (tex->f4 >> 1) * arg1->f9;
            for (; q != arg2; q++) {
                tex = q->f24;
                if (tex != NULL && (tex->f14 + (q->f8 >> 1) + (tex->f4 >> 1) * q->f9) == key) {
                    arg0 = func_80044548(arg0, q);
                }
            }
        }
    }
    return arg0;
}
