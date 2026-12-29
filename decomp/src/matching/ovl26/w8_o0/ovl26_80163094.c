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
    u8 pad[0x19A78];
    u16 unk19A78;
} S_800c76b0;

extern s32 func_80033604();
extern s32 func_80089d54();
extern s32 ovl26_80162f98();
extern S_800c76b0 D_800c76b0;
extern u8 ovl26_D_80167298[];
void ovl26_80163094(void *arg0, s32 arg1, s32 arg2) {
    u8 *p = (u8 *)arg0 + 0x2B4;
    s32 temp_v1;
    s32 var_v0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 2);
        D_800c76b0.unk19A78 &= 0xFFBF;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) ((((*(u8 *)((s8 *)(arg0) + (0x2CD))) * 0xD) + 5) << 0x18);
    }
    temp_v1 = (*(s16 *)((s8 *)(arg0) + (0x130)));
    if (p[0x19] != 0) {
        var_v0 = temp_v1 + 0x2B;
    } else {
        var_v0 = temp_v1 - 0x2B;
    }
    (*(s16 *)((s8 *)(arg0) + (0x130))) = var_v0;
    if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
        (*(u8 *)((s8 *)(arg0) + (0x2BC))) = ovl26_D_80167298[func_80033604() & 7];
        ovl26_80162f98(arg0);
    }
}
