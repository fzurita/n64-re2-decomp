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
    u8 pad01[3];
    u16 f04;
    u16 f06;
    u8 pad08[0xE];
    u16 f16;
    s16 f18;
    u8 pad1A[1];
    s8 f1B;
    u8 pad1C[0x26];
    s16 f42;
    u8 pad44[6];
    s16 f4A;
} Struct7C;

extern u32 func_80033604(void);
extern void func_8003c1d8(void);
extern Struct7C *D_800ebb94;

void func_8003af10(void) {
    if (D_800ebb94->f4A != 0) {
        if (D_800ebb94->f16 >= 16 && D_800ebb94->f04 > 0x1000) {
            func_8003c1d8();
        }
        D_800ebb94->f16++;
    }
    switch (D_800ebb94->f1B) {
    case 0:
        {
            Struct7C *p = D_800ebb94;
            p->f00 = 0;
            p->f18 = 0;
        }
        return;
    case 1:
        if (D_800ebb94->f42 != 0) {
            D_800ebb94->f42--;
            D_800ebb94->f04 = (D_800ebb94->f04 * 990) / 1000;
            D_800ebb94->f06 = (D_800ebb94->f06 * 980) / 1000;
            return;
        }
        D_800ebb94->f1B = 0;
        return;
    case 2:
        if (D_800ebb94->f42 != 0) {
            D_800ebb94->f42--;
            D_800ebb94->f04 = (D_800ebb94->f04 * 1009) / 1000;
            D_800ebb94->f06 = (D_800ebb94->f06 * 1002) / 1000;
            return;
        }
        D_800ebb94->f1B = 1;
        D_800ebb94->f42 = (u8)((u8)func_80033604() % 11U) + 90;
        return;
    case 3:
        if (D_800ebb94->f42 != 0) {
            D_800ebb94->f42--;
            return;
        }
        D_800ebb94->f1B = 2;
        D_800ebb94->f42 = (func_80033604() & 7) + 30;
        return;
    }
}
