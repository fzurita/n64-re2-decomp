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
    u8 f00;
    u8 f01;
    u8 pad0[0x16];
    u16 f18;
    u8 pad1[0x22 - 0x1A];
    s16 f22;
    u8 pad2[0x34 - 0x24];
    s16 f34;
    s16 f36;
    s16 f38;
    u16 f3a;
} S3dfe4Obj;

typedef struct {
    u8 pad0[2];
    s8 f02;
    u8 pad1[0x7C - 3];
} S3dfe4Item;

extern u8 func_80038a20(s32, s32, void *, void *);
extern s32 func_80074d64(s32, s32);
extern s32 D_800e9028;
extern S3dfe4Obj *D_800ebb94;
extern S3dfe4Item D_800ebda8[];

void func_8003dfe4(void) {
    s32 y = func_80074d64(D_800ebb94->f34, D_800ebb94->f38);
    s32 idx;

    if (D_800ebb94->f36 < y) {
        S3dfe4Obj *p = D_800ebb94;
        p->f01 = 0;
        p->f00 = 0;
        p->f18 = 0;
        idx = func_80038a20(((D_800ebb94->f3a * 0x8C) / 100) | 0x0F010000, D_800ebb94->f22, &D_800e9028, &D_800ebb94->f34);
        if (idx < 0xFF) {
            D_800ebda8[idx].f02 = 3;
        }
    }
}
