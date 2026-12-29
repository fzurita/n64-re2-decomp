/* Merged Pure-C TU: ovl01/game/ovl01_mod_116 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    s16 m[3][3];
} Mat3;
typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0A;
    s16 f0C;
    s16 f0E;
    s16 f10;
} Obj;

extern f32 sqrtf(f32);

void func_80041d6c(Obj *arg0, Obj *arg1) {
    f32 v[6];
    f32 inv;

    v[0] = (f32)arg0->f00 * (1.0f / 4096.0f);
    v[1] = (f32)arg0->f02 * (1.0f / 4096.0f);
    v[2] = (f32)arg0->f04 * (1.0f / 4096.0f);
    v[3] = (f32)arg0->f0C * (1.0f / 4096.0f);
    v[4] = (f32)arg0->f0E * (1.0f / 4096.0f);
    v[5] = (f32)arg0->f10 * (1.0f / 4096.0f);

    inv = 1.0f / sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    v[0] *= inv;
    arg1->f00 = (s16)(v[0] * 4096.0f);
    v[1] *= inv;
    arg1->f02 = (s16)(v[1] * 4096.0f);
    v[2] *= inv;
    arg1->f04 = (s16)(v[2] * 4096.0f);

    inv = 1.0f / sqrtf(v[3] * v[3] + v[4] * v[4] + v[5] * v[5]);
    v[3] *= inv;
    arg1->f0C = (s16)(v[3] * 4096.0f);
    v[4] *= inv;
    arg1->f0E = (s16)(v[4] * 4096.0f);
    v[5] *= inv;
    arg1->f10 = (s16)(v[5] * 4096.0f);
}

f32 func_80041f6c(f32 *arg0) {
    f32 x = arg0[0];
    f32 y = arg0[1];
    f32 z = arg0[2];
    return sqrtf((x * x) + (y * y) + (z * z));
}
