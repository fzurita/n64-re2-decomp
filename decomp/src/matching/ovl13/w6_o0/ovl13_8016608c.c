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
    u8 pad0[0x1828C];
    s32 *unk1828C;
} S_800c76b0;

extern S_800c76b0 D_800c76b0;
extern s32 D_800e13f0[];
void ovl13_8016608c(s32 arg0) {
    s32 *var_a0;
    s32 temp_v1;
    u16 temp_a1;

    for (var_a0 = D_800e13f0; var_a0 != D_800c76b0.unk1828C; var_a0++) {
        temp_v1 = *var_a0;
        if ((*(u8 *)((s8 *)(temp_v1) + (8))) == 0x21) {
            temp_a1 = (*(u16 *)((s8 *)(temp_v1) + (0x2C6)));
            if (!(temp_a1 & 4)) {
                (*(u16 *)((s8 *)(temp_v1) + (0x2C6))) = (u16) (temp_a1 | arg0);
                (*(s8 *)((s8 *)(temp_v1) + (0x2BC))) = 0;
                (*(s8 *)((s8 *)(temp_v1) + (0x2BB))) = 0;
            }
        }
    }
}
