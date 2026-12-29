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
    u8 pad4[0x10];
    s32 unk14;
    s16 unk18;
    u8 pad1A[2];
    u8 unk1C;
    u8 pad1D[0x17];
    s16 unk34;
    s16 unk36;
    s16 unk38;
    u16 unk3A;
} S_800ebb94;

extern void func_80038a20(u32, s32, void *, s16 *);
extern s32 func_80069f1c(s32 *, s32, s32, s32);
extern s32 func_80074d64(s32, s32);
extern s32 D_800e9028;
extern void (*D_800eb9b0[])(s32);
extern S_800ebb94 *D_800ebb94;
extern s32 D_8011270c;
void func_80039da4(void) {
    s32 sp10[3];
    s32 temp_v0;
    s32 res;
    S_800ebb94 *p;

    temp_v0 = func_80074d64(D_800ebb94->unk34, D_800ebb94->unk38);
    if ((temp_v0 != 0) && (temp_v0 < D_800ebb94->unk36)) {
        func_80038a20(D_800ebb94->unk3A | 0x1A010000, 0, &D_800e9028, &D_800ebb94->unk34);
        p = D_800ebb94;
        p->unk1 = 0;
        p->unk0 = 0;
        p->unk18 = 0;
        if (D_800ebb94->unk1C == 0x1D) {
            D_800eb9b0[D_800ebb94->unk2]((s32)D_800ebb94);
        }
    } else {
        sp10[0] = D_800ebb94->unk34;
        sp10[1] = D_800ebb94->unk36;
        sp10[2] = D_800ebb94->unk38;
        res = func_80069f1c(sp10, 2, 0x2000, 0);
        if (res < sp10[1]) {
            D_800eb9b0[D_800ebb94->unk2](res);
            return;
        }
        if (D_8011270c != 0) {
            if (res != D_800ebb94->unk14) {
                D_800eb9b0[D_800ebb94->unk2](res);
            } else {
                D_800eb9b0[D_800ebb94->unk3](res);
            }
            return;
        }
        D_800ebb94->unk14 = res;
    }
}
