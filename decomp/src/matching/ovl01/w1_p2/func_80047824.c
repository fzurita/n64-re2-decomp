typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif

void func_80047824(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, u16 arg4) {
    s32 t1 = arg1 + arg3;
    s32 t2 = arg2 + arg4;
    arg0[0x10] = arg1;
    arg0[0x08] = arg1;
    arg0[0x20] = t1;
    arg0[0x18] = t1;
    arg0[0x19] = arg2;
    arg0[0x09] = arg2;
    arg0[0x21] = t2;
    arg0[0x11] = t2;
}
