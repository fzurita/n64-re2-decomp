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

extern s32 func_80036be4();
extern s32 func_80036d14();
extern f32 func_80077d18();
extern s32 ovl14_80162ba4();
extern s32 ovl14_D_80168bf4;
void ovl14_80167ff4(void *arg0) {
    switch (*(u8 *)((s8 *)(arg0) + (6))) {
    case 0:
        func_80077d18(8, arg0);
        ovl14_80162ba4(arg0, (s32 *)((unsigned char *)&ovl14_D_80168bf4 + ((*(u8 *)((s8 *)(arg0) + (0x2CB))) * 8)), 0);
        (*(s32 *)(arg0)) |= 2;
        (*(u8 *)((s8 *)(arg0) + (6))) += 1;

    case 1:
        (*(u8 *)((s8 *)(arg0) + (6))) += func_80036d14(arg0, 0x1C, 0, 0);
        if ((*(s16 *)((s8 *)(arg0) + (0x2D6))) >= -0x3E7) {
            (*(s16 *)((s8 *)(arg0) + (0x2D6))) -= 0x32;
            return;
        }
        return;
    case 2:
        (*(u8 *)((s8 *)(arg0) + (6))) += 1;

    case 3:
        if (func_80036be4(arg0, 0xB, 0xF, 0) != 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2B7))) = 1;
            (*(u8 *)((s8 *)(arg0) + (6))) += 1;
        }
        break;
    case 4:
    case 5:
        break;
    }
}
