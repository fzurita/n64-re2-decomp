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
    u8 pad0[0x21962];
    u8 unk21962;
} S_800c76b0;

extern S_800c76b0 D_800c76b0;
void ovl21_80163760(void *arg0, void *arg1) {
    u16 rot;

    if (D_800c76b0.unk21962 & 8) {
        (*(s32 *)(arg1)) |= 0x4A;
    } else {
        (*(s32 *)(arg1)) = 0;
    }
    rot = (*(u16 *)((s8 *)(arg0) + (0x66)));
    (*(s16 *)((s8 *)(arg1) + (0x138))) = 0;
    (*(s16 *)((s8 *)(arg1) + (0x134))) = 0;
    (*(s16 *)((s8 *)(arg1) + (0x132))) = -0xA;
    (*(s16 *)((s8 *)(arg1) + (0x136))) = 0;
    (*(s16 *)((s8 *)(arg1) + (0x13C))) = 0;
    (*(s16 *)((s8 *)(arg1) + (0x130))) = (s16) (rot + 0x800);
}
