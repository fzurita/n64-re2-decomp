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
    u8 pad[0x21962];
    u8 unk21962;
} S_800c76b0;

typedef struct {
    s32 f0;
    u8 pad0[0x24];
    s16 f28;
    s16 f2A;
    s16 f2C;
    s16 f2E;
    u16 f30;
    s16 f32;
    u8 pad1[0x2C];
    s32 f60;
    u8 pad2[0xAD];
    s8 f111;
    u8 pad3[0xC];
    s16 f11E;
    u8 pad4[0x58];
} Sub17;

typedef struct {
    u8 pad0[5];
    s8 f5;
    u8 pad1[0x60];
    u16 f66;
    u8 pad2[0x1CC];
    Sub17 *f234;
    u8 pad3[0x7C];
    u8 f2B4[8];
    u8 f2BC;
    u8 f2BD;
} Work17;

extern s32 func_80033604();
extern s32 ovl17_801647c8();
extern s32 ovl17_8016703c();
extern S_800c76b0 D_800c76b0;
void ovl17_80165408(Work17 *arg0, s32 arg1, s32 arg2) {
    s32 temp_a0;
    s32 temp_s1;
    s32 var_v1;
    u8 temp_a1;
    Sub17 *temp_a0_2;
    Sub17 *temp_t0;
    u8 *temp_s0;

    temp_s0 = arg0->f2B4;
    temp_a0 = func_80033604() & 7;
    temp_s1 = (temp_a0 * 2) + 3;
    if (temp_s0[9] >= 3U) {
        temp_a1 = temp_s0[8];
        if (!(((s32) temp_a1 >> temp_a0) & 1)) {
            s32 ang;
            temp_s0[8] = temp_a1 | (1 << temp_a0);
            temp_s0[9] = temp_s0[9] - 1;
            temp_a0_2 = &arg0->f234[temp_s1];
            var_v1 = temp_a0_2[1].f0;
            temp_t0 = temp_a0_2 + 1;
            if (D_800c76b0.unk21962 & 8) {
                var_v1 |= 0x1062;
            }
            temp_a0_2[1].f0 = var_v1;
            temp_t0->f60 = 0x101F3F;
            ang = arg0->f66;
            temp_t0->f2C = 0x64;
            temp_t0->f11E = 0;
            temp_t0->f2A = 0;
            temp_t0->f111 = 0x1E;
            temp_t0->f2E = 0;
            ang += 0x800;
            temp_t0->f28 = ang;
            ang = arg0->f66;
            temp_t0->f32 = 0x400;
            temp_t0->f30 = ang;
        }
    }
    ovl17_8016703c(arg0, temp_s1, 7);
    temp_t0 = &arg0->f234[temp_s1];
    temp_t0->f60 = 0x102F4F;
    arg0->f5 = 2;
    ovl17_801647c8(arg0, arg1, arg2);
}
