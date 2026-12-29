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

typedef struct Work Work;
struct Work {
    u32 f00;
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1B4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x2E];
    s32 f224;
    s32 f228;
    u8 pad22C[0x24];
    Work *f250;
    u8 pad254[8];
    u8 f25C;
};

typedef struct {
    u8 pad00[0x18538];
    u8 f18538;
} GState;

extern void func_80032dbc(Work *, s32, s32, s32);
extern u8 func_80033144(Work *, Work *);
extern void func_80077adc(s32, s32 *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern void ovl22_80162ac8(Work *, s32, s32, s32);
extern GState D_800c76b0;

void ovl22_801656ac(Work *arg0, s32 arg1, s32 arg2) {
    Work *target = arg0->f250;
    s32 flag = func_80033144(arg0, target);

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f04.b.b2 = 1;
        arg0->f1F4 = 0;
        arg0->f1E8.w = (((arg0->f04.b.b1 & 1) + 3) << 24) + 0x300;
        arg0->f00 |= 0xA;
        func_80077adc(((flag + 1) << 16) | 0x04000001, &arg0->f28);
        arg0->f25C |= 0x12;
    case 1:
        if (flag != 0) {
            ovl22_80162ac8(arg0, target->f28, target->f30, 0x40);
        } else {
            func_80032dbc(arg0, target->f28, target->f30, 0x40);
        }
        if (arg0->f1E8.b.b1 < 6 || D_800c76b0.f18538 != 0) {
            func_80089d54(arg0, arg1, arg2, 0x400);
        }
        if (arg0->f1E8.b.b1 == 0x1A) {
            arg0->f04.b.b2++;
        }
        break;
    case 2:
        func_80077adc(((flag + 1) << 16) | 0x04000001, &arg0->f28);
        arg0->f1E8.w = 0x00100300;
        arg0->f04.b.b2++;
    case 3:
        if (flag != 0) {
            ovl22_80162ac8(arg0, target->f28, target->f30, 0x10);
        } else {
            func_80032dbc(arg0, target->f28, target->f30, 0x10);
        }
        arg0->f04.b.b2 += func_80089d54(arg0, arg0->f224, arg0->f228, 0x400);
        break;
    case 4:
        if (++arg0->f1F4 >= 0x24) {
            arg0->f04.b.b2++;
        }
        break;
    case 5:
        func_80077adc(((flag + 1) << 16) | 0x04000001, &arg0->f28);
        arg0->f1E8.w = 0x05000300;
        arg0->f04.b.b2++;
    case 6:
        arg0->f04.b.b2 += func_80089d54(arg0, arg0->f224, arg0->f228, 0x400);
        if (arg0->f1E8.b.b1 == 0xC) {
            arg0->f04.b.b2++;
        }
        break;
    }
}
