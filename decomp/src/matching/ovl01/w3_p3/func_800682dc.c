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
    s32 unk0;
    s32 unk4;
    s32 unk8;
} S_arg0;

typedef struct {
    s16 unk0;
    s16 unk2;
    u16 unk4;
    u16 unk6;
} S_arg2;

s32 func_800682dc(S_arg0 *arg0, s32 arg1, S_arg2 *arg2) {
    return (arg0->unk8 - (arg2->unk2 - arg1)) < (((arg0->unk0 - (arg2->unk0 + arg2->unk4 + arg1)) * (-arg2->unk6 - arg1 * 2)) / (arg2->unk4 + arg1 * 2));
}
