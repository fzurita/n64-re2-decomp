/* Merged Pure-C TU: ovl01/game/ovl01_mod_127 (22 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct { s32 f0, f4, f8, fC, f10; u32 f14, f18; } Tex479c8;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x10];
    u8 *f18;
} Dst_47bf8;
typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect_47bf8;

extern s32 D_800b8934;

extern void func_80004cfc(u16, Tex479c8 *, s32, void *);
extern u16 func_800844cc(s32);

void func_80047824(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, u16 arg4) {
    s32 t1 = arg1 + arg3;
    s32 t2 = arg2 + arg4;
    arg0[0x10] = arg1;
    arg0[0x08] = arg1;
    arg0[0x20] = t1;
    arg0[0x18] = t1;
    arg0[0x19] = arg2;
    arg0[0x09] = arg2;
    arg0[0x21] = t2;
    arg0[0x11] = t2;
}

void func_80047854(void *arg0, s8 arg1, s8 arg2, s16 arg3, s32 arg4) {
    (*(s8 *)((s8 *)(arg0) + (8))) = arg1;
    (*(s8 *)((s8 *)(arg0) + (9))) = arg2;
    (*(s16 *)((s8 *)(arg0) + (0x10))) = arg3;
    (*(s16 *)((s8 *)(arg0) + (0x12))) = (s16) arg4;
}

void func_8004786c(void *arg0, s8 arg1, s8 arg2, s8 arg3) {
    (*(s8 *)(arg0)) = arg1;
    (*(s8 *)((s8 *)(arg0) + (1))) = arg2;
    (*(s8 *)((s8 *)(arg0) + (2))) = arg3;
}

void func_8004787c(void *arg0, s8 arg1, s8 arg2, s8 arg3) {
    (*(s8 *)(arg0)) = arg1;
    (*(s8 *)((s8 *)(arg0) + (1))) = arg2;
    (*(s8 *)((s8 *)(arg0) + (2))) = arg3;
}

void func_8004788c(void *arg0, s8 arg1, s8 arg2, s8 arg3) {
    (*(s8 *)(arg0)) = arg1;
    (*(s8 *)((s8 *)(arg0) + (1))) = arg2;
    (*(s8 *)((s8 *)(arg0) + (2))) = arg3;
}

void func_8004789c(void *arg0, s8 arg1, s8 arg2, s8 arg3) {
    (*(s8 *)((s8 *)(arg0) + (4))) = arg1;
    (*(s8 *)((s8 *)(arg0) + (5))) = arg2;
    (*(s8 *)((s8 *)(arg0) + (6))) = arg3;
}

void func_800478ac(void *arg0, s8 arg1, s8 arg2) {
    (*(s8 *)((s8 *)(arg0) + (8))) = arg1;
    (*(s8 *)((s8 *)(arg0) + (9))) = arg2;
}

void func_800478b8(void *arg0, s16 arg1, s16 arg2) {
    (*(s16 *)((s8 *)(arg0) + (4))) = arg1;
    (*(s16 *)((s8 *)(arg0) + (6))) = arg2;
}

void func_800478c4(void *arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4) {
    (*(s16 *)((s8 *)(arg0) + (4))) = arg1;
    (*(s16 *)((s8 *)(arg0) + (6))) = arg2;
    (*(s16 *)((s8 *)(arg0) + (8))) = arg3;
    (*(s16 *)((s8 *)(arg0) + (0xA))) = (s16) arg4;
}

void func_800478dc(void *arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    (*(s16 *)((s8 *)(arg0) + (4))) = arg1;
    (*(s16 *)((s8 *)(arg0) + (6))) = arg2;
    (*(s16 *)((s8 *)(arg0) + (0xC))) = arg3;
    (*(s16 *)((s8 *)(arg0) + (0xE))) = (s16) arg4;
    (*(s16 *)((s8 *)(arg0) + (0x14))) = (s16) arg5;
    (*(s16 *)((s8 *)(arg0) + (0x16))) = (s16) arg6;
    (*(s16 *)((s8 *)(arg0) + (0x1C))) = (s16) arg7;
    (*(s16 *)((s8 *)(arg0) + (0x1E))) = (s16) arg8;
}

void func_80047914(void *arg0, s8 arg1, s8 arg2, s8 arg3, u16 arg4, u16 arg5, u16 arg6, u16 arg7, u16 arg8) {
    (*(s8 *)((s8 *)(arg0) + (8))) = arg1;
    (*(s8 *)((s8 *)(arg0) + (9))) = arg2;
    (*(s8 *)((s8 *)(arg0) + (0x14))) = arg3;
    (*(s8 *)((s8 *)(arg0) + (0x15))) = (s8) arg4;
    (*(s8 *)((s8 *)(arg0) + (0x20))) = (s8) arg5;
    (*(s8 *)((s8 *)(arg0) + (0x21))) = (s8) arg6;
    (*(s8 *)((s8 *)(arg0) + (0x2C))) = (s8) arg7;
    (*(s8 *)((s8 *)(arg0) + (0x2D))) = (s8) arg8;
}

void func_8004794c(void *arg0, s8 arg1, s8 arg2, s8 arg3, u16 arg4, u16 arg5, u16 arg6, u16 arg7, u16 arg8) {
    (*(s8 *)((s8 *)(arg0) + (8))) = arg1;
    (*(s8 *)((s8 *)(arg0) + (9))) = arg2;
    (*(s8 *)((s8 *)(arg0) + (0x10))) = arg3;
    (*(s8 *)((s8 *)(arg0) + (0x11))) = (s8) arg4;
    (*(s8 *)((s8 *)(arg0) + (0x18))) = (s8) arg5;
    (*(s8 *)((s8 *)(arg0) + (0x19))) = (s8) arg6;
    (*(s8 *)((s8 *)(arg0) + (0x20))) = (s8) arg7;
    (*(s8 *)((s8 *)(arg0) + (0x21))) = (s8) arg8;
}

void func_80047984(void *arg0, s8 arg1, s8 arg2, s8 arg3, u16 arg4, u16 arg5, u16 arg6, u16 arg7, u16 arg8) {
    (*(s8 *)((s8 *)(arg0) + (0x48))) = arg1;
    (*(s8 *)((s8 *)(arg0) + (0x49))) = arg2;
    (*(s8 *)((s8 *)(arg0) + (0x4A))) = arg3;
    (*(s8 *)((s8 *)(arg0) + (0x4B))) = (s8) arg4;
    (*(s8 *)((s8 *)(arg0) + (0x4C))) = (s8) arg5;
    (*(s8 *)((s8 *)(arg0) + (0x4D))) = (s8) arg6;
    (*(s8 *)((s8 *)(arg0) + (0x4E))) = (s8) arg7;
    (*(s8 *)((s8 *)(arg0) + (0x4F))) = (s8) arg8;
}

void func_800479bc(void *arg0, s16 arg1, s16 arg2) {
    (*(s16 *)((s8 *)(arg0) + (0x10))) = arg1;
    (*(s16 *)((s8 *)(arg0) + (0x12))) = arg2;
}

u32 func_800479c8(Tex479c8 *arg0, Tex479c8 *arg1, u16 arg2) {
    u32 pix_sz;
    u32 pal_sz;
    u8 *src;
    u8 *src2;
    u8 *dst;
    s32 n1, n2;

    func_80004cfc(arg2, arg0, 0, &D_800b8934);
    *arg1 = *arg0;
    pix_sz = arg1->f4 * arg1->f8;
    src = (u8 *)arg0 + 0x14;
    if (arg1->f0 == 0 || (arg1->f0 & 0xFF) == 0xFF) {
        do { do { do { do { do { do { pix_sz >>= 1; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
    }
    { u32 _p = (u32)arg0; if ((_p << 1) & 1U) { do { do { do { do { do { do { do { do { do { do { do { do { do { do { arg1->f14 = _p + (u32)src; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } }
    dst = (u8 *)(((u32)src + 7) & ~7);
    arg1->f14 = (u32)dst;
    pal_sz = arg1->fC * arg1->f10 * 2;
    if (src != dst) {
        n1 = pix_sz + pal_sz;
        if (n1 == 0) goto L1_done;
    L1:
        n1--;
        dst[n1] = src[n1];
        if (n1 != 0) goto L1;
    }
L1_done:
    src2 = (u8 *)(arg1->f14 + pix_sz);
    dst = (u8 *)(((u32)src2 + 7) & ~7);
    arg1->f18 = (u32)dst;
    if (src2 != dst) {
        n2 = pal_sz;
        while (n2 != 0) {
            n2--;
            dst[n2] = src2[n2];
        }
    }
    
    return arg1->f18 + pal_sz;
}

void func_80047b04(void *arg0, u16 arg1) {
    if (arg1) {
        (*(s8 *)((s8 *)(arg0) + (3))) = 2;
        return;
    }
    (*(s8 *)((s8 *)(arg0) + (3))) = 0;
}

void func_80047b20(void *arg0, u16 arg1) {
    if (arg1) {
        (*(s8 *)((s8 *)(arg0) + (7))) = 2;
        return;
    }
    (*(s8 *)((s8 *)(arg0) + (7))) = 0;
}

void func_80047b3c(void *arg0, u16 arg1) {
    if (arg1) {
        (*(s8 *)((s8 *)(arg0) + (3))) = 2;
        return;
    }
    (*(s8 *)((s8 *)(arg0) + (3))) = 0;
}

void func_80047b58(void *arg0, u16 arg1) {
    if (arg1) {
        (*(s8 *)((s8 *)(arg0) + (3))) = 2;
        return;
    }
    (*(s8 *)((s8 *)(arg0) + (3))) = 0;
}

void func_80047b74(void *arg0, void *arg1, u16 *arg2) {
    s32 var_t0;
    s32 var_v1;
    u16 *var_a2;
    u16 *var_a3;
    u16 temp_v0;

    var_a2 = arg2;
    var_t0 = 0;
    var_a3 = (u16 *)((*(s32 *)((s8 *)(arg0) + (0x14))) + ((*(s32 *)((s8 *)(arg0) + (4))) * (*(s16 *)((s8 *)(arg1) + (2)))) + (*(s16 *)(arg1)));
    if ((*(s16 *)((s8 *)(arg1) + (6))) > 0) {
        do {
            var_v1 = 0;
            if ((*(s16 *)((s8 *)(arg1) + (4))) > 0) {
                do {
                    temp_v0 = *var_a2;
                    var_a2 += 1;
                    var_v1 += 2;
                    *var_a3 = temp_v0;
                    var_a3 += 1;
                } while (var_v1 < (*(s16 *)((s8 *)(arg1) + (4))));
            }
            var_t0 += 1;
            var_a3 = (u16 *)((unsigned char *)var_a3 + ((*(s32 *)((s8 *)(arg0) + (4))) - (*(s16 *)((s8 *)(arg1) + (4)))));
        } while (var_t0 < (*(s16 *)((s8 *)(arg1) + (6))));
    }
}

void func_80047bf8(Dst_47bf8 *arg0, Rect_47bf8 *arg1, s16 *arg2) {
    s16 *dst;
    s32 y;
    s32 x;
    dst = (s16 *)(arg0->f18 + arg0->f4 * arg1->y * 2 + arg1->x);
    for (y = 0; y < arg1->h; y++) {
        for (x = 0; x < arg1->w; x += 2) {
            *dst++ = func_800844cc(*arg2++);
        }
        dst = (s16 *)((u8 *)dst + (arg0->f4 - arg1->w));
    }
}

void func_80047cc8(void *arg0, void *arg1, u16 arg2, u16 arg3) {
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_t0;
    s32 var_v1;
    u16 *var_a2;
    u16 *var_a3;
    u16 temp_v0_2;

    temp_v1 = (*(s32 *)((s8 *)(arg0) + (4)));
    var_t0 = 0;
    temp_v0 = (*(s32 *)((s8 *)(arg0) + (0x14)));
    var_a3 = temp_v0 + (temp_v1 * arg3) + arg2;
    var_a2 = temp_v0 + (temp_v1 * (*(s16 *)((s8 *)(arg1) + (2)))) + (*(s16 *)(arg1));
    if ((*(s16 *)((s8 *)(arg1) + (6))) > 0) {
        do {
            var_v1 = 0;
            if ((*(s16 *)((s8 *)(arg1) + (4))) > 0) {
                do {
                    temp_v0_2 = *var_a2;
                    var_a2 += 1;
                    var_v1 += 2;
                    *var_a3 = temp_v0_2;
                    var_a3 += 1;
                } while (var_v1 < (*(s16 *)((s8 *)(arg1) + (4))));
            }
            var_t0 += 1;
            temp_v1_2 = (*(s32 *)((s8 *)(arg0) + (4))) - (*(s16 *)((s8 *)(arg1) + (4)));
            var_a3 = (u16 *)((unsigned char *)var_a3 + temp_v1_2);
            var_a2 = (u16 *)((unsigned char *)var_a2 + temp_v1_2);
        } while (var_t0 < (*(s16 *)((s8 *)(arg1) + (6))));
    }
}
