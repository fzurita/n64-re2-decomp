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

extern s32 func_80033604();
extern void func_80052c6c();
extern void func_80077d18();
extern s32 func_80089d54();

void ovl31_80165158(void *arg0, s32 arg1, s32 arg2) {
    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x0F020300;
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(u16 *)((u8 *)arg0 + 0x2B6) &= 0xFF43;
        if (*(s16 *)((u8 *)arg0 + 0x25E) == -0xE10) {
            *(u16 *)((u8 *)arg0 + 0x2B6) |= 0x20;
            *(s16 *)((u8 *)arg0 + 0x136) = 0x1F4;
            *(s16 *)((u8 *)arg0 + 0x138) = 0x1F4;
            *(s16 *)((u8 *)arg0 + 0x12C) = 0x1F4;
            *(s16 *)((u8 *)arg0 + 0x12E) = 0x1F4;
            func_80077d18(4, arg0);
        } else {
            func_80077d18(3, arg0);
        }
        func_80052c6c(8, 0x64, 0);
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            *(u8 *)((u8 *)arg0 + 6) = 2;
        }
        break;
    case 2:
        *(s32 *)((u8 *)arg0 + 4) = 0x01030000;
        *(s8 *)((u8 *)arg0 + 0x2CE) = 0x5A;
        if ((*(u16 *)((u8 *)arg0 + 0x2B6) & 2) && !(func_80033604() & 3)) {
            *(s32 *)((u8 *)arg0 + 4) = 0x010A0000;
        }
        break;
    }
}
