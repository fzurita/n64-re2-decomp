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
} S_arg1;

s32 func_8006a42c(S_arg0 *arg0, S_arg1 *arg1) {
    s32 temp_lo;
    s32 res;

    temp_lo = (arg1->unk6 * (arg0->unk0 - arg1->unk0)) / arg1->unk4;
    res = 0;
    if (temp_lo < (arg0->unk8 - arg1->unk2)) {
        res = 2;
        if (-temp_lo < (arg0->unk8 - (arg1->unk2 + arg1->unk6))) {
            res = 3;
        }
    } else if (-temp_lo > (arg0->unk8 - (arg1->unk2 + arg1->unk6))) {
        res = 1;
    }
    return res;
}
