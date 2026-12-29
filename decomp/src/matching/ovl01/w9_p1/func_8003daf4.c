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
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    s32 vx, vy, vz;
} VECTOR;

typedef struct {
    u8 pad0[0x21];
    u8 f21;
    s16 f22;
    u8 pad24[0x10];
    s16 f34;
    s16 f36;
    s16 f38;
} S_800ebb94;

typedef struct {
    u8 pad0[8];
    u8 f8;
} TargetObj;

extern void func_80038a20(s32, s32, void *, s16 *);
extern void func_80052bd0(s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern TargetObj *func_80060f78(VECTOR *, s32, s32);
extern void func_80077adc(s32, VECTOR *);
extern SVECTOR D_800b8740;
extern s32 D_800e9028;
extern S_800ebb94 *D_800ebb94;

void func_8003daf4(void) {
    VECTOR v;
    SVECTOR s = D_800b8740;
    TargetObj *p;

    if (D_800ebb94->f21 >= 6) {
        v.vx = D_800ebb94->f34;
        v.vy = D_800ebb94->f36;
        v.vz = D_800ebb94->f38;
        p = func_80060f78(&v, 500, 5);
        if (p != NULL) {
            func_80077adc(0x031D0001, &v);
            func_80038a20(0x030F2000, D_800ebb94->f22, &D_800e9028, &D_800ebb94->f34);
            if (p->f8 < 16) {
                func_80052bd0(8, 0);
                func_80052d10(14, 180, 60, 0);
            }
        }
    }
}
