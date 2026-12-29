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
    u8 pad0[0x19A7A];
    u16 unk_19A7A;
} GlobalC76B0;

extern s32 func_80033604(void);
extern void ovl17_8016224c();
extern s16 ovl17_80166b04();
extern GlobalC76B0 D_800c76b0;

void ovl17_80162f74(void *arg0) {
    s16 s2;
    u16 s1;

    ovl17_8016224c(arg0);
    if (*(u8 *)((s8 *)arg0 + 0x2D3) != 0) {
        s1 = *(u16 *)((s8 *)arg0 + 0x292);
    } else {
        s1 = *(u16 *)((s8 *)arg0 + 0x28E);
    }
    s2 = ovl17_80166b04(arg0, 0x80);
    ovl17_80166b04(arg0, 0x100);
    ovl17_80166b04(arg0, 0x400);
    if (D_800c76b0.unk_19A7A & 1) {
        *(s32 *)((s8 *)arg0 + 4) = 0x01090000;
        if (func_80033604() & 1) {
            *(s32 *)((s8 *)arg0 + 4) = 0x01050000;
        }
    }
    if (*(s16 *)((s8 *)arg0 + 0x2B4) == 0) {
        if (s1 > 0xBB8U && s1 < 0x1D4CU) {
            if (s2 != 0) {
                *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
            } else if ((0x340 >> (func_80033604() & 0xF)) & 1) {
                *(s32 *)((s8 *)arg0 + 4) = 0x01070000;
            } else {
                *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
            }
        }
        if (s1 < 0xBB8U && s2 == 0) {
            if ((0x340 >> (func_80033604() & 0xF)) & 1) {
                *(s32 *)((s8 *)arg0 + 4) = 0x01080000;
            } else {
                *(s32 *)((s8 *)arg0 + 4) = 0x01070000;
            }
        }
    }
}
