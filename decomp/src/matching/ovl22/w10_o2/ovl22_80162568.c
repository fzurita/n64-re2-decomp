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
    u8 pad0[6];
    u16 unk_6;
    s32 unk_8;
} Entry12;

extern s32 func_80033144();
extern s32 func_80033604(void);
extern s32 func_80037780();
extern s32 D_800e1130;
extern Entry12 ovl22_D_80166220[];

void ovl22_80162568(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 pad[2];
    u8 *s5;
    s32 s2;
    u32 s1;
    Entry12 *a3;

    s2 = 0;
    s5 = *(u8 **)((s8 *)arg0 + 0x234);
    s1 = 0x24;
    if (arg5 & 2) {
        if (func_80033144(arg0, &D_800e1130) & 0xFF) {
            s2 = 0x12;
        }
        s1 = 0x12;
    }
    if (arg5 & 1) {
        s1 = 6;
        s2 += ((*(u8 *)((s8 *)arg0 + 0x26E) % 3) & 0xFF) * 6;
    }
    while (arg1-- != 0) {
        a3 = &ovl22_D_80166220[s2 + ((u32)(func_80033604() & 0xFF) % s1)];
        func_80037780(
            (arg2 << 0x18) | (arg3 << 0x10) | arg4,
            (s16)(*(u16 *)((s8 *)arg0 + 0x66) + a3->unk_6),
            s5 + a3->unk_8 * 0x178 + 0x38,
            a3);
    }
}
