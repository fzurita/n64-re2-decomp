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
void ovl17_80164db8(void *arg0, s32 arg1, s32 arg2) {
    void *temp_s1;

    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
        (*(s8 *)((s8 *)(temp_s1) + (0xB))) = 0;
        (*(s8 *)((s8 *)(temp_s1) + (0xA))) = 0;
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x0C000000);
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
    }
}
