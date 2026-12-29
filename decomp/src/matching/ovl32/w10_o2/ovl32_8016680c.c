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

extern s32 func_80052c6c();
extern s32 func_80052d10();
extern GlobalC76B0 D_800c76b0;

void ovl32_8016680c(void *arg0) {
    *(u8 *)((s8 *)arg0 + 0x2BF) &= 0xFE;
    *(u8 *)((s8 *)arg0 + 0x2C0) &= 0xFE;
    if (*(u8 *)((s8 *)arg0 + 0x2C1) != 0) {
        *(u8 *)((s8 *)arg0 + 0x2C1) -= 1;
        *(u8 *)((s8 *)arg0 + 0x2BF) |= 1;
        func_80052c6c(3, 0x64, 0);
        func_80052d10(0x14, 0x64, 0, 3);
    }
    if (*(s16 *)((s8 *)arg0 + 0x1E0) >= 0x79) {
        *(u8 *)((s8 *)arg0 + 0x2C0) |= 1;
        func_80052c6c(3, 0x96, 0);
        func_80052d10(0x1E, 0x96, 0, 3);
    }
    if (*(s16 *)((s8 *)arg0 + 0x1E0) >= 0x15) {
        *(u8 *)((s8 *)arg0 + 0x2BF) |= 1;
        func_80052c6c(3, 0x64, 0);
        func_80052d10(0x14, 0x64, 0, 3);
    }
    if (*(u8 *)((s8 *)arg0 + 0x2BF) == 0) {
        D_800c76b0.unk_19A5C &= ~8;
    } else {
        D_800c76b0.unk_19A5C |= 8;
    }
    if (*(u8 *)((s8 *)arg0 + 0x2C0) == 0) {
        D_800c76b0.unk_19A5C &= ~4;
    } else {
        D_800c76b0.unk_19A5C |= 4;
    }
}
