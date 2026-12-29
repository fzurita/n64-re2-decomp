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

extern s32 ovl27_80162754();
extern s32 ovl27_8016375c();
extern void (*ovl27_D_80163dc8[])(void *, s32, s32);
void ovl27_80162e14(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;
    void *temp_s3 = (u8 *)(*(s32 *)((u8 *)arg0 + 0x250)) + 0x2B4;
    if ((*(u8 *)((u8 *)arg0 + 6)) < 2U) {
        ovl27_D_80163dc8[(*(u8 *)((u8 *)arg0 + 6))](arg0, arg1, arg2);
    }
    if ((*(u8 *)((u8 *)arg0 + 0x2C7)) != 0) {
        temp_v1 = (*(u8 *)((u8 *)temp_s3 + 0xD));
        if (temp_v1 == 7) {
            ovl27_80162754(arg0, arg1, arg2);
            (*(s8 *)((u8 *)arg0 + 4)) = 1;
            return;
        }
        if (temp_v1 == 0x45) {
            ovl27_80162754(arg0, arg1, arg2);
            (*(s8 *)((u8 *)arg0 + 5)) = 4;
            (*(u16 *)((u8 *)arg0 + 6)) = 0;
        }
    }
    ovl27_8016375c(arg0, 0);
}
