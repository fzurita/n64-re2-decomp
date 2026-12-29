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
    u8 pad[0x1E4];
    s32 unk1E4;
} S_80131550;

extern s32 func_80036290();
extern s32 func_80036734();
extern S_80131550 D_80131550;
extern s32 ovl33_D_80167340;
extern s32 ovl33_D_801673c8;
extern s32 ovl33_D_80167440;
s32 ovl33_8016664c(s32 arg0) {
    s32 temp_s0;
    s32 var_v1;
    s32 n;

    temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80036290(arg0, temp_s0, (s32) &ovl33_D_80167340);
    func_80036290(arg0, temp_s0, (s32) &ovl33_D_801673c8);
    func_80036290(arg0, temp_s0, (s32) &ovl33_D_80167440);
    if (D_80131550.unk1E4 != 0) {
        D_80131550.unk1E4 += 1;
        if (D_80131550.unk1E4 == 8) {
            D_80131550.unk1E4 = 0;
        }
        n = (*(s16 *)((s8 *)((*(s32 **)((s8 *)((*(s32 **)((s8 *)(temp_s0) + (0xC8)))) + (4)))) + (0xE)));
        for (var_v1 = 0; var_v1 < n; var_v1++) {
        }
    }
    return func_80036734(arg0, temp_s0);
}
