/* Merged Pure-C TU: ovl26/ovl26_mod_09 (11 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

extern s32 ovl26_D_80167390;
extern s32 ovl26_D_8016739c;

extern s32 func_80033604();
extern s32 ovl26_801656c0();
extern s32 ovl26_80165770();
extern s32 ovl26_80165980();
extern s32 ovl26_80166b98();
extern s32 func_80040bb4();
extern f32 func_80077adc();
extern s32 func_80089d54();
extern s32 ovl26_80166ea0();
extern s32 func_80052bd0();
extern s32 func_80052c6c();
extern s32 func_80052d10();
extern s32 func_80032b5c();
extern s32 func_800334c8();
extern s32 func_8003331c();
extern s32 ovl26_801664ec();

void ovl26_80165d88(void *arg0) {
    if (*(u8 *)((u8 *)arg0 + 6) == 0) {
        ovl26_80165980();
        *(s8 *)((u8 *)arg0 + 0x2C1) = 0x46;
        *(s8 *)((u8 *)arg0 + 0x2C3) = 3;
        if (func_80033604() & 1) {
            ovl26_80165770(arg0, 0xE, 0x14);
            ovl26_80166b98(arg0, 0xE, 0);
        } else {
            ovl26_80165770(arg0, 0x14, 0x1A);
            ovl26_80166b98(arg0, 0x14, 0);
        }
    } else {
        ovl26_801656c0(arg0);
    }
}

void ovl26_80165e20(void) {

}

void ovl26_80165e28(void *arg0) {
    ((s32 (*)()) (&ovl26_D_80167390)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl26_80165e5c(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_a2;
    s8 temp_a2;
    void *temp_s1;

    temp_s1 = (*(s32 **)((s8 *)(arg0) + (0x250)));
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x3F00;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 1);
        temp_v0 = (*(s32 *)((s8 *)(arg0) + (0x28))) - (*(s32 *)((s8 *)(temp_s1) + (0x28)));
        temp_v0_2 = (*(s32 *)((s8 *)(arg0) + (0x30))) - (*(s32 *)((s8 *)(temp_s1) + (0x30)));
        (*(u16 *)((s8 *)(arg0) + (0x1F6))) = (u16) (func_80040bb4((temp_v0 * temp_v0) + (temp_v0_2 * temp_v0_2)) - 0x5BF);
        (*(s8 *)((s8 *)(arg0) + (0x206))) = 7;
        func_80077adc(0x04010001, (unsigned char *)(arg0) + 0x28);
    }
    temp_a2 = (*(s8 *)((s8 *)(arg0) + (0x206)));
    if (temp_a2 != 0) {
        var_a2 = temp_a2 * ((s32) ((*(u16 *)((s8 *)(arg0) + (0x1F6))) << 0x10) >> 0x13);
        (*(s8 *)((s8 *)(arg0) + (0x206))) = (s8) ((u8) (*(s8 *)((s8 *)(arg0) + (0x206))) - 1);
    } else {
        var_a2 = 0;
    }
    ovl26_80166ea0(arg0, temp_s1, var_a2 + 0x5BF);
    if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 1;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
}

void ovl26_80165f7c(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_s1;
    s32 var_v1;
    s8 temp_a0;
    u8 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    temp_s1 = (*(s32 *)((s8 *)(arg0) + (0x250)));
    switch (temp_v1) {
    case 1:
        break;
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01001F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x206))) = 0x1F;
        func_80052c6c(0x14, 0x78, 0);
        func_80052d10(0x1E, 0x78, 0x28, 0x14);
        break;
    case 2:
        if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
            (*(u8 *)((s8 *)(arg0) + (0x207))) = 1U;
        }
        temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x207))) - 1;
        (*(u8 *)((s8 *)(arg0) + (0x207))) = temp_v0;
        if ((temp_v0 << 0x18) == 0) {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
            func_80077adc(0x04020001, (unsigned char *)(arg0) + 0x28);
            ovl26_80166b98(arg0, 0, 8);
            func_80052bd0(0xA, 0);
            func_80052c6c(6, 0xFA, 2);
            func_80052c6c(0x14, 0x78, 8);
            func_80052d10(0x14, 0x78, 0x28, 0x1C);
        }
        break;
    }
    temp_a0 = (*(s8 *)((s8 *)(arg0) + (0x206)));
    if (temp_a0 != 0) {
        (*(s8 *)((s8 *)(arg0) + (0x206))) = (s8) ((u8) (*(s8 *)((s8 *)(arg0) + (0x206))) - 1);
        var_v1 = (temp_a0 * 0x11C) / 31;
    } else {
        var_v1 = 0;
    }
    ovl26_80166ea0(arg0, temp_s1, var_v1 + 0x4A3);
    if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
        (*(s8 *)((s8 *)(arg0) + (0x1EA))) = 0x1F;
    }
}

void ovl26_80166144(void *arg0, s32 arg1, s32 arg2) {
    u16 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04001F00;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x40);
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x4A3U;
        return;
    }
    func_800334c8(arg0, arg1, arg2, 0);
    if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & ~0x42);
    }
    func_80032b5c(arg0, 0x800);
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) + (*(u16 *)((s8 *)(arg0) + (0x1E0)));
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((s16) temp_v0 >= 0x73A) {
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & ~0x42);
    }
}

void ovl26_8016624c(void *arg0) {
    ((s32 (*)()) (&ovl26_D_8016739c)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

s32 ovl26_80166280(s32 arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x03003F00;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 1);
    }
    return func_80089d54(arg0, arg1, arg2, 0x40);
}

void ovl26_801662d0(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_s1;

    temp_s1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_s1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x3F00;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 1);
    case 1:
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + 0x800);
        func_8003331c(arg0, arg1, arg2, 0);
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) - 0x800);
        if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01003F00;
            return;
        }
        return;
    case 2:
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + 0x800);
        func_8003331c(arg0, arg1, arg2, 0);
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) - 0x800);
        if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
            (*(u8 *)((s8 *)(arg0) + (5))) = 2;
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        }
        break;
    }
}

void ovl26_80166408(s32 arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02003F00;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 8);
    case 1:
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + 0x800);
        func_8003331c(arg0, arg1, arg2, 0);
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) - 0x800);
        (*(u8 *)((s8 *)(arg0) + (5))) = (u8) ((*(u8 *)((s8 *)(arg0) + (5))) + func_80089d54(arg0, arg1, arg2, 0x40));
        break;
    case 2:
        break;
    }
}

void ovl26_801664c4(void *arg0) {
    (*(s16 *)((s8 *)(arg0) + (0x2D4))) = 0;
    (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x42);
    ovl26_801664ec();
}
