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
    u8 pad0[2];
    s8 unk2;
    u8 pad3;
    u8 unk4[4];
    s8 unk8[4];
    u8 unkC[4][4];
    s32 unk1C;
    u8 pad20[0x40];
    s32 unk60[4][4];
} S_6e48c;

s32 func_8006e48c(S_6e48c *arg0) {
    s32 temp_v1;
    s32 temp_a2;
    u8 val;

    temp_v1 = arg0->unk2;
    temp_a2 = arg0->unk8[temp_v1];
    arg0->unk1C = arg0->unk60[temp_v1][temp_a2];
    val = arg0->unkC[temp_v1][temp_a2];
    arg0->unk8[temp_v1] = temp_a2 - 1;
    arg0->unk4[temp_v1] = val;
    return 1;
}
