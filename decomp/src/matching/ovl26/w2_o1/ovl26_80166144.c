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

extern s32 func_80032b5c();
extern s32 func_800334c8();
extern s32 func_80089d54();
void ovl26_80166144(void *arg0, s32 arg1, s32 arg2) {
    u16 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04001F00;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x40);
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x4A3U;
        return;
    }
    func_800334c8(arg0, arg1, arg2, 0);
    if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & ~0x42);
    }
    func_80032b5c(arg0, 0x800);
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) + (*(u16 *)((s8 *)(arg0) + (0x1E0)));
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((s16) temp_v0 >= 0x73A) {
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & ~0x42);
    }
}
