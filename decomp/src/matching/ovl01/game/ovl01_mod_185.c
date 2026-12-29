/* Merged Pure-C TU: ovl01/game/ovl01_mod_187 (4 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
} S6a75c;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} S6a7ecVec;
typedef struct {
    s16 f0;
    s16 f2;
    u16 f4;
    u16 f6;
} S6a880;

extern S6a75c D_800b9328;
extern S6a7ecVec D_800b9330;

s32 func_8006a6c8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 temp_lo;
    s32 var_a0;

    temp_lo = (s32)(arg5 * (arg0 - arg2)) / arg4;
    var_a0 = 0;
    if (temp_lo < (arg1 - arg3)) {
        var_a0 = 2;
        if (-temp_lo < (arg1 - (arg3 + arg5))) {
            var_a0 = 3;
        }
    } else if (-temp_lo > (arg1 - (arg3 + arg5))) {
        var_a0 = 1;
    }
    return var_a0;
}

s32 func_8006a75c(s32 arg0) {
    extern void func_8008383c(s32, s32, S6a75c *, S6a75c *);

    S6a75c sp10 = D_800b9328;
    s32 res = 0;
    s32 v;

    func_8008383c(0, arg0, &sp10, &sp10);
    v = sp10.f0;
    if (v < 0) {
        v = -v;
    }
    if (v > 0x4000) {
        res = 1;
    }
    v = sp10.f4;
    if (v < 0) {
        v = -v;
    }
    if (v > 0x4000) {
        res = 2;
    }
    return res;
}

s32 func_8006a7ec(s32 arg0) {
    extern void func_8008383c(s32, s32, S6a7ecVec *, S6a7ecVec *);

    S6a7ecVec v = D_800b9330;
    s32 res;

    func_8008383c(0, arg0, &v, &v);
    res = 0;
    if (v.y < -0x4000) {
        res = 1;
    }
    if (v.x > 0x4000) {
        res = 2;
    }
    if (v.x < -0x4000) {
        res = 3;
    }
    if (v.z > 0x4000) {
        res = 4;
    }
    if (v.z < -0x4000) {
        res = 5;
    }
    return res;
}

s32 func_8006a880(s32 arg0, S6a880 *arg1) {
    switch (arg0) {
    case 0:
        return arg1->f0 + arg1->f4;
    case 1:
        return arg1->f2;
    case 2:
        return arg1->f0;
    case 3:
        return arg1->f2 + arg1->f6;
    }
}
