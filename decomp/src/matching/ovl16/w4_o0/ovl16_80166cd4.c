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
extern f32 func_80077d18();
extern s32 ovl16_801667a8();
void ovl16_80166cd4(void *arg0) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        ovl16_801667a8(arg0);
        break;
    case 1:
        func_80077d18(8, arg0);
        (*(u8 *)((s8 *)(arg0) + (6))) += 1;
        break;
    case 2:
        if (func_80036be4(arg0, 0xB, 0xF, 0) != 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2B7))) = 1;
            (*(u8 *)((s8 *)(arg0) + (6))) += 1;
        }
        break;
    }
}
