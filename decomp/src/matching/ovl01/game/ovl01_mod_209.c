/* Merged Pure-C TU: ovl01/game/ovl01_mod_216 (12 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x5F];
    u16 f66;
    u8 pad68[0x182];
    s8 f1EA;
    u8 pad1EB[0x7D];
    u16 f268;
    u8 pad26A[6];
    u16 f270;
    u16 f272;
} Arg_81bf0;
typedef struct {
    u8 pad0[0x19A7A];
    u16 f19A7A;
} S_800c76b0;
typedef struct {
    u8 pad0[0x214];
    s32 *f214;
    u8 pad1[0x48];
    s16 f260;
    s16 f262;
    u8 pad2[0xC];
    s16 f270;
} Arg81d1c;
typedef struct {
    u8 pad0[5];
    u8 f5;
    u8 pad6[0x22];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1AC];
    u16 f1E0;
    u8 pad1E2[0x32];
    u32 *f214;
    u8 pad218[0x48];
    s16 f260;
    s16 f262;
    u8 pad264[0xC];
    s16 f270;
} Obj81de8;
typedef struct {
    u8 pad0[0x214];
    s32 *f214;
    u8 pad218[0x48];
    s16 f260;
    s16 f262;
} S_arg0;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x5F];
    u16 f66;
    u8 pad68[0x182];
    s8 f1EA;
    u8 pad1EB[0x29];
    u32 *f214;
    u8 pad218[0x50];
    union {
        u16 h;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } f268;
    u8 pad26A[6];
    u16 f270;
    u16 f272;
} S_arg0_u4;

extern S_800c76b0 D_800c76b0;

extern s32 func_80032e74(Arg81d1c *, s16, s16, s32);
extern void func_80032b5c(Obj81de8 *, s32);
extern s32 func_80040bb4(s32);
extern void func_80032ef4(S_arg0 *, s32, s32);
extern s32 func_80032f64(S_arg0 *, s32, s32);
extern void func_80032bd8(S_arg0_u4 *, s32, s32);
extern void func_800334c8(S_arg0_u4 *, s32, s32, s32);
extern s32 func_8000de9c();
extern u8 *func_8008b0ec(s32);
s32 func_80082388(u8 *arg0);

void func_80081bf0(Arg_81bf0 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54(void *, s32, s32, s32);

    switch (arg0->f6) {
    case 0:
        arg0->f6 = 1;
        arg0->f1EA = 7;
        if (arg0->f268 & 0x40) {
            arg0->f1EA = 0;
        }
    case 1:
        if (func_80089d54(arg0, arg1, arg2, ((((u8 *)arg0)[0x269] >> 7) << 16) | 0x200) != 0) {
            arg0->f6 = 2;
            if (arg0->f268 & 4) {
                arg0->f6 = 1;
            }
            arg0->f66 += arg0->f272;
        } else {
            u16 flg = arg0->f268;
            if (flg & 8) {
                u32 m = flg & 0x80;
                s32 b = (m != 0);
                if (func_80089d54(arg0, arg1, arg2, (b << 16) | 0x200) != 0) {
                    arg0->f6 = 2;
                    if (arg0->f268 & 4) {
                        arg0->f6 = 1;
                    }
                    arg0->f66 += arg0->f272;
                }
            }
            arg0->f66 += arg0->f270;
        }
        break;
    case 2:
        break;
    }
}

s32 func_80081d1c(Arg81d1c *arg0, s32 arg1, s32 arg2) {
    extern void func_80032dbc(Arg81d1c *, s16, s16, s16);
    extern void func_80077f30(s32, u32, Arg81d1c *);
    extern void func_80089d54(Arg81d1c *, s32, s32, s32);

    if (func_80032e74(arg0, arg0->f260, arg0->f262, 0x15E) != 0) {
        s32 flags;
        func_80032dbc(arg0, arg0->f260, arg0->f262, arg0->f270);
        flags = *arg0->f214;
        if (flags & 0x4000) {
            func_80077f30(0, (((u32)(flags & 0x2000) >> 13) * 3) + 4, arg0);
            D_800c76b0.f19A7A |= 2;
        }
        func_80089d54(arg0, arg1, arg2, 0x200);
        return 0;
    }
    return 1;
}

s32 func_80081de8(Obj81de8 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032dbc(Obj81de8 *, s32, s32, s32);
    extern void func_80077f30(s32, s32, Obj81de8 *);
    extern void func_80089d54(Obj81de8 *, s32, s32, s32);

    u32 flags;
    s32 dx;
    s32 dz;

    func_80032dbc(arg0, arg0->f260, arg0->f262, (s16)((1 - ((arg0->f1E0 >> 15) * 2)) * arg0->f270));
    func_80032b5c(arg0, 0);
    flags = *arg0->f214;
    if (flags & 0x4000) {
        if (arg0->f5 == 5) {
            func_80077f30(1, (((flags & 0x2000) >> 13) * 3) + 4, arg0);
            D_800c76b0.f19A7A |= 4;
        } else {
            func_80077f30(0, (((flags & 0x2000) >> 13) * 3) + 4, arg0);
            D_800c76b0.f19A7A |= 2;
        }
    }
    func_80089d54(arg0, arg1, arg2, 0x200);
    dx = arg0->f28 - arg0->f260;
    dz = arg0->f30 - arg0->f262;
    return func_80040bb4(dx * dx + dz * dz) < 100;
}

s32 func_80081f4c(S_arg0 *arg0, s32 arg1, s32 arg2) {
    extern void func_80077f30(s32, s32, S_arg0 *);
    extern void func_80089d54(S_arg0 *, s32, s32, s32);

    s32 flags;

    if (func_80032f64(arg0, arg0->f260, 0x80) == 0) {
        return 1;
    }
    func_80032ef4(arg0, arg0->f260, arg0->f262);
    flags = *arg0->f214;
    if (flags & 0x4000) {
        func_80077f30(0, (((u32)(flags & 0x2000) >> 0xD) * 3) + 4, arg0);
        D_800c76b0.f19A7A |= 2;
    }
    func_80089d54(arg0, arg1, arg2, 0x200);
    return 0;
}

void func_80082010(S_arg0_u4 *arg0, s32 arg1, s32 arg2) {
    extern void func_80077f30(s32, s32, S_arg0_u4 *);
    extern s32 func_80089d54(S_arg0_u4 *, s32, s32, s32);

    u32 flags;
    u32 f;
    switch (arg0->f6) {
    case 0:
        arg0->f6 = 1;
        arg0->f1EA = 7;
        if (arg0->f268.h & 0x40) {
            arg0->f1EA = 0;
        }
        f = arg0->f268.h;
        if (f & 0x100) {
            u32 x = f & 0x80;
            func_800334c8(arg0, arg1, arg2, x != 0);
        }
    case 1:
        flags = *arg0->f214;
        if (flags & 0x4000) {
            func_80077f30(0, (((flags & 0x2000) >> 13) * 3) + 4, arg0);
            D_800c76b0.f19A7A |= 2;
        }
        func_800334c8(arg0, arg1, arg2, arg0->f268.b.lo >> 7);
        if (func_80089d54(arg0, arg1, arg2, ((arg0->f268.b.lo >> 7) << 16) | 0x200) != 0) {
            arg0->f6 = 2;
            if (arg0->f268.h & 4) {
                arg0->f6 = 1;
            }
            arg0->f66 += arg0->f272;
            func_80032bd8(arg0, 0, 0);
            return;
        }
        func_80032bd8(arg0, 0, 0);
        f = arg0->f268.h;
        if (f & 8) {
            u32 x = f & 0x80;
            u32 b = (x != 0);
            if (func_80089d54(arg0, arg1, arg2, (b << 16) | 0x200) != 0) {
                arg0->f6 = 2;
                if (arg0->f268.h & 4) {
                    arg0->f6 = 1;
                }
                arg0->f66 += arg0->f272;
            }
            func_80032bd8(arg0, 0, 0);
        }
        arg0->f66 += arg0->f270;
        break;
    case 2:
        break;
    }
}

void func_80082200(s8 *arg0, s8 arg1, s32 arg2) {
    s32 var_v0;
    s8 *var_a0;

    var_a0 = arg0;
    var_v0 = arg2 - 1;
    if (arg2 != 0) {
        do {
            *var_a0 = arg1;
            var_v0 -= 1;
            var_a0 += 1;
        } while (var_v0 != -1);
    }
}

u8 *func_80082224(u8 *arg0, u8 *arg1, u32 arg2) {
    u32 var_v1;
    u8 *var_a1;
    u8 *var_a3;

    var_a1 = arg1;
    var_a3 = arg0;
    var_v1 = 0;
    if (arg2 != 0) {
        do {
            *var_a3 = *var_a1;
            if (*var_a1 != 0) {
                var_a1 += 1;
            }
            var_v1 += 1;
            var_a3 += 1;
        } while (var_v1 < arg2);
    }
    return arg0;
}

s32 func_8008225c(s32 arg0, s32 arg1, s32 arg2) {
    func_8000de9c();
    return arg0 + arg2;
}

u8 *func_80082290(u8 *arg0) {
    s32 len;
    u8 *dst;
    s32 i;

    if (arg0 == NULL) {
        return NULL;
    }
    len = func_80082388(arg0);
    dst = func_8008b0ec(len + 1);
    for (i = 0; i <= len; i++) {
        dst[i] = arg0[i];
    }
    return dst;
}

s32 func_80082308(u8 *arg0, u8 *arg1) {
    s32 diff = *arg0 - *arg1;

    if (diff == 0) {
        while (*arg0 != 0 && *arg1 != 0) {
            diff = *arg0++ - *arg1++;
            if (diff != 0) {
                break;
            }
        }
        if (diff == 0) {
            if (*arg0 != 0) {
                return *arg0;
            }
            if (*arg1 != 0) {
                return -*arg1;
            }
            return 0;
        }
    }
    return diff;
}

s32 func_80082388(u8 *arg0) {
    s32 var_v1;

    if (arg0 == NULL) {
        return 0;
    }
    var_v1 = 0;
    while (*arg0++ != 0) {
        var_v1 += 1;
    }
    return var_v1;
}

u8 *func_800823b0(u8 *arg0, u8 *arg1) {
    u8 *temp_v0;
    u8 *var_a0;
    u8 *var_a1;
    u8 var_v1;

    var_a0 = arg0;
    var_a1 = arg1;
    var_v1 = *var_a1;
    temp_v0 = var_a0;
    if (var_v1 != 0) {
        do {
            var_a1 += 1;
            *var_a0 = var_v1;
            var_v1 = *var_a1;
            var_a0 += 1;
        } while (var_v1 != 0);
    }
    *var_a0 = 0;
    return temp_v0;
}
