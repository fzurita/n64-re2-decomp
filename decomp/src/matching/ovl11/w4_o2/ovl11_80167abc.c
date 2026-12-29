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

extern s32 func_80037780();
void ovl11_80167abc(void *arg0) {
    u8 pad[4];
    u8 *p;
    (void)pad;
    (*(u16 *)((s8 *)(arg0) + (0x2B6))) |= 0x1800;
    p = *(u8 **)((s8 *)(arg0) + (0x234));
    (*(s32 *)(p + 0x60)) = 0x304040;
    (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0x1D8))) = 0x304040;
    (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0x350))) = 0x405050;
    (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0x7B8))) = 0x405050;
    (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0xC20))) = 0x304040;
    (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0xD98))) = 0x506060;
    (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0x1200))) = 0x506060;
    func_80037780(0x040F1770, (*(s16 *)((s8 *)(arg0) + (0x66))), (u8 *)(*(s32 **)((s8 *)(arg0) + (0x234))) + 0x38, 0);
    p = *(u8 **)((s8 *)(arg0) + (0x234));
    if ((*(s32 *)(p + 0x11A0)) & 1) {
        func_80037780(0x040F0FA0, (*(s16 *)((s8 *)(arg0) + (0x66))), p + 0x11D8, 0);
    }
    if ((*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0x468))) & 1) {
        func_80037780(0x040F0FA0, (*(s16 *)((s8 *)(arg0) + (0x66))), (u8 *)(*(s32 **)((s8 *)(arg0) + (0x234))) + 0x4A0, 0);
    }
}
