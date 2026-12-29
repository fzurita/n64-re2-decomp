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
    u8 pad0[0x19A5C];
    s32 unk_19A5C;
} GlobalC76B0;

extern s32 func_80052d10();
extern GlobalC76B0 D_800c76b0;

void ovl15_80163764(void *arg0) {
    switch (*(u8 *)((s8 *)arg0 + 0x2C3)) {
    case 0:
        break;
    case 1:
        func_80052d10(0xA, 0x78, 0x32, 0);
        *(u8 *)((s8 *)arg0 + 0x206) = 2;
        *(u8 *)((s8 *)arg0 + 0x2C3) += 1;
    case 2:
        if (--(*(s8 *)((s8 *)arg0 + 0x206)) == 0) {
            *(u8 *)((s8 *)arg0 + 0x2C3) += 1;
        }
        break;
    case 3:
        *(u8 *)((s8 *)arg0 + 0x206) = 5;
        D_800c76b0.unk_19A5C |= 4;
        *(u8 *)((s8 *)arg0 + 0x2C3) += 1;
    case 4:
        if (--(*(s8 *)((s8 *)arg0 + 0x206)) == 0) {
            *(u8 *)((s8 *)arg0 + 0x206) = 0xA;
            func_80052d10(8, 0x55, 0x28, 0);
            D_800c76b0.unk_19A5C = (D_800c76b0.unk_19A5C & ~4) | 8;
            *(u8 *)((s8 *)arg0 + 0x2C3) += 1;
        }
        break;
    case 5:
        if (--(*(s8 *)((s8 *)arg0 + 0x206)) == 0) {
            D_800c76b0.unk_19A5C &= ~8;
            *(u8 *)((s8 *)arg0 + 0x2C3) = 0;
        }
        break;
    }
}
