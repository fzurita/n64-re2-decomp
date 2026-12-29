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
    u8 f2;
    u8 pad3[6];
    s8 f9;
    u8 padA;
    u8 fB;
    s16 fC;
    s16 fE;
    u8 pad10[0xB];
    s8 f1B;
    u8 f1C;
    u8 f1D;
    u8 f1E;
    u8 pad1F[2];
    u8 f21;
    s16 f22;
    u8 pad24[8];
    s16 f2C[3];
    u8 pad32[8];
    u16 f3A;
    u8 pad3C[0x30];
    s32 f6C;
    u8 pad70[0xC];
} S_800ebb94;

extern u8 func_80038a20(u32, s32, s32, s16 *);
extern S_800ebb94 *D_800ebb94;
extern S_800ebb94 D_800ebda8[];

void func_8003a364(void) {
    if (D_800ebb94->fB != 0) {
        if (D_800ebb94->f1B < 10 && D_800ebb94->f21 == D_800ebb94->f2) {
            S_800ebb94 *e;
            D_800ebb94->f1B++;
            e = D_800ebb94;
            if (e->f1B >= 6) {
                u8 id = func_80038a20((e->f1C << 24) | (e->f1E << 16) | ((e->f3A * 800) / 1000), e->f22, e->f6C, e->f2C);
                if (id < 255) {
                    do {
                        u32 off = id * sizeof(S_800ebb94);
                        u8 *base = (u8 *)D_800ebda8;
                        S_800ebb94 *dst = (S_800ebb94 *)(base + off);
                        dst->f1D = D_800ebb94->f1D;
                        dst->f1B = D_800ebb94->f1B;
                    } while (0);
                }
            } else {
                u8 id = func_80038a20((e->f1C << 24) | (e->f1E << 16) | e->f3A, e->f22, e->f6C, e->f2C);
                if (id < 255) {
                    do {
                        u32 off = id * sizeof(S_800ebb94);
                        u8 *base = (u8 *)D_800ebda8;
                        S_800ebb94 *dst = (S_800ebb94 *)(base + off);
                        dst->f1D = D_800ebb94->f1D;
                        dst->f1B = D_800ebb94->f1B;
                    } while (0);
                }
            }
        }
        if (D_800ebb94->f21 >= 19) {
            D_800ebb94->f3A = (D_800ebb94->f3A * 980) / 1000;
            D_800ebb94->f9 = 0;
        }
        if (D_800ebb94->f21 >= 21) {
            D_800ebb94->fE = 0;
        }
    } else if (D_800ebb94->f21 == D_800ebb94->f2) {
        u8 id = func_80038a20((D_800ebb94->f1C << 24) | (D_800ebb94->f1E << 16) | D_800ebb94->f3A, D_800ebb94->f22, D_800ebb94->f6C, D_800ebb94->f2C);
        if (id < 255) {
            do {
                u32 off = id * sizeof(S_800ebb94);
                u8 *base = (u8 *)D_800ebda8;
                S_800ebb94 *dst = (S_800ebb94 *)(base + off);
                dst->f1D = D_800ebb94->f1D;
                dst->f1B = D_800ebb94->f1B;
            } while (0);
        }
    }
}
