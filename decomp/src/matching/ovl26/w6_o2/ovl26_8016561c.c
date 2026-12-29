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

typedef struct {
    u8 pad[0x19A78];
    u16 f19A78;
} S_800c76b0;

extern S_800c76b0 D_800c76b0;
extern u8 D_800e1130[];
void ovl26_8016561c(void *arg0) {
    u8 *pl;

    pl = D_800e1130;
    if ((*(u8 *)((s8 *)(arg0) + (0x2DC))) != 0) {
        pl[5] = 2;
        pl[6] = 0;
        pl[7] = 0;
        (*(u8 *)((s8 *)(arg0) + (0x2DC))) = 0U;
    }
    if ((*(u8 *)((s8 *)(arg0) + (0x2D9))) != 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
        return;
    }
    (*(s8 *)((s8 *)(arg0) + (6))) = 1;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((((*(u8 *)((s8 *)(arg0) + (0x2CD))) * 0xD) + 0xC) << 0x18) + 0x3F00);
    D_800c76b0.f19A78 &= 0xFFBF;
    (*(u8 *)((s8 *)(arg0) + (0x25C))) |= 2;
    (*(s32 *)(arg0)) |= 4;
}
