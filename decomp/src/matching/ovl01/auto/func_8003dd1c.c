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

extern s32 func_80069f1c();
extern s32 D_800ebb94;
extern s32 D_8011270c;
void func_8003dd1c(void) {
    s32 sp10[3];
    sp10[0] = (s32) (*(s16 *)((s8 *)(D_800ebb94) + (0x34)));
    sp10[1] = (s32) (*(s16 *)((s8 *)(D_800ebb94) + (0x36)));
    sp10[2] = (s32) (*(s16 *)((s8 *)(D_800ebb94) + (0x38)));
    func_80069f1c(sp10, 2, 0x80, 1);
    if (D_8011270c != 0) {
        (*(u16 *)((s8 *)(D_800ebb94) + (0x18))) = (u16) ((*(u16 *)((s8 *)(D_800ebb94) + (0x18))) & 0xDFFF);
    }
}
