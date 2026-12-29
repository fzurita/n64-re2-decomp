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

extern s32 func_80036a30();
extern s32 func_80036b2c();
extern void func_800371a4();
void ovl14_80162000(void *arg0) {
    s32 sp10[3];

    sp10[0] = (s32) (*(s16 *)((s8 *)(arg0) + (0x2D0)));
    sp10[2] = (s32) (*(s16 *)((s8 *)(arg0) + (0x2D4)));
    if (!((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0x10) && (func_80036a30((unsigned char *)(arg0) + 0x28, sp10, 0x30) != 0)) {
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) |= 0x10;
    }
    if (!((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0x20) && (func_80036b2c((unsigned char *)(arg0) + 0x2C, (*(s16 *)((s8 *)(arg0) + (0x2D2))), 0x30) != 0)) {
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) |= 0x10;
    }
    func_800371a4(arg0, (*(u8 *)((s8 *)(arg0) + (0x2B4))) << 0xA, 0x20);
}
