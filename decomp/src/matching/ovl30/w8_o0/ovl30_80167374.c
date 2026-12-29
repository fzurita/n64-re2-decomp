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
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x2A];
    s16 unk2A;
    u8 pad1[6];
    s16 unk32;
} S_800e1130;

typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 h4;
} Entry30;

extern s32 func_80032d14();
extern s32 func_80037780();
extern S_800e1130 D_800e1130;
extern s32 D_800e9028;
extern Entry30 ovl30_D_80167ff4[];
void ovl30_80167374(void *arg0, s32 arg1, u8 arg2) {
    SVECTOR sv;
    s32 temp_a1;
    u32 temp_v1;
    u32 hi;
    u8 *temp_a0;
    Entry30 *temp_s2;

    temp_s2 = &ovl30_D_80167ff4[arg2];
    temp_a1 = (s16) func_80032d14((*(s16 *)((s8 *)(arg0) + (0x2A))), (*(s16 *)((s8 *)(arg0) + (0x32))), D_800e1130.unk2A, D_800e1130.unk32);
    temp_a0 = *(u8 **)((s8 *)(arg0) + (0x234)) + ((arg1 & 0xFF) * 0x178);
    temp_v1 = temp_s2->b0;
    hi = temp_v1 & 0x7F;
    if (!(temp_v1 & 0x80)) {
        sv.vx = (*(s16 *)(temp_a0 + 0x4E));
        sv.vy = (*(s16 *)(temp_a0 + 0x52));
        sv.vz = (*(s16 *)(temp_a0 + 0x56));
        func_80037780((hi << 0x18) | ((temp_s2->b1 + temp_s2->h2) << 0x10) | temp_s2->h4, temp_a1, &D_800e9028, &sv);
    } else {
        sv.vz = 0;
        sv.vy = 0;
        sv.vx = 0x12C;
        func_80037780((hi << 0x18) | ((temp_s2->b1 + temp_s2->h2) << 0x10) | temp_s2->h4, temp_a1, temp_a0 + 0x38, &sv);
    }
}
