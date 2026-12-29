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
void ovl33_8016256c(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x3F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) &= 0xFD;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) ((func_80033604() & 0x3F) + 0x3C);
        *(*(s32 **)((s8 *)(arg0) + (0x234))) &= ~1;
    }
}
