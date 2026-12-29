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
    u8 pad0[0xC];
    s16 fC;
    u8 padE[0xA];
    s16 f18;
} Sub120;

typedef struct {
    u8 pad0[0x120];
    Sub120 *f120;
} Work2;

typedef struct {
    u8 pad0[1];
    u8 f1;
    u8 pad2[1];
    s8 f3;
    s16 f4;
    s16 f6;
    s8 f8;
} Sub2B4;

typedef struct {
    u8 pad0[0x2B4];
    Sub2B4 f2B4;
} Work;

extern u32 func_80033604(void);
extern s16 ovl32_D_80167418[];

void ovl32_80165edc(Work *arg0, Work2 *arg1) {
    switch (arg0->f2B4.f1) {
    case 0:
        arg0->f2B4.f1 = 1;
        arg0->f2B4.f4 = (func_80033604() & 0x1F) + 0x1E;
        arg0->f2B4.f6 = 6;
        arg0->f2B4.f3 = 0;
    case 1:
        if (arg1->f120->f18 != 0) {
            arg1->f120->f18 >>= 1;
        }
        arg1->f120->fC += arg0->f2B4.f6;
        if (arg0->f2B4.f6 < 0xA2 && arg0->f2B4.f3 == 0) {
            arg0->f2B4.f6 += 6;
            if (arg0->f2B4.f6 >= 0xA2) {
                arg0->f2B4.f3 = 1;
                arg0->f2B4.f6 = 0xA2;
            }
        }
        if (arg1->f120->fC >= 0x2135) {
            arg0->f2B4.f6 -= 6;
            if (arg0->f2B4.f6 < 0) {
                arg0->f2B4.f1 = 2;
                arg0->f2B4.f6 = 8;
                arg0->f2B4.f3 = 0;
            }
        }
        break;
    case 2:
        arg1->f120->fC -= arg0->f2B4.f6;
        if (arg0->f2B4.f6 < 0xC0 && arg0->f2B4.f3 == 0) {
            arg0->f2B4.f6 += 8;
            if (arg0->f2B4.f6 >= 0xC0) {
                arg0->f2B4.f3 = 1;
                arg0->f2B4.f6 = 0xC0;
            }
        }
        if (arg1->f120->fC < -0x418) {
            arg0->f2B4.f6 -= 8;
            if (arg0->f2B4.f6 < 0) {
                arg0->f2B4.f1 = 1;
                arg0->f2B4.f6 = 6;
                arg0->f2B4.f3 = 0;
            }
        }
        if ((u16)(arg1->f120->fC - 1) < 0x7FFU) {
            arg0->f2B4.f1 = 6;
        }
        if (arg0->f2B4.f4 != 0) {
            arg0->f2B4.f4--;
        }
        break;
    case 3:
        arg0->f2B4.f3 = (func_80033604() & 3) + 7;
        arg0->f2B4.f1 = 4;
        arg0->f2B4.f6 = 0;
    case 4:
        arg1->f120->fC -= 0x858;
        if (--arg0->f2B4.f6 == -1) {
            arg0->f2B4.f6 = 2;
            arg0->f2B4.f1 = 5;
        }
        break;
    case 5:
        {
            Sub2B4 *p = &arg0->f2B4;
            arg1->f120->fC += 0x2C8;
            if ((p->f6 = arg0->f2B4.f6 - 1) == -1) {
                arg0->f2B4.f1 = 4;
                arg0->f2B4.f6 = 0;
                if ((p->f3 = arg0->f2B4.f3 - 1) == -1) {
                    arg0->f2B4.f1 = 0;
                }
            }
        }
        break;
    case 6:
        arg0->f2B4.f8 = 0;
        arg0->f2B4.f1 = 7;
    case 7:
        arg1->f120->fC = 0x1F40 - ovl32_D_80167418[arg0->f2B4.f8] * 0x18;
        if (++arg0->f2B4.f8 == 0x6E) {
            arg0->f2B4.f1 = 6;
        }
        break;
    }
}
