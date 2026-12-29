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

extern void func_80006d30(void *, void *, s32);
extern volatile s32 D_801344c0;
extern volatile s32 D_801344c4;
extern volatile s32 D_801344c8;
extern s32 D_801344dc;
extern volatile s32 D_801344f4;
extern volatile s32 D_801344f8;
extern s32 D_80134500;
void func_8009f5b0(void) {
    func_80006d30(&D_801344dc, &D_80134500, 1);
    D_801344c4 = D_801344c8 = 0;
    D_801344f4 = 0;
    D_801344f8 = 0;
    D_801344c0 = 3;
}
