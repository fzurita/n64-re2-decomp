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

extern s32 func_80089d54();
void ovl17_80165b6c(void *arg0, s32 arg1, s32 arg2) {
    func_80089d54(arg0, arg1, arg2, 0x400);
    if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x80000) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & 0xE3FFFFFF);
        if ((*(u8 *)((s8 *)(arg0) + (0x2D5))) == 0) {
            (*(s16 *)((s8 *)(arg0) + (0x1F2))) = 1;
            (*(s8 *)((s8 *)(arg0) + (0x2C0))) = 1;
        }
    }
}
