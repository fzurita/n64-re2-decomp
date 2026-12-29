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
    u8 pad0[0x19A3C];
    s32 unk19A3C;
    u8 pad1[0x1C];
    s32 unk19A5C;
    u8 pad2[0x2DC];
    u8 *unk19D3C;
} S_800c76b0;

extern s32 func_8003994c();
extern s32 func_800479c8();
extern s32 ovl10_8017e20c();
extern s32 D_800c52dc;
extern S_800c76b0 D_800c76b0;
extern u8 ovl10_D_8017e734;
extern s32 ovl10_D_8017e8e4[];
void ovl10_8017e150(void) {
    s32 temp_a0;

    if (!(D_800c76b0.unk19A3C & 0x100) && (D_800c76b0.unk19A5C & 0x10000000) && (D_800c76b0.unk19D3C[4] == 3)) {
        ovl10_D_8017e734 = 1;
    }
    func_800479c8(D_800c52dc + 0x3B800, ovl10_D_8017e8e4, 0x14CF, 0);
    temp_a0 = ovl10_D_8017e8e4[6] + 0x200;
    func_8003994c(temp_a0, temp_a0, 0x100);
    ovl10_8017e20c(0xC68);
}
