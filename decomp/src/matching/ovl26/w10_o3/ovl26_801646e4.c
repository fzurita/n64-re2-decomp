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
    u32 f0;
    s32 f4;
    u8 pad8[0x20];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x180];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x2C];
    s32 f224;
    s32 f228;
    u8 pad22C[0x24];
    Work *f250;
    u8 pad254[8];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
    u8 pad270[0x46];
    u8 f2B6;
    u8 pad2B7[1];
    u8 f2B8;
    u8 pad2B9[6];
    u8 f2BF;
    u8 f2C0;
    u8 f2C1;
    u8 pad2C2[1];
    u8 f2C3;
    u8 pad2C4[9];
    u8 f2CD;
    u8 pad2CE[0xE];
    u8 f2DC;
};

extern s16 func_80032e74(void *, s32, s32, s32);
extern void func_800331fc(void *, s32, s32, s32);
extern void func_80077d18(s32, void *);
extern s32 func_80089d54(void *, s32, s32, s32);
extern Work D_800e1130;

void ovl26_801646e4(Work *arg0, s32 arg1, s32 arg2) {
    Work *s1 = &D_800e1130;
    s16 turn;

    if (*((u8 *)arg0 + 7) == 0) {
        u8 tmp = arg0->f2B8;
        *((u8 *)arg0 + 7) = 1;
        arg0->f2B6 = 1;
        arg0->f1F4 = 30;
        arg0->f1F6 = 45;
        arg0->f2DC = 131;
        arg0->f2C1 = 5;
        arg0->f2C3 = 3;
        arg0->f2B8 = 0;
        arg0->f2BF = 90;
        arg0->f1E8 = ((arg0->f2CD * 13 + 8) << 24) + 0x3F00;
        arg0->f2C0 = tmp;
        arg0->f25C |= 2;
        s1->f250 = arg0;
        s1->f224 = arg0->f224;
        s1->f4 = 0x05000000;
        s1->f228 = arg0->f228;
        s1->f26F |= 0x80;
        s1->f0 |= 0x42;
        func_800331fc(s1, arg1, arg2, 0);
        func_80077d18(13, arg0);
    }
    turn = func_80032e74(s1, arg0->f28, arg0->f30, 0x100);
    if (turn != 0) {
        s1->f66 += turn;
    }
    if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
        *(u16 *)((u8 *)arg0 + 6) = 0x100;
        s1->f66 = arg0->f66 + ((arg0->f2CD ^ 1) << 11);
    }
}
