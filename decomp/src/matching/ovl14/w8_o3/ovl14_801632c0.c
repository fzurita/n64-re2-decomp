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

extern void func_80032c6c();
extern void func_80032dbc();
extern void func_800334c8();
extern s32 func_8008a994();

void ovl14_801632c0(void *arg0, s32 arg1, s32 arg2) {
    u8 *p;

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x02000F00;
        *(s8 *)((u8 *)arg0 + 0x2CE) = 3;
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(u16 *)((u8 *)arg0 + 0x2C8) &= ~2;
    case 1:
        p = *(u8 **)((u8 *)arg0 + 0x2C4);
        func_80032dbc(arg0, *(s32 *)(p + 0x28), *(s32 *)(p + 0x30), 0x60);
        func_800334c8(arg0, arg1, arg2, 0);
        *(s16 *)((u8 *)arg0 + 0x1E0) /= 4;
        *(s16 *)((u8 *)arg0 + 0x1E4) /= 4;
        *(u8 *)((u8 *)arg0 + 6) += func_8008a994(arg0, arg1, arg2, 0x100);
        func_80032c6c(arg0, 0, 0);
        break;
    case 2:
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x04000F00;
        *(s16 *)((u8 *)arg0 + 6) = 0x300;
    case 3:
        *(u8 *)((u8 *)arg0 + 7) += 1;
        func_8008a994(arg0, arg1, arg2, 0x100);
        if (*(u8 *)((u8 *)arg0 + 7) >= 5) {
            *(s32 *)((u8 *)arg0 + 4) = 0x010F0000;
        }
        break;
    }
}
