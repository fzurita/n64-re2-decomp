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
    u8 pad[0x19D3C];
    s32 *unk19D3C;
} S_800c76b0;

extern s32 func_80033604();
extern s32 ovl26_80166a04();
extern S_800c76b0 D_800c76b0;
extern s32 D_800e1130;
void ovl26_80162f98(void *arg0) {
    s16 var_v1;
    s32 *var_s2;
    u8 temp_v0;
    void *var_s0;

    if ((*(u8 *)((s8 *)(arg0) + (0x2B4))) != 0) {
        var_s2 = D_800c76b0.unk19D3C;
        var_s0 = (unsigned char *)(arg0) + 0x2B4;
    } else {
        var_s2 = &D_800e1130;
        var_s0 = (unsigned char *)(arg0) + 0x2B4;
    }
    var_v1 = -0x320;
    temp_v0 = (*(u8 *)((s8 *)(var_s0) + (0x19))) ^ 1;
    (*(u8 *)((s8 *)(var_s0) + (0x19))) = temp_v0;
    if (temp_v0 == 0) {
        var_v1 = 0x320;
    }
    (*(s16 *)((s8 *)(arg0) + (0x130))) = var_v1;
    (*(s8 *)((s8 *)(var_s0) + (0x1A))) = 0x3C;
    (*(s8 *)((s8 *)(arg0) + (5))) = 1;
    (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
    ovl26_80166a04(arg0);
    if ((((*(s32 *)((s8 *)(var_s2) + (4))) & 0xFFFF0000) == 0x01020000) && ((0xBD0 >> (func_80033604() & 0xF)) & 1)) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 5;
        (*(s8 *)((s8 *)(var_s0) + (0x26))) = 1;
    }
    (*(s8 *)((s8 *)(var_s0) + (0xA))) = 0;
    (*(s8 *)((s8 *)(var_s0) + (8))) = 0;
    (*(s8 *)((s8 *)(var_s0) + (9))) = 0;
}
