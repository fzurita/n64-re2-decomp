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

extern void func_8000efa0(void *, s32);
extern void func_8006c044(void *, s32);
extern s32 D_80134318[];
extern s32 D_80134420;
extern s32 D_80134468;
extern volatile s32 D_801344f4;
void func_8009eee0(s32 arg0, s32 arg1) {
    D_80134318[0] = (arg0 + D_80134420) & 0x0FFFFFFF;
    D_80134318[1] = (arg1 + D_80134420) & 0x0FFFFFFF;
    func_8000efa0(D_80134318, 0x80);
    D_801344f4 = 4;
    func_8006c044(&D_80134468, 0);
}
