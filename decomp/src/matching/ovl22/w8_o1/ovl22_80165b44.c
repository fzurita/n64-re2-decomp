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

extern s32 func_80035b84();
extern s32 func_80036b84();
extern s32 func_80036c68();

void ovl22_80165b44(void *arg0) {
    switch (*(u8 *)((s8 *)arg0 + 7)) {
    case 0:
        func_80035b84(arg0);
        *(s16 *)((s8 *)arg0 + 0x270) = 0;
        *(u8 *)((s8 *)arg0 + 0x26F) |= 0x80;
        *(u16 *)((s8 *)arg0 + 0x1AA) |= 0x4000;
        *(u8 *)((s8 *)arg0 + 7) += 1;
    case 1:
        *(u8 *)((s8 *)arg0 + 7) += func_80036c68(arg0, 0xA, 0xF, 0);
        break;
    case 2:
        *(s32 *)arg0 |= 2;
        if (*(s16 *)((s8 *)arg0 + 0x270) != 0) {
            *(s16 *)((s8 *)arg0 + 0x270) = 0;
            *(u8 *)((s8 *)arg0 + 7) = 3;
        }
        break;
    case 3:
        *(s8 *)((s8 *)arg0 + 0x1E9) = 0;
        func_80036b84(arg0, 0xB, 0, 0);
        if (*(s16 *)((s8 *)arg0 + 0x270) != 0) {
            *(u8 *)((s8 *)arg0 + 7) += 1;
        }
        break;
    case 4:
        *(u8 *)((s8 *)arg0 + 7) += func_80036b84(arg0, 0xB, 0, 0);
        break;
    case 5:
        break;
    }
}
