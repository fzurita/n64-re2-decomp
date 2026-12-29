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

extern s32 func_80032e74();
extern s32 func_80033604();

void ovl14_80166c7c(void *arg0) {
    if (*(u32 *)((u8 *)arg0 + 0x28C) < 0x9C4U) {
        if (func_80032e74(*(s32 *)((u8 *)arg0 + 0x2C4), *(s32 *)((u8 *)arg0 + 0x28), *(s32 *)((u8 *)arg0 + 0x30), 0x140) == 0) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01130000;
            *(u16 *)((u8 *)arg0 + 0x2C8) |= 1;
        } else if (func_80033604() & 1) {
            *(s32 *)((u8 *)arg0 + 4) = 0x010C0000;
        } else {
            *(s32 *)((u8 *)arg0 + 4) = 0x010F0000;
        }
    } else {
        if (func_80032e74(*(s32 *)((u8 *)arg0 + 0x2C4), *(s32 *)((u8 *)arg0 + 0x28), *(s32 *)((u8 *)arg0 + 0x30), 0x1E0) == 0) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01140000;
        } else {
            *(s32 *)((u8 *)arg0 + 4) = 0x010C0000;
        }
    }
}
