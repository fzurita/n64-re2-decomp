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

extern s32 func_80066288();

s32 ovl28_80168b3c(void *arg0, void *arg1) {
    switch (*(u8 *)((u8 *)arg0 + 5)) {
    case 0:
        *(s16 *)((u8 *)arg0 + 0x1F4) = 0x200;
        *(u8 *)((u8 *)arg0 + 5) = 1;
    case 1:
        *(u16 *)(*(u8 **)((u8 *)arg1 + 0x120) + 0xC) -= *(u16 *)((u8 *)arg0 + 0x1F4);
        *(u16 *)(*(u8 **)((u8 *)arg1 + 0x120) + 0x10) += *(u16 *)((u8 *)arg0 + 0x1F4);
        if (*(s16 *)(*(u8 **)((u8 *)arg1 + 0x120) + 0x10) > 0x624) {
            *(s16 *)((u8 *)arg0 + 0x1F4) -= 0x40;
            if (*(s16 *)((u8 *)arg0 + 0x1F4) < 0xC0) {
                *(u8 *)((u8 *)arg0 + 5) = 2;
                *(s16 *)((u8 *)arg0 + 0x1F4) = 0xC0;
            }
        } else {
            *(s16 *)((u8 *)arg0 + 0x1F4) += 0x40;
            if (*(s16 *)((u8 *)arg0 + 0x1F4) > 0x180) {
                *(s16 *)((u8 *)arg0 + 0x1F4) = 0x180;
            }
        }
        break;
    case 2:
        *(u16 *)(*(u8 **)((u8 *)arg1 + 0x120) + 0xC) += *(u16 *)((u8 *)arg0 + 0x1F4);
        *(u16 *)(*(u8 **)((u8 *)arg1 + 0x120) + 0x10) -= *(u16 *)((u8 *)arg0 + 0x1F4);
        if (*(s16 *)(*(u8 **)((u8 *)arg1 + 0x120) + 0x10) < 0x200) {
            *(s16 *)((u8 *)arg0 + 0x1F4) -= 0x30;
            if (*(s16 *)((u8 *)arg0 + 0x1F4) < 0x90) {
                *(u8 *)((u8 *)arg0 + 5) = 1;
                *(s16 *)((u8 *)arg0 + 0x1F4) = 0x100;
            }
        } else {
            *(s16 *)((u8 *)arg0 + 0x1F4) += 0x30;
            if (*(s16 *)((u8 *)arg0 + 0x1F4) > 0x100) {
                *(s16 *)((u8 *)arg0 + 0x1F4) = 0x100;
            }
        }
        break;
    }
    return func_80066288(arg0, arg1);
}
