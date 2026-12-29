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
    u8 pad1[0x17];
    s16 unk18;
    u8 pad1A[0x1A];
    s16 unk34;
    s16 unk36;
    s16 unk38;
} S_800ebb94;

extern s32 func_80074d64(s32, s32);
extern S_800ebb94 *D_800ebb94;
void func_8003b5e4(void) {
    s32 temp_v0;
    S_800ebb94 *p;

    temp_v0 = func_80074d64(D_800ebb94->unk34, D_800ebb94->unk38);
    if (temp_v0 != 0) {
        p = D_800ebb94;
        if (temp_v0 < p->unk36) {
            p->unk0 = 0;
            p->unk18 = 0;
        }
    }
}
