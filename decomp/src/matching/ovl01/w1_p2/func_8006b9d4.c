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

extern s32 D_80112a20;
extern volatile s32 D_801137d4;
void func_8006b9d4(s32 arg0) {
    D_80112a20 = arg0;
    D_801137d4 = 1;
}
