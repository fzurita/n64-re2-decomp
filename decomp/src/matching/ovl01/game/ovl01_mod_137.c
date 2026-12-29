/* Merged Pure-C TU: ovl01/game/ovl01_mod_137 (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern f32 func_80006be0(f32);
extern f32 func_8000d050(f32);

void func_8004953c(f32 (*m)[3], f32 arg1) {
    f32 s = func_8000d050(arg1);
    f32 c = func_80006be0(arg1);
    f32 t;

    t = m[0][1];
    m[0][1] = t * c - m[0][2] * s;
    m[0][2] = t * s + m[0][2] * c;

    t = m[1][1];
    m[1][1] = t * c - m[1][2] * s;
    m[1][2] = t * s + m[1][2] * c;

    t = m[2][1];
    m[2][1] = t * c - m[2][2] * s;
    m[2][2] = t * s + m[2][2] * c;

    t = m[3][1];
    m[3][1] = t * c - m[3][2] * s;
    m[3][2] = t * s + m[3][2] * c;
}

void func_80049674(f32 (*arg0)[3], f32 arg1) {
    f32 s = func_8000d050(arg1);
    f32 c = func_80006be0(arg1);
    f32 t;

    t = arg0[0][0];
    arg0[0][0] = t * c + arg0[0][2] * s;
    arg0[0][2] = -t * s + arg0[0][2] * c;

    t = arg0[1][0];
    arg0[1][0] = t * c + arg0[1][2] * s;
    arg0[1][2] = -t * s + arg0[1][2] * c;

    t = arg0[2][0];
    arg0[2][0] = t * c + arg0[2][2] * s;
    arg0[2][2] = -t * s + arg0[2][2] * c;

    t = arg0[3][0];
    arg0[3][0] = t * c + arg0[3][2] * s;
    arg0[3][2] = -t * s + arg0[3][2] * c;
}

void func_800497b4(f32 *arg0, f32 arg1) {
    f32 s = func_8000d050(arg1);
    f32 c = func_80006be0(arg1);
    f32 a;

    a = arg0[0];
    arg0[0] = a * c - arg0[1] * s;
    arg0[1] = a * s + arg0[1] * c;

    a = arg0[3];
    arg0[3] = a * c - arg0[4] * s;
    arg0[4] = a * s + arg0[4] * c;

    a = arg0[6];
    arg0[6] = a * c - arg0[7] * s;
    arg0[7] = a * s + arg0[7] * c;

    a = arg0[9];
    arg0[9] = a * c - arg0[10] * s;
    arg0[10] = a * s + arg0[10] * c;
}
