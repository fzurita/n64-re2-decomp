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
    u8 pad3[0x15];
    s16 unk18;
} S_800ebb94;
extern S_800ebb94 *D_800ebb94;
void func_80039f08(void) {
    S_800ebb94 *p = D_800ebb94;
    if (p->unk2 != 0) {
        p->unk2 -= 1;
        return;
    }
    p->unk1 = 0;
    p->unk0 = 0;
    p->unk18 = 0;
}
