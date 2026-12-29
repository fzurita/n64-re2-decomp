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
    u8 pad0[0x24];
    s32 unk24;
} S_Sub;

typedef struct {
    u8 pad0[0x1827C];
    S_Sub *unk1827C;
    u8 pad1[0x19A41 - 0x18280];
    u8 unk19A41;
    s16 unk19A42;
    u8 pad2[0x215FC - 0x19A44];
    s16 unk215FC;
} S_800c76b0;

typedef struct {
    s32 unk0;
    s32 unk4[3];
    s32 unk10[4];
} S_Sp50;

extern void func_8004a23c(s32, S_Sp50 *, u32, s32);
extern void func_80082d4c(s32 *, s32 *);
extern S_800c76b0 D_800c76b0;
void func_8004a554(void) {
    u8 pad[64];
    S_Sp50 sp50;

    func_8004a23c(D_800c76b0.unk1827C->unk24 + (D_800c76b0.unk215FC << 5), &sp50, D_800c76b0.unk19A41, D_800c76b0.unk19A42);
    func_80082d4c(sp50.unk4, sp50.unk10);
}
