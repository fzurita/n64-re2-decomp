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
    u8 pad[0x19A78];
    u16 unk19A78;
} S_800c76b0;

extern s32 func_800334c8();
extern s32 func_80089d54();
extern S_800c76b0 D_800c76b0;
void ovl26_801632e8(s32 arg0, s32 arg1, s32 arg2) {
    (*(s8 *)((s8 *)(arg0) + (6))) = 1;
    (*(s8 *)((s8 *)(arg0) + (0x2B9))) = 0xF;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((((*(u8 *)((s8 *)(arg0) + (0x2CD))) * 0xD) + 2) << 0x18) + 0x3F00);
    (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
    func_800334c8(arg0, arg1, arg2, 0);
    func_80089d54(arg0, arg1, arg2, 0x40);
    (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
    D_800c76b0.unk19A78 |= 0x40;
    (*(s8 *)((s8 *)(arg0) + (0x206))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x2BF))) = 0x5A;
    (*(s8 *)((s8 *)(arg0) + (0x2B6))) = 0;
}
