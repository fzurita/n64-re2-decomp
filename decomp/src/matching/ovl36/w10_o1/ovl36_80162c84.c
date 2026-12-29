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
    u8 pad0[0x19A60];
    s32 f19A60;
    u8 pad19A64[0x14];
    u16 f19A78;
} S_800c76b0;

typedef struct {
    u8 pad0[0x124];
    s16 f124;
    s16 f126;
    s16 f128;
    u8 pad12A[0x4E];
} Part;

typedef struct {
    u8 pad0[4];
    s16 f4;
    s16 f6;
    u8 pad8[6];
    s8 fE;
} Sub208;

typedef struct {
    u8 pad0[5];
    u8 f5;
    u8 f6;
    u8 pad7[0x1ED];
    s16 f1F4;
    u8 pad1F6[0x12];
    Sub208 *f208;
    u8 pad20C[0x28];
    u8 *f234;
    u8 pad238[0x80];
    u8 f2B8;
} Work;

extern void func_8003247c(void *);
extern S_800c76b0 D_800c76b0;
extern u8 ovl36_D_8016309c[];

void ovl36_80162c84(Work *arg0) {
    Sub208 *p208 = arg0->f208;
    u32 i;

    switch (arg0->f6) {
    case 0:
        arg0->f6 = 1;
        arg0->f1F4 = ovl36_D_8016309c[arg0->f5 - 1];
    case 1:
        if (D_800c76b0.f19A60 >= 0) {
            if (--arg0->f1F4 == 0) {
                arg0->f6 = 2;
                arg0->f1F4 = 0x1000;
            }
        }
        break;
    case 2:
        if (D_800c76b0.f19A60 >= 0) {
            for (i = 0; i < 3; i++) {
                Part *p = (Part *)(arg0->f234 + i * 0x178);
                s16 v = arg0->f1F4;
                p->f128 = v;
                p->f124 = v;
            }
            arg0->f1F4 -= 0x80;
            if (arg0->f1F4 < 0) {
                arg0->f1F4 = 0;
            }
            if (p208->f6 != 0) {
                p208->f6 -= 4;
                if (p208->f6 <= 0) {
                    p208->f6 = 0;
                }
            }
            if (p208->f4 != 0) {
                p208->f4 -= 12;
                if (p208->f4 <= 0) {
                    if (arg0->f2B8 != 0) {
                        D_800c76b0.f19A78 &= 0xFFEF;
                    }
                    p208->fE = 0;
                    func_8003247c(arg0);
                }
            }
        }
        break;
    }
}
