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
    s8 f00;
    s8 f01;
    u8 pad02[4];
    s16 f06;
    u8 pad08;
    s8 f09;
    u8 pad0A[4];
    s16 f0E;
    u8 pad10[2];
    s16 f12;
    u8 pad14[4];
    u16 f18;
    u8 pad1A[7];
    s8 f21;
    s16 f22;
    u8 pad24[8];
    u8 f2C[8];
    s16 f34;
    s16 f36;
    s16 f38;
    u16 f3A;
    u8 pad3C[0x40];
} Struct7C;

extern u32 func_80038a20(u32, s32, void *, void *);
extern void func_8003954c(s32);
extern void func_80039ba8(void);
extern s32 func_80069f1c(s32 *, s32, s32, s32);
extern s32 func_80074d64(s32, s32);
extern s32 D_800e9028;
extern Struct7C *D_800ebb94;
extern Struct7C D_800ebda8[];

void func_8003e9dc(void) {
    s32 sp10[3];
    Struct7C *saved;
    s32 i;
    s32 j;
    u32 idx;
    s32 h1;
    s32 h2;

    func_80039ba8();
    saved = D_800ebb94;
    i = 1;
    do {
        i++;
        if (!(i & 3)) {
            idx = func_80038a20(saved->f3A | 0x1C020000, saved->f22, &D_800e9028, saved->f2C) & 0xFF;
            if (idx < 0xFF) {
                D_800ebb94 = &D_800ebda8[idx];
                j = i;
                do {
                    func_8003954c(1);
                    D_800ebb94->f12 = 0;
                    j--;
                } while (j != 0);
                D_800ebb94->f18 = 0xB003;
                D_800ebb94->f12 = 6;
                D_800ebb94->f00 = 0;
                D_800ebb94->f01 = 0x44;
                sp10[0] = D_800ebb94->f34;
                sp10[1] = D_800ebb94->f36;
                sp10[2] = D_800ebb94->f38;
                h1 = func_80074d64(D_800ebb94->f34, D_800ebb94->f38);
                h2 = func_80069f1c(sp10, 2, 0x2000, 1);
                if (h1 != 0) {
                    if (h1 < D_800ebb94->f36) {
                        Struct7C *p;
                        D_800ebb94->f21 = 10;
                        p = D_800ebb94;
                        p->f01 = 0;
                        p->f00 = 0;
                        p->f06 = 0x1000;
                        D_800ebb94->f0E = 0;
                        D_800ebb94->f09 = 0;
                        i = 0;
                    }
                } else {
                    if (h2 < D_800ebb94->f36) {
                        Struct7C *p;
                        D_800ebb94->f21 = 10;
                        p = D_800ebb94;
                        p->f01 = 0;
                        p->f00 = 0;
                        p->f06 = 0x1000;
                        D_800ebb94->f0E = 0;
                        D_800ebb94->f09 = 0;
                        i = 0;
                    }
                }
            } else {
                i = 0;
            }
        }
    } while (i != 0);
    D_800ebb94 = saved;
    saved->f00 = 0x55;
    saved->f18 = 0x8000;
    D_800ebb94->f01 = 0;
}
