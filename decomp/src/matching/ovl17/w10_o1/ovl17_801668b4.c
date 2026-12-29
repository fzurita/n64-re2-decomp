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
    u8 pad0[0x22];
    s8 f22;
    u8 pad23[3];
    u8 f26;
    s8 f27;
    u8 pad28[4];
    s16 f2C;
} SubWork;

typedef struct {
    u8 pad0[0x2C];
    s32 f2C;
    u8 pad30[0x178];
    s16 f1A8;
    u8 pad1AA[0x38];
    s16 f1E2;
    u8 pad1E4[0x12];
    u16 f1F6;
    u8 pad1F8[0x66];
    s16 f25E;
    u8 pad260[0x54];
    SubWork sub;
} Work;

extern u8 ovl17_D_80167fec[];

void ovl17_801668b4(Work *arg0) {
    SubWork *sub = &arg0->sub;
    s16 h;

    if (sub->f26 != 0) {
        h = arg0->f1A8;
        if (h == 0) {
            sub->f22 = 1;
            sub->f27 = 0;
            arg0->f2C = arg0->f25E;
            return;
        }
        switch (sub->f26) {
        case 1:
            sub->f26 = 2;
            arg0->f1E2 = 140;
            sub->f2C = 0;
        case 2:
            sub->f2C += arg0->f1E2;
            {
                s32 y = sub->f2C + 70;
                arg0->f2C = arg0->f1A8 + y;
            }
            arg0->f1E2 -= 15;
            if (arg0->f1E2 <= 0) {
                if (arg0->f1E2 < -70) {
                    arg0->f1E2 = -70;
                }
                if (arg0->f2C <= arg0->f1A8) {
                    arg0->f2C = arg0->f1A8;
                    sub->f26 = 3;
                }
            } else {
                if (arg0->f2C >= arg0->f25E) {
                    arg0->f2C = arg0->f25E;
                    arg0->f1E2 = 0;
                }
            }
            break;
        case 3:
            {
                s32 y = ovl17_D_80167fec[(arg0->f1F6++ & 0x3F) >> 3] + 70;
                arg0->f2C = h + y;
            }
            break;
        }
    }
}
