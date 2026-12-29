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
    s8 unk0;
    s8 unk1;
    u8 unk2;
    u8 unk3;
    u8 pad4[0x14];
    s16 unk18;
    u8 pad1A[8];
    s16 unk22;
    u8 pad24[0x10];
    s16 unk34;
    s16 unk36;
    s16 unk38;
    u16 unk3A;
} S_800ebb94;

extern void func_80038a20(u32, s32, void *, s16 *);
extern s32 func_80074d64(s32, s32);
extern s32 D_800e9028;
extern S_800ebb94 *D_800ebb94;
void func_80040454(void) {
    s32 temp_v0;
    S_800ebb94 *p;

    temp_v0 = func_80074d64(D_800ebb94->unk34, D_800ebb94->unk38);
    if ((temp_v0 != 0) && (temp_v0 < D_800ebb94->unk36)) {
        func_80038a20(D_800ebb94->unk3A | 0x1A050000, D_800ebb94->unk22, &D_800e9028, &D_800ebb94->unk34);
    }
    p = D_800ebb94;
    p->unk1 = 0;
    p->unk0 = 0;
    p->unk18 = 0;
}
