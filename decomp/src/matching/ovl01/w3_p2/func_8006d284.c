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
    u8 pad[0x21602];
    s16 unk21602;
} S_800c76b0;

typedef struct {
    u8 pad[0x1458];
    u32 unk1458;
} S_80113ad0;

extern S_800c76b0 D_800c76b0;
extern S_80113ad0 D_80113ad0;

void func_8006d284(void) {
    u32 temp_v1;
    u32 temp_a0;

    temp_a0 = D_80113ad0.unk1458 * 2;
    temp_v1 = ((D_80113ad0.unk1458 + (temp_a0 >> 16)) & 0xFFFF) + (temp_a0 & 0xFFFF0000);
    D_80113ad0.unk1458 = temp_v1;
    D_800c76b0.unk21602 = (s16)temp_v1;
}
