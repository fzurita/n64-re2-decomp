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
    u8 pad[0x19D44];
    s32 *unk19D44;
    s32 *unk19D48;
    s32 *unk19D4C;
    s32 *unk19D50;
} S_800c76b0;

extern s32 func_800844e4();
extern S_800c76b0 D_800c76b0;
void ovl32_8016676c(void) {
    S_800c76b0 *g = &D_800c76b0;
    s32 temp_v0;

    temp_v0 = func_800844e4();
    g->unk19D44[1] = temp_v0;
    g->unk19D48[1] = temp_v0;
    g->unk19D4C[1] = temp_v0;
    g->unk19D50[1] = temp_v0;
}
