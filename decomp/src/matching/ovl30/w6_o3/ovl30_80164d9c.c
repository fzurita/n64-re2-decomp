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
    s32 f19A3C;
    u8 pad1[0x19C72 - 0x19A40];
    s16 f19C72;
} S_800c76b0;

extern s32 func_80033604(void);
extern s32 ovl30_80164d04();
extern S_800c76b0 D_800c76b0;
void ovl30_80164d9c(void *arg0) {
    u32 var_v1;

    if (D_800c76b0.f19C72 >= 0) {
        var_v1 = 0x1C2;
        if (D_800c76b0.f19A3C & 0x20) {
            var_v1 = 0x177;
        }
        if (((*(u8 *)((s8 *)(arg0) + (0x2C7))) == 0) && (ovl30_80164d04(arg0, (u32) (*(s16 *)((s8 *)(arg0) + (0x1F2))) < var_v1) == 0) && ((0x1A0 >> (func_80033604() & 0xF)) & 1)) {
            (*(s8 *)((s8 *)(arg0) + (5))) = 7;
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        }
    }
}
