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
    u8 pad0[0x19D34];
    s16 f19d34;
    s8 f19d36;
    u8 pad1[0x2195F - 0x19D37];
    u8 f2195f;
} S3efbcG;

typedef struct {
    u8 pad0[0x22];
    s16 f22;
    u8 pad1[0x34 - 0x24];
    s16 f34[3];
} S3efbcObj;

extern void func_80038a20(s32, s32, void *, s16 *);
extern void func_80052bd0(s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern u8 *func_80060f78(s32 *, s32, s32);
extern S3efbcG D_800c76b0;
extern s32 D_800e9028;
extern S3efbcObj *D_800ebb94;

void func_8003efbc(void) {
    s32 sp10[3];
    u8 *p;

    sp10[0] = D_800ebb94->f34[0];
    sp10[1] = D_800ebb94->f34[1];
    sp10[2] = D_800ebb94->f34[2];
    p = func_80060f78(sp10, 0x12C, 5);
    if (p != NULL) {
        if (p[8] < 0x10U) {
            D_800c76b0.f19d34 = 0x1518;
            D_800c76b0.f19d36 = 0x1E;
            func_80052bd0(8, 0);
            func_80052d10(0xE, 0xB4, 0x3C, 0);
        } else {
            D_800c76b0.f2195f |= 1;
        }
        func_80038a20(0x030F2000, D_800ebb94->f22, &D_800e9028, D_800ebb94->f34);
    }
}
