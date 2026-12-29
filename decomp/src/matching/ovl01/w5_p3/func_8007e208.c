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

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad1[0x1E0 - 8];
    s32 f1e0;
    u8 pad2[4];
    s32 f1e8;
} S7e208;

extern u8 func_80089d54(void *, s32, s32, s32);

void func_8007e208(void *arg0, s32 arg1, s32 arg2) {
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x06000700;
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s32 *)((s8 *)arg0 + 0x1E0) = 0;
    case 1:
        *(u8 *)((s8 *)arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x200);
        break;
    case 2:
        *(u8 *)((s8 *)arg0 + 6) = 4;
        break;
    case 4:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x06000700;
        *(u8 *)((s8 *)arg0 + 6) = 5;
    case 5:
        *(u8 *)((s8 *)arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x10200);
        break;
    case 6:
        *(s32 *)((s8 *)arg0 + 4) = 0x01000000;
        break;
    }
}
