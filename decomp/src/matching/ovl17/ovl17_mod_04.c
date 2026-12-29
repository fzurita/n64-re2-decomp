/* Merged Pure-C TU: ovl17/ovl17_mod_04 (17 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

extern s32 ovl17_D_80167e6c;
extern s32 ovl17_D_80167e8c[];
extern s32 ovl17_D_80167ed8;
extern u8 ovl17_D_80167ee8[];
extern s32 ovl17_D_80167ef0;
extern s32 ovl17_D_80167f00;
extern s32 ovl17_D_80167f0c;

extern s32 ovl17_80163868();
extern s32 func_80089d54();
extern s32 ovl17_80166e18();
extern s32 func_80074d64();
extern s32 func_80033604();
extern s32 ovl17_8016703c();
extern s32 ovl17_80162148();
extern s32 ovl17_8016753c();
extern s32 ovl17_80167688();
extern s32 func_80032bd8();
extern f32 func_80077d18();
void ovl17_80164e1c(void *arg0, s32 arg1, s32 arg2);

s32 ovl17_801645e8(void *arg0) {
    s16 var_v1;

    var_v1 = (*(s16 *)((s8 *)(arg0) + (0x2C2)));
    if ((*(u8 *)((s8 *)(arg0) + (0x2CC))) == 0) {
        var_v1 = -var_v1;
    }
    return (((*(u8 *)((s8 *)(arg0) + (0x2CC))) << 0xA) + (var_v1 - (var_v1 >> 2))) & 0xFFF;
}

void ovl17_8016461c(void *arg0) {
    ((s32 (*)()) (&ovl17_D_80167e6c)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl17_80164650(void *arg0) {
    ovl17_80163868();
    (*(s8 *)((s8 *)(arg0) + (5))) = 2;
    (*(s16 *)((s8 *)(arg0) + (6))) = 0;
}

void ovl17_80164680(void *arg0, s32 arg1, s32 arg2) {
    u32 var_v0;

    func_80089d54(arg0, arg1, arg2, 0x400);
    if ((*(u8 *)((s8 *)(arg0) + (0x2D3))) != 0) {
        var_v0 = (*(s32 *)((s8 *)(arg0) + (0x290))) & 0x3FFFFFFF;
    } else {
        var_v0 = (*(u32 *)((s8 *)(arg0) + (0x28C)));
    }
    if ((var_v0 < 0x1C20U) || (ovl17_80166e18(arg0, (*(s32 *)((s8 *)(arg0) + (0x2C4))), (*(u8 *)((s8 *)(arg0) + (0x2CC)))) != 0)) {
        if ((*(u8 *)((s8 *)(arg0) + (0x2D3))) != 0) {
            if ((u32)((*(s32 *)((s8 *)(arg0) + (0x290))) & 0x3FFFFFFF) >= 0xBB8U) {
                (*(s8 *)((s8 *)(arg0) + (5))) = 3;
            } else {
                (*(s8 *)((s8 *)(arg0) + (5))) = 7;
            }
        } else {
            if ((u32)(*(u32 *)((s8 *)(arg0) + (0x28C))) >= 0xBB8U) {
                (*(s8 *)((s8 *)(arg0) + (5))) = 3;
            } else {
                (*(s8 *)((s8 *)(arg0) + (5))) = 7;
            }
        }
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
}

void ovl17_80164734(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (0x2D8))) = (u8) (*(u8 *)((s8 *)(arg0) + (5)));
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x1A8))) == 0) {
        (*(s16 *)((s8 *)(arg0) + (0x1A8))) = func_80074d64((*(s32 *)((s8 *)(arg0) + (0x28))), (*(s32 *)((s8 *)(arg0) + (0x30))));
    }
    ((s32 (*)(void *, s32, s32)) (ovl17_D_80167e8c)[(*(u8 *)((s8 *)(arg0) + (5))) - 1])(arg0, arg1, arg2);
}

void ovl17_801647c8(void *arg0) {
    ((s32 (*)()) (&ovl17_D_80167ed8)[(*(u8 *)((s8 *)(arg0) + (0x2BE)))])();
}

void ovl17_801647fc(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000300;
        if ((*(u8 *)((s8 *)(arg0) + (0x2D8))) != 1) {
            ovl17_8016703c(arg0, 0, 0);
        }
    case 1:
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + func_80089d54(arg0, arg1, arg2, 0x400));
        return;
    case 2:
        if ((*(u8 *)((s8 *)(arg0) + (5))) == 1 || (((*(u8 *)((s8 *)(arg0) + (0x26E))) / 3) & 0xFF) == 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01090000;
        } else {
            (*(s32 *)((s8 *)(arg0) + (4))) = (ovl17_D_80167ee8[func_80033604() & 7] << 0x10) + 0x01000000;
        }
        return;
    }
}

void ovl17_80164910(void *arg0, s32 arg1, s32 arg2) {
    void *temp_a0;

    temp_a0 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(temp_a0) + (0x1E))) != 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (((*(u8 *)((s8 *)(temp_a0) + (0x1B))) << 0x10) + ((*(u8 *)((s8 *)(temp_a0) + (0x1C))) << 8) + (*(u8 *)((s8 *)(temp_a0) + (0x1D))) + 0x01000000);
        if ((*(u8 *)((s8 *)(arg0) + (0x2D8))) != 1) {
            ovl17_8016703c(arg0, 0, 0);
        }
        ovl17_80162148(arg0, arg1, arg2);
        return;
    }
    ovl17_801647fc(arg0, arg1, arg2);
}

void ovl17_801649c0(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_a3;
    void *temp_s0;

    temp_s0 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(arg0) + (0x2D8))) != 1) {
        ovl17_8016703c(arg0, 1, 0);
    }
    if ((*(u8 *)((s8 *)(temp_s0) + (0x1E))) != 0) {
        temp_a3 = (*(u8 *)((s8 *)(temp_s0) + (0x1D)));
        (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (((*(u8 *)((s8 *)(temp_s0) + (0x1B))) << 0x10) + ((*(u8 *)((s8 *)(temp_s0) + (0x1C))) << 8) + temp_a3 + 0x01000000);
        ovl17_80162148(arg0, arg1, arg2, temp_a3);
        return;
    }
    (*(s8 *)((s8 *)(temp_s0) + (0x19))) = 1;
    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01040000;
}

void ovl17_80164a78(void *arg0) {
    ((s32 (*)()) (&ovl17_D_80167ef0)[(*(u8 *)((s8 *)(arg0) + (0x2BE)))])();
}

void ovl17_80164aac(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000300;
        ovl17_8016753c(arg0);
    case 1:
        (*(u8 *)((s8 *)(arg0) + (6))) += func_80089d54(arg0, arg1, arg2, 0x400);
        return;
    case 2:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01090000;
        return;
    }
}

void ovl17_80164b58(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_a3;
    void *temp_s0;

    temp_s0 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(temp_s0) + (0x1E))) != 0) {
        ovl17_8016753c();
        temp_a3 = (*(u8 *)((s8 *)(temp_s0) + (0x1D)));
        (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (((*(u8 *)((s8 *)(temp_s0) + (0x1B))) << 0x10) + ((*(u8 *)((s8 *)(temp_s0) + (0x1C))) << 8) + temp_a3 + 0x01000000);
        ovl17_80162148(arg0, arg1, arg2, temp_a3);
        return;
    }
    if (!((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 1)) {
        ((s32 (*)(void *, s32, s32)) (&ovl17_D_80167f00)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
        return;
    }
    ovl17_80164e1c(arg0, arg1, arg2);
}

s32 ovl17_80164c34(s32 arg0) {
    void *temp_v0;

    temp_v0 = (s8 *)arg0 + 0x2B4;
    (*(s8 *)((s8 *)(arg0) + (6))) = 1;
    (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0x28;
    (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x800;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000300;
    (*(s8 *)((s8 *)(temp_v0) + (0xB))) = 1;
    (*(s16 *)((s8 *)(temp_v0) + (2))) = 0;
    (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & 0xE3FFFFFF);
    (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
    ovl17_8016753c(arg0);
    return ovl17_80167688(arg0, 0x2004, (func_80033604() & 1) + 1);
}

s32 ovl17_80164ccc(s32 arg0, s32 arg1, s32 arg2) {
    s16 temp_a0;
    s32 var_a0;

    func_80032bd8(arg0, 0, (s32) (*(s16 *)((s8 *)(arg0) + (0x1F4))));
    (*(u16 *)((s8 *)(arg0) + (0x1E2))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1E2))) + 0x28);
    if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) != 0) {
        (*(u16 *)((s8 *)(arg0) + (0x68))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x68))) + 0x200);
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x1F4))) - 0x200);
    }
    temp_a0 = (*(s16 *)((s8 *)(arg0) + (0x25E)));
    if ((*(s32 *)((s8 *)(arg0) + (0x2C))) >= temp_a0) {
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) temp_a0;
        (*(s32 *)(arg0)) = (s32) (((*(s32 *)(arg0)) & 0xEFFFFFFF) | 0x0C000000);
        if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) == 0) {
            (*(s8 *)((s8 *)(arg0) + (6))) = 2;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x09000300;
        }
        var_a0 = 5;
        if ((*(s8 *)((s8 *)(arg0) + (0x2D6))) < 0) {
            var_a0 = 6;
        }
        func_80077d18(var_a0, arg0);
    }
    return func_80089d54(arg0, arg1, arg2, 0x400);
}

void ovl17_80164db8(void *arg0, s32 arg1, s32 arg2) {
    void *temp_s1;

    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
        (*(s8 *)((s8 *)(temp_s1) + (0xB))) = 0;
        (*(s8 *)((s8 *)(temp_s1) + (0xA))) = 0;
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x0C000000);
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
    }
}

void ovl17_80164e1c(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl17_80167688(arg0, 0x2004, (func_80033604() & 1) + 1);
    }
    ovl17_80164aac(arg0, arg1, arg2);
}

void ovl17_80164e88(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_a3;
    void *temp_s0;

    temp_s0 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(temp_s0) + (0x1E))) != 0) {
        ovl17_8016753c();
        temp_a3 = (*(u8 *)((s8 *)(temp_s0) + (0x1D)));
        (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (((*(u8 *)((s8 *)(temp_s0) + (0x1B))) << 0x10) + ((*(u8 *)((s8 *)(temp_s0) + (0x1C))) << 8) + temp_a3 + 0x01000000);
        ovl17_80162148(arg0, arg1, arg2, temp_a3);
        return;
    }
    if (!((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 1)) {
        ((s32 (*)(void *, s32, s32)) (&ovl17_D_80167f0c)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
        return;
    }
    ovl17_8016753c(arg0);
    ovl17_80167688(arg0, 0x2004, (func_80033604() & 1) + 1);
    (*(s8 *)((s8 *)(temp_s0) + (0x19))) = 1;
    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01040000;
}
