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
    u8 pad1[0x19AA8 - 0x19A7C];
    s32 unk_19AA8;
    s32 pad2;
    s32 unk_19AB0;
    u8 pad3[0x19CEF - 0x19AB4];
    u8 unk_19CEF;
} GlobalC76B0;

extern s32 func_80032e74();
extern GlobalC76B0 D_800c76b0;

void ovl29_801642f8(void *arg0) {
    s32 pad[14];
    u32 s2;
    s16 v1;

    s2 = *(u32 *)((s8 *)arg0 + 0x28C);
    func_80032e74(arg0, D_800c76b0.unk_19AA8, D_800c76b0.unk_19AB0, 0x5F4);
    func_80032e74(arg0, D_800c76b0.unk_19AA8, D_800c76b0.unk_19AB0, 0x338);
    v1 = func_80032e74(arg0, D_800c76b0.unk_19AA8, D_800c76b0.unk_19AB0, 0x400);
    if (*(u16 *)((s8 *)arg0 + 0x2C0) == 0) {
        *(s16 *)((s8 *)arg0 + 0x1AA) = 1;
        *(s32 *)((s8 *)arg0 + 4) = 0x01060000;
    } else if (*(s16 *)((s8 *)arg0 + 0x1F2) < 0x64) {
        *(s16 *)((s8 *)arg0 + 0x1AA) = 1;
        *(s32 *)((s8 *)arg0 + 4) = 0x01060000;
    } else {
        if (v1 == 0 && s2 >= 0x9C5U) {
            *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
        }
        if (D_800c76b0.unk_19CEF == 0 && *(s16 *)((s8 *)arg0 + 0x1F4) < 0xA && v1 == 0 && s2 < 0x9C4U) {
            if (D_800c76b0.unk_19A7A & 4) {
                *(s32 *)((s8 *)arg0 + 4) = 0x01040000;
            }
        }
    }
}
