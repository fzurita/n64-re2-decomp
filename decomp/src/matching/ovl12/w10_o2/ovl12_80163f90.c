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

extern s32 func_80032b5c();
extern s32 func_80032dbc();
extern s32 func_80032fac();
extern s32 func_80033604(void);
extern s32 func_800653d0();
extern s32 func_80089d54();
extern s32 ovl12_801664d8();
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e1130;

void ovl12_80163f90(void *arg0, s32 arg1, s32 arg2) {
    void *s0;

    s0 = D_800c76b0.unk_19D3C;
    if (!(D_800c76b0.unk_19A5C & 0x10000000) || *(s16 *)((s8 *)s0 + 0x1F2) != 0) {
        s0 = &D_800e1130;
    }
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s16 *)((s8 *)arg0 + 0x1E0) = 0x1E;
        *(s16 *)((s8 *)arg0 + 0x1E4) = 0;
        *(s8 *)((s8 *)arg0 + 0x2B5) = 0;
        *(s8 *)((s8 *)arg0 + 0x2C9) = 0;
        *(u8 *)((s8 *)arg0 + 0x25C) &= 0xFD;
        *(s32 *)((s8 *)arg0 + 0x1E8) = ((func_80033604() & 0x3F) << 0x10) + 0x01000F00;
    case 1:
        func_800653d0(arg0, (s8 *)s0 + 0x28, 0, 0);
        func_80032dbc(arg0, *(s16 *)((s8 *)arg0 + 0x260), *(s16 *)((s8 *)arg0 + 0x262), 0x10);
        func_80032b5c(arg0, 0);
        if ((func_80032fac((s8 *)arg0 + 0x28, (s8 *)s0 + 0x28, *(s16 *)((s8 *)arg0 + 0x66), 0x100) == 0 && *(u32 *)((s8 *)arg0 + 0x28C) < 0x9C4U) || *(u8 *)((s8 *)arg0 + 0xD) != 0xFF) {
            *(u8 *)((s8 *)arg0 + 6) = 2;
            *(s32 *)((s8 *)arg0 + 0x1E8) = 0xF00;
        }
        break;
    case 2:
        break;
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
    ovl12_801664d8(arg0);
}
