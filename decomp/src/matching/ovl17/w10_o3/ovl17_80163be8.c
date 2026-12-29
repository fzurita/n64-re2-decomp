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
    u8 pad0[5];
    u8 f5;
    u8 f6;
    u8 f7;
    u8 pad8[0x1E0];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207[0xBB];
    u16 f2C2;
    u8 pad2C4[8];
    u8 f2CC;
} Work;

extern u32 func_80033604(void);
extern void func_80089d54(void *, s32, s32, s32);
extern void ovl17_80166c70(void *, s32);
extern s32 ovl17_80166f84(void *, s32);
extern void ovl17_80167938(void *);

void ovl17_80163be8(Work *arg0, s32 arg1, s32 arg2) {
    switch (arg0->f6) {
    case 0:
        arg0->f6 = 1;
        arg0->f1F6 = ovl17_80166f84(arg0, 0x20);
        if (arg0->f1F6 == 0) {
            arg0->f5 = 7;
            *(u16 *)&arg0->f6 = 0;
            break;
        }
        arg0->f1F4 = (arg0->f1F6 > 0) ? 0x400 : -0x400;
        if (arg0->f2CC == 0) {
            arg0->f1F4 = -arg0->f1F4;
        }
    case 1:
        arg0->f6 = 2;
        arg0->f206 = (func_80033604() & 0xF) + 0xF;
        arg0->f1E8 = 0x02000300;
    case 2:
        ovl17_80166c70(arg0, arg0->f1F6);
        if ((arg0->f2C2 & 0xFFF) == (arg0->f1F4 & 0xFFF)) {
            arg0->f5 = 6;
            *(u16 *)&arg0->f6 = 0;
        } else if (--arg0->f206 == 0) {
            arg0->f6 = 3;
            arg0->f206 = (func_80033604() & 0xF) + 1;
            arg0->f1E8 = 0x300;
        }
        break;
    case 3:
        if (--arg0->f206 == 0) {
            arg0->f6 = 1;
        }
        break;
    }
    func_80089d54(arg0, arg1, arg2, 0x400);
    ovl17_80167938(arg0);
}
