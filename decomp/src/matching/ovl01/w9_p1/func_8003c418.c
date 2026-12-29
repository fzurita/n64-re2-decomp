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
    s32 vx, vy, vz;
} VECTOR;

typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 pad3[9];
    s16 fC;
    s16 fE;
    s16 f10;
    u16 f12;
    u8 pad14[0x20];
    s16 f34;
    s16 f36;
    s16 f38;
} S_800ebb94;

extern s32 func_80033604(void);
extern void func_80077adc(s32, VECTOR *);
extern S_800ebb94 *D_800ebb94;

void func_8003c418(void) {
    VECTOR v;
    u32 id;

    D_800ebb94->f2 = 35;
    D_800ebb94->fC = (D_800ebb94->fC * 60) / 100;
    D_800ebb94->fE = -(D_800ebb94->fE * 40) / 100;
    D_800ebb94->f10 = (func_80033604() & 3) * 3;
    id = (D_800ebb94->f12 << 16) | 1;
    v.vx = D_800ebb94->f34;
    v.vy = D_800ebb94->f36;
    v.vz = D_800ebb94->f38;
    func_80077adc(id, &v);
}
