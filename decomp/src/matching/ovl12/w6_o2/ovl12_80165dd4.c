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
    u8 pad[0x1962];
    u8 f1962;
} S_800e76b0;

extern S_800e76b0 D_800e76b0;
extern u8 ovl12_D_80166f50[];
void ovl12_80165dd4(void *arg0) {
    u32 i;
    u8 *p;
    s32 flags;
    u16 rot;

    (*(u8 *)((s8 *)(arg0) + (0x25C))) |= 1;
    for (i = 0; i < 7U; i++) {
        p = (*(u8 **)((s8 *)(arg0) + (0x234))) + ovl12_D_80166f50[i] * 0x178;
        flags = (*(s32 *)(p));
        if (D_800e76b0.f1962 & 8) {
            flags |= 0x4A;
        }
        (*(s32 *)(p)) = flags;
        rot = (*(u16 *)((s8 *)(arg0) + (0x66)));
        (*(s16 *)(p + 0x138)) = 0;
        (*(s16 *)(p + 0x134)) = 0x320;
        (*(s16 *)(p + 0x132)) = -0x96;
        (*(s16 *)(p + 0x136)) = 0xA;
        (*(s16 *)(p + 0x13C)) = -0x64;
        (*(s32 *)(p + 0x60)) = 0x101040;
        (*(u16 *)(p + 0x130)) = rot;
    }
}
