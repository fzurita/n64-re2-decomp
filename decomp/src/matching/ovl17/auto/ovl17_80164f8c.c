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
extern s32 ovl17_80164c34();
void ovl17_80164f8c(void *arg0, s32 arg1, s32 arg2) {
    ovl17_80164c34();
    func_80089d54(arg0, arg1, arg2, 0x400);
    (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x1E0;
    (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
    if ((*(u8 *)((s8 *)(arg0) + (0x2CC))) & 1) {
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1F6))) = (s16) (((*(u8 *)((s8 *)(arg0) + (0x2CC))) << 0xA) - (*(u16 *)((s8 *)(arg0) + (0x66))));
    } else {
        (*(s16 *)((s8 *)(arg0) + (0x1F6))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) -(s16) (*(u16 *)((s8 *)(arg0) + (0x64)));
    }
    (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & 0xE3FFFFFF);
}
