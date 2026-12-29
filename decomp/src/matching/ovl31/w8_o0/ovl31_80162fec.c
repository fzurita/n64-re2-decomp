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
    u8 pad[0x19AA8];
    s32 unk19AA8;
    s32 unk19AAC;
    s32 unk19AB0;
} S_800c76b0;

extern s32 func_80032e74();
extern S_800c76b0 D_800c76b0;
void ovl31_80162fec(void *arg0) {
    u8 pad[56];
    s16 temp_s0;
    s16 temp_v1;
    u32 temp_s2;

    temp_s2 = (*(u32 *)((s8 *)(arg0) + (0x28C)));
    func_80032e74(arg0, D_800c76b0.unk19AA8, D_800c76b0.unk19AB0, 0x5F4);
    temp_s0 = func_80032e74(arg0, D_800c76b0.unk19AA8, D_800c76b0.unk19AB0, 0x200);
    temp_v1 = func_80032e74(arg0, D_800c76b0.unk19AA8, D_800c76b0.unk19AB0, 0x400);
    if ((temp_s0 == 0) && (temp_s2 < 0xFA0U) && ((*(u8 *)((s8 *)(arg0) + (0x2BA))) == 0)) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01020000;
    }
    if ((temp_v1 == 0) && (temp_s2 < 0x7D0U)) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01080000;
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x1F2))) < 0x2BC) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) |= 0x80;
    }
}
