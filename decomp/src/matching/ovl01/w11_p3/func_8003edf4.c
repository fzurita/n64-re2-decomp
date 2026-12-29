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
    u8 f0;
    u8 f1;
    u8 pad2[2];
    u16 f4;
    u8 pad6[0xC];
    u16 f12;
    u16 f14;
    u8 pad16[2];
    u16 f18;
    u8 pad1A[2];
    u8 f1C;
    u8 pad1D[5];
    s16 f22;
    u8 pad24[8];
    u8 f2C[0xE];
    u16 f3A;
    u8 pad3C[0x30];
    s32 f6C;
    u8 pad70[0xC];
} S_eff;

extern u8 func_80038a20(u32, s16, s32, void *);
extern s32 func_800837ac(void *, s32);
extern s32 D_800e8ce0;
extern S_eff *D_800ebb94;
extern S_eff D_800ebda8[];

void func_8003edf4(void) {
    u32 id;
    S_eff *e;

    if (func_800837ac(&D_800e8ce0, 0x76) != 0) {
        if (++D_800ebb94->f14 >= 0x5B) {
            S_eff *p = D_800ebb94;
            p->f1 = 0;
            p->f0 = 0;
            p->f18 = 0;
        } else if ((u16)(D_800ebb94->f12 % 5) == 0) {
            D_800ebb94->f4 = (D_800ebb94->f4 * 80) / 100;
            id = func_80038a20((D_800ebb94->f1C << 24) | 0x10000 | D_800ebb94->f3A, D_800ebb94->f22, D_800ebb94->f6C, &D_800ebb94->f2C);
            if (id < 0xFF) {
                e = (S_eff *)((u32)(id * sizeof(S_eff)) + (u32)D_800ebda8);
                e->f18 = 0xB803;
                e->f4 = D_800ebb94->f4;
            }
        }
    } else {
        D_800ebb94->f18 = 0x8000;
        if ((u16)(D_800ebb94->f12 % 5) == 0) {
            u32 id2 = func_80038a20((D_800ebb94->f1C << 24) | 0x10000 | D_800ebb94->f3A, D_800ebb94->f22, D_800ebb94->f6C, &D_800ebb94->f2C);
            if (id2 < 0xFF) {
                e = (S_eff *)((u32)(id2 * sizeof(S_eff)) + (u32)D_800ebda8);
                e->f18 = 0xB803;
            }
        }
    }
    D_800ebb94->f12++;
}
