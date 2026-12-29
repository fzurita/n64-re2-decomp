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
extern f32 func_80077adc();
extern s32 func_80089d54();

void ovl22_80165d58(void *arg0) {
    s32 r;

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        func_80077adc(0x04010001, (u8 *)arg0 + 0x28);
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x02000300;
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(s16 *)((u8 *)arg0 + 0x1E0) = -0x258;
        *(s16 *)((u8 *)arg0 + 0x1E2) = 0;
        *(s16 *)((u8 *)arg0 + 0x1E4) = 0;
        *(u8 *)((u8 *)arg0 + 0x26F) |= 0x80;
        *(u8 *)((u8 *)arg0 + 0x25C) |= 0x12;
    case 1:
        if (*(u8 *)((u8 *)arg0 + 0x1EA) == 0) {
            *(u8 *)((u8 *)arg0 + 6) = 2;
        }
        func_80032b5c(arg0, 0);
        func_80089d54(arg0, *(s32 *)((u8 *)arg0 + 0x224), *(s32 *)((u8 *)arg0 + 0x228), 0x400);
        *(s16 *)((u8 *)arg0 + 0x1E0) += 0x70;
        break;
    case 2:
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x03000300;
        *(u8 *)((u8 *)arg0 + 6) = 3;
    case 3:
        func_80032b5c(arg0, 0);
        r = func_80089d54(arg0, *(s32 *)((u8 *)arg0 + 0x224), *(s32 *)((u8 *)arg0 + 0x228), 0x400);
        r += func_80089d54(arg0, *(s32 *)((u8 *)arg0 + 0x224), *(s32 *)((u8 *)arg0 + 0x228), 0x400);
        *(u8 *)((u8 *)arg0 + 6) += r;
        *(s16 *)((u8 *)arg0 + 0x1E0) += 0xF;
        if (*(s16 *)((u8 *)arg0 + 0x1E0) > 0) {
            *(s16 *)((u8 *)arg0 + 0x1E0) = 0;
        }
        break;
    case 4:
        *(s32 *)((u8 *)arg0 + 4) = 0x01000000;
        *(u8 *)((u8 *)arg0 + 0x26F) = 0;
        *(u8 *)((u8 *)arg0 + 0x25C) &= 0xED;
        break;
    }
}
