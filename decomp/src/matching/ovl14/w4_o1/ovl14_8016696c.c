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

extern s32 func_80036b2c();
extern s32 func_80036be4();
extern s32 func_80036d14();

void ovl14_8016696c(void *arg0) {
    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        *(s32 *)arg0 |= 8;
        func_80036be4(arg0, 0xE, 0, 0);
        *(s8 *)((u8 *)arg0 + 0x1E8) = 0;
        *(u8 *)((u8 *)arg0 + 0x1E9) = 0;
        if (*(s16 *)((u8 *)arg0 + 0x270) != 0) {
            *(u8 *)((u8 *)arg0 + 6) += 1;
        }
        break;
    case 1:
        if (*(u8 *)((u8 *)arg0 + 0x1E9) >= 5) {
            func_80036b2c((u8 *)arg0 + 0x2C, 0, 0x64);
        }
        if (func_80036d14(arg0, 0xE, 0, 0) != 0) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01050000;
            *(s32 *)arg0 &= ~8;
            *(u16 *)((u8 *)arg0 + 0x1AA) &= 0xFFF;
        }
        break;
    case 2:
        break;
    }
}
