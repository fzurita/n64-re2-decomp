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
    u8 pad0[3];
    u8 unk3;
    u8 pad4[0x12];
    u16 unk16;
    u8 pad18[3];
    s8 unk1B;
    u8 pad1C[2];
    u8 unk1E;
    u8 pad1F[0x15];
    s16 unk34;
    s16 unk36;
    s16 unk38;
} S_800ebb94;

extern void func_80039ba8(void);
extern void func_80077adc(u32, s32 *);
extern S_800ebb94 *D_800ebb94;
extern u8 D_80131781;
void func_80039f34(void) {
    s32 sp10[3];
    u32 id;
    S_800ebb94 *p;

    D_800ebb94->unk1E += D_800ebb94->unk3;
    p = D_800ebb94;
    id = p->unk16;
    sp10[0] = p->unk34;
    sp10[1] = p->unk36;
    sp10[2] = p->unk38;
    id = (id << 16) + 1;
    if (p->unk1B != 0) {
        func_80077adc(0x031F0001, sp10);
    } else {
        func_80077adc(id, sp10);
        D_80131781 = 1;
    }
    func_80039ba8();
}
