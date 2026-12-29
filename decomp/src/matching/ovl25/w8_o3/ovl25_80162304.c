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

extern void func_80032b5c();
extern s32 func_80089d54();

void ovl25_80162304(void *arg0, s32 arg1, s32 arg2) {
    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0xF00;
        func_80089d54(arg0, arg1, arg2, 0x100);
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(s16 *)((u8 *)arg0 + 0x1E0) = 0x190;
        *(s16 *)((u8 *)arg0 + 0x1E4) = 0;
        *(s16 *)((u8 *)arg0 + 0x1E2) = 0;
        *(u16 *)((u8 *)arg0 + 0x66) = *(u16 *)((u8 *)arg0 + 0x2B4);
        *(s32 *)((u8 *)arg0 + 0x28) = *(s32 *)((u8 *)arg0 + 0x2B8);
        *(s32 *)((u8 *)arg0 + 0x30) = *(s32 *)((u8 *)arg0 + 0x2BC);
        *(u8 *)((u8 *)arg0 + 0x26F) |= 0x80;
        func_80032b5c(arg0, 0x800);
    case 1:
        if (--(*(s16 *)((u8 *)arg0 + 0x1F4)) == -1) {
            *(u8 *)((u8 *)arg0 + 6) = 2;
        }
        break;
    case 2:
        break;
    case 3:
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
            *(s32 *)((u8 *)arg0 + 0x28) = *(s32 *)((u8 *)arg0 + 0x2B8);
            *(s32 *)((u8 *)arg0 + 0x30) = *(s32 *)((u8 *)arg0 + 0x2BC);
        } else if (*(u8 *)((u8 *)arg0 + 0x1E9) < 0xB) {
            *(s16 *)((u8 *)arg0 + 0x1E0) = 0x32;
            *(s16 *)((u8 *)arg0 + 0x1E4) = 0;
            *(s16 *)((u8 *)arg0 + 0x1E2) = 0;
            func_80032b5c(arg0, 0);
        }
        break;
    }
}
