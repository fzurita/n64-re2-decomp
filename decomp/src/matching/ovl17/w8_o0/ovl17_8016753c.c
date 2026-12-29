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
    u8 pad[0x1962];
    u8 unk1962;
} S_800e76b0;

typedef struct {
    s32 f0;
    u8 pad0[0x5C];
    s32 f60;
    u8 pad1[0xCC];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    s16 f13C;
    u8 pad2[0x3A];
} Sub17;

typedef struct {
    u8 pad0[0x66];
    u16 f66;
    u8 pad1[0x1CC];
    Sub17 *f234;
    u8 pad2[0x7C];
    u8 f2B4[0x30];
} Work17;

extern s32 func_80033604();
extern s32 ovl17_8016703c();
extern S_800e76b0 D_800e76b0;
s32 ovl17_8016753c(Work17 *arg0) {
    s32 temp_a0;
    s32 temp_a2;
    s32 var_a2;
    u32 temp_a0_2;
    u32 temp_a1;
    u32 var_t0;
    u8 b8;
    u8 *temp_s0;
    Sub17 *temp_v1;

    temp_s0 = arg0->f2B4;
    if (temp_s0[0x24] != 0xE) {
        temp_a2 = func_80033604() & 7;
        if (temp_s0[9] >= 3U) {
            b8 = temp_s0[8];
            if (!(((s32) b8 >> temp_a2) & 1)) {
                temp_a0 = temp_a2 * 2;
                temp_a1 = temp_a0 + 3;
                temp_a0_2 = temp_a0 + 4;
                temp_s0[8] = b8 | (1 << temp_a2);
                temp_s0[9] -= 1;
                for (var_t0 = temp_a1; var_t0 <= temp_a0_2; ) {
                    u16 ang;
                    temp_v1 = &arg0->f234[var_t0];
                    var_a2 = temp_v1->f0;
                    if (D_800e76b0.unk1962 & 8) {
                        var_a2 |= 0x4A;
                    }
                    temp_v1->f0 = var_a2;
                    ang = arg0->f66;
                    var_t0++;
                    temp_v1->f138 = 0;
                    temp_v1->f134 = 0x258;
                    temp_v1->f132 = -0x78;
                    temp_v1->f136 = 0xA;
                    temp_v1->f13C = -0x64;
                    temp_v1->f60 = 0x2F2F2F;
                    temp_v1->f130 = ang + 0x800;
                }
                ovl17_8016703c(arg0, temp_a1, 1);
                return 0;
            }
        }
        ovl17_8016703c(arg0, 0x13U, 1);
        return 1;
    }
    return 1;
}
