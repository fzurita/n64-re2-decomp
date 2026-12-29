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
    s32 unk0;
    u8 pad4[4];
    s8 unk8;
    s8 unk9;
    u8 padA[2];
    s16 unkC;
    s16 unkE;
    u8 pad10[8];
    u16 unk18;
    u8 pad1A[6];
    s8 unk20;
    s8 unk21;
    u8 pad22[0x12];
    s16 unk34;
    s16 unk36;
    s16 unk38;
} S_800ebb94;

extern s32 func_80038a20();
extern f32 func_80077adc();
extern s32 D_800e9028;
extern S_800ebb94 *D_800ebb94;
void func_8003d200(void) {
    s32 sp10[3];
    sp10[0] = D_800ebb94->unk34;
    sp10[1] = D_800ebb94->unk36;
    sp10[2] = D_800ebb94->unk38;
    func_80077adc(0x03040001, sp10);
    D_800ebb94->unk21 = 0xD;
    D_800ebb94->unk20 = 2;
    func_80038a20(0x030F2800, 0, &D_800e9028, &D_800ebb94->unk34);
    D_800ebb94->unk8 = D_800ebb94->unk9 = 0;
    D_800ebb94->unkE = 0;
    D_800ebb94->unkC = 0;
    D_800ebb94->unk18 = 0xB001;
    D_800ebb94->unk0 = 0;
}
