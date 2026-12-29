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

extern s32 func_80033604(void);
extern void func_80077d18();
void ovl25_80162bd8(void *arg0) {
    s32 pad[14];

    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050000;
    (*(u8 *)((s8 *)(arg0) + (0x26F))) |= 0x80;
    if (func_80033604() & 1) {
        func_80077d18(2, arg0);
    } else {
        func_80077d18(3, arg0);
    }
}
