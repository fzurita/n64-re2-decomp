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
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[0x16];
    u16 f18;
    u8 pad1A[8];
    s16 f22;
    u8 pad24[8];
    s16 f2C;
    s16 f2E;
    s16 f30;
    u8 pad32[0x1A];
    s32 f4C;
} S_ebb94;

typedef struct {
    u8 pad0[0x46];
    s16 f46;
    s16 f48;
    u8 pad4A[0x32];
} S_ebda8;

extern u8 func_80033604(void);
extern u8 func_80038a20(s32, s32, void *, SVECTOR *);
extern S_ebb94 *D_800ebb94;
extern S_ebda8 D_800ebda8[];
extern u8 D_80131781[1];

void func_8003dbe0(void) {
    SVECTOR pos;
    s32 pad[4];
    s32 i;
    S_ebda8 *p;
    u32 idx;

    D_80131781[0] = 1;
    pos.vx = D_800ebb94->f2C;
    pos.vy = D_800ebb94->f2E;
    pos.vz = D_800ebb94->f30;
    i = 19;
    do {
        i--;
        idx = func_80038a20(0x06042000, D_800ebb94->f22, &D_800ebb94->f4C, &pos);
        if (idx < 0xFFU) {
            p = &D_800ebda8[idx];
            p->f46 = (u8)(func_80033604() % 50U) * 40 - 1000;
            p->f48 = (func_80033604() & 2) ? 0x400 : 0xC00;
        } else {
            i = 0;
        }
        pos.vy += 432;
    } while (i != 0);
    D_800ebb94->f18 = D_800ebb94->f0 = D_800ebb94->f1 = 0;
}
