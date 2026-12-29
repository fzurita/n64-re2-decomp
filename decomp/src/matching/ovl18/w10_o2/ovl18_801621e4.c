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
    u8 pad1[0x19D3C - 0x19A60];
    void *unk_19D3C;
} GlobalC76B0;

extern s32 func_80033604(void);
extern s32 ovl18_80162c90();
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e1130;

void ovl18_801621e4(void *arg0) {
    switch (*(u8 *)((s8 *)arg0 + 7)) {
    case 0:
        *(u8 *)((s8 *)arg0 + 7) = 1;
        *(u16 *)((s8 *)arg0 + 0x1F4) = ((func_80033604() & 0xFF) + 0x1E) & (*(u8 *)((s8 *)arg0 + 0x2BD) * 0x1E + 0x3F);
        *(u8 *)((s8 *)arg0 + 0x2BD) = 0;
        *(s8 *)((s8 *)arg0 + 0x2BF) = ((0x1111 >> (func_80033604() & 0xF)) & 1) ? -0x40 : 0x40;
        if (D_800c76b0.unk_19A5C & 0x10000000) {
            if (*(u32 *)((s8 *)arg0 + 0x28C) < (*(u32 *)((s8 *)arg0 + 0x290) & 0x3FFFFFFF)) {
                *(void **)((s8 *)arg0 + 0x2B4) = &D_800e1130;
            } else {
                *(void **)((s8 *)arg0 + 0x2B4) = D_800c76b0.unk_19D3C;
            }
        }
    case 1:
        if (--(*(s16 *)((s8 *)arg0 + 0x1F4)) == -1) {
            *(s16 *)((s8 *)arg0 + 6) = 0x100;
        }
        break;
    }
    if (ovl18_80162c90(arg0) == 0) {
        *(s8 *)((s8 *)arg0 + 5) = 2;
        *(s16 *)((s8 *)arg0 + 6) = 0;
    }
}
