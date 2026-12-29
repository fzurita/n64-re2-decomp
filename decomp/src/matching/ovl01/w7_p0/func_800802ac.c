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

extern void func_80077d18(s32, void *);
extern u8 func_80089d54(void *, s32, s32, s32);
typedef struct {
    u32 f0;
    s16 f4;
    u8 f6;
    u8 pad7[0x1D9];
    s32 f1E0;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[0x70];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Obj_802ac;
void func_800802ac(Obj_802ac *arg0, s32 arg1, s32 arg2) {
    switch (arg0->f6) {
    case 0:
        arg0->f1E8 = 0x05000300;
        arg0->f6 = 1;
        arg0->f1E0 = 0;
        arg0->f1E4 = 0;
        arg0->f26F |= 0x80;
        arg0->f25C |= 0x12;
        func_80077d18(0, arg0);
        arg0->f0 &= ~4;
    case 1:
        arg0->f6 += func_80089d54(arg0, arg1, arg2, 0x400);
        break;
    case 2:
        *(s32 *)&arg0->f4 = 0x01000000;
        arg0->f26F = 0;
        arg0->f25C &= ~0x12;
        break;
    }
}
