/* Merged Pure-C TU: ovl02/ovl02_mod_05 (17 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad0[0x1C];
    s32 intra_quantizer_matrix[64];
    s32 non_intra_quantizer_matrix[64];
    s32 chroma_intra_quantizer_matrix[64];
    s32 chroma_non_intra_quantizer_matrix[64];
} LayerData;
typedef struct {
    u8 pad[0x41C];
    s32 f41C;
    s32 f420;
    s32 f424;
    u8 pad2[8];
    void *f430;
    s32 f434;
} S_80186c94;
typedef struct {
    u8 pad[0x1C];
    s32 intra[64];
    s32 non_intra[64];
    s32 chroma_intra[64];
    s32 chroma_non_intra[64];
} LayerData_u10;

extern s32 ovl02_D_80185810;
extern s32 ovl02_D_80185824;
extern s32 ovl02_D_8018625c;
extern s32 ovl02_D_80185744;
extern s32 ovl02_D_80185748;
extern u8 ovl02_D_801854a0[];
extern u8 ovl02_D_80185520[];
extern s32 ovl02_D_8018576c;
extern s32 ovl02_D_80185770;
extern s32 ovl02_D_80185774;
extern s32 ovl02_D_80185778;
extern s32 ovl02_D_8018577c;
extern u8 ovl02_D_80185560[];
extern s32 ovl02_D_8018575c;
extern s32 ovl02_D_80185788;
extern s32 ovl02_D_80185818;
extern s32 ovl02_D_801857c4;
extern s32 ovl02_D_801857c8;
extern s32 ovl02_D_801857cc;
extern s32 ovl02_D_801857d0;
extern s32 ovl02_D_801857d4;
extern s32 ovl02_D_801857d8;
extern s32 ovl02_D_801857a0;
extern s32 ovl02_D_801857b4;
extern s32 ovl02_D_8018578c;
extern s32 ovl02_D_80185790;
extern s32 ovl02_D_80185794;
extern s32 ovl02_D_80185798;
extern s32 ovl02_D_8018579c;
extern s32 ovl02_D_801857a4;
extern s32 ovl02_D_801857a8;
extern s32 ovl02_D_801857ac;
extern s32 ovl02_D_801857b0;
extern s32 ovl02_D_801857b8;
extern s32 ovl02_D_801857c0;
extern s32 ovl02_D_801857dc;
extern s32 ovl02_D_801857e0;
extern s32 ovl02_D_801857e4;
extern s32 ovl02_D_801857e8;
extern s32 ovl02_D_801857ec;

extern u32 ovl02_8017befc();
extern void ovl02_8017bd8c(void);
extern s32 ovl02_8017bbcc();
s32 ovl02_8017d158(void);
s32 ovl02_8017d214(void);
void ovl02_8017d25c(void);
void ovl02_8017d404(void);
void ovl02_8017d460(void);
void ovl02_8017d61c(void);
void ovl02_8017d744(void);
void ovl02_8017d81c(void);
void ovl02_8017d880(void);
void ovl02_8017d9e4(void);
void ovl02_8017da9c(void);
void ovl02_8017db54(void);
void ovl02_8017dca4(void);
void ovl02_8017dd70(void);
void ovl02_8017dd78(void);

s32 ovl02_8017d0f0(void) {
    extern s32 ovl02_D_80186c94;

    s32 temp_s1;

    *(s32 *)((s32)&ovl02_D_80186c94) = ((s32)&ovl02_D_80185824);
    temp_s1 = ovl02_8017d158();
    if (*(s32 *)((s32)&ovl02_D_80185810) != 0) {
        *(s32 *)((s32)&ovl02_D_80186c94) = ((s32)&ovl02_D_8018625c);
        ovl02_8017d158();
        *(s32 *)((s32)&ovl02_D_80186c94) = ((s32)&ovl02_D_80185824);
    }
    return temp_s1;
}

s32 ovl02_8017d158(void) {
    u32 code;

    for (;;) {
        ovl02_8017d214();
        code = ovl02_8017befc();
        switch (code) {
        case 0x1B3:
            ovl02_8017d25c();
            break;
        case 0x1B8:
            ovl02_8017d404();
            break;
        case 0x100:
            ovl02_8017d460();
            return 1;
        case 0x1B7:
            return 0;
        default:
            break;
        }
    }
}

s32 ovl02_8017d214(void) {
    extern s32 ovl02_8017bbb0();
    extern s32 ovl02_8017bbe8();
    extern s32 ovl02_D_80186c94;

    s32 temp_v0;
    s32 var_a0;

    var_a0 = (*(s32 *)((s8 *)(ovl02_D_80186c94) + (0x10)));
    var_a0 &= 7;
    do {
        ovl02_8017bbe8(var_a0);
        temp_v0 = ovl02_8017bbb0(0x18);
        var_a0 = 8;
    } while (temp_v0 != 1);
    return temp_v0;
}

void ovl02_8017d25c(void) {
    extern void ovl02_8017bbe8(s32);
    extern s32 ovl02_8017bec8(s32);
    extern LayerData *ovl02_D_80186c94;

    s32 i;

    ovl02_D_80185744 = ovl02_8017bec8(12);
    ovl02_D_80185748 = ovl02_8017bec8(12);
    ovl02_8017bec8(4);
    ovl02_8017bec8(4);
    ovl02_8017bec8(18);
    ovl02_8017bbe8(1);
    ovl02_8017bec8(10);
    ovl02_8017bec8(1);
    if (ovl02_8017bec8(1)) {
        for (i = 0; i < 64; i++) {
            ovl02_D_80186c94->intra_quantizer_matrix[ovl02_D_801854a0[i]] = ovl02_8017bec8(8);
        }
    } else {
        for (i = 0; i < 64; i++) {
            ovl02_D_80186c94->intra_quantizer_matrix[i] = ovl02_D_80185520[i];
        }
    }
    if (ovl02_8017bec8(1)) {
        for (i = 0; i < 64; i++) {
            ovl02_D_80186c94->non_intra_quantizer_matrix[ovl02_D_801854a0[i]] = ovl02_8017bec8(8);
        }
    } else {
        for (i = 0; i < 64; i++) {
            ovl02_D_80186c94->non_intra_quantizer_matrix[i] = 16;
        }
    }
    for (i = 0; i < 64; i++) {
        ovl02_D_80186c94->chroma_intra_quantizer_matrix[i] = ovl02_D_80186c94->intra_quantizer_matrix[i];
        ovl02_D_80186c94->chroma_non_intra_quantizer_matrix[i] = ovl02_D_80186c94->non_intra_quantizer_matrix[i];
    }
    ovl02_8017d61c();
}

void ovl02_8017d404(void) {
    extern s32 ovl02_8017bbe8();
    extern s32 ovl02_8017bec8();

    ovl02_8017bec8(1);
    ovl02_8017bec8(5);
    ovl02_8017bec8(6);
    ovl02_8017bbe8(1);
    ovl02_8017bec8(6);
    ovl02_8017bec8(6);
    ovl02_8017bec8(1);
    ovl02_8017bec8(1);
    ovl02_8017d61c();
}

void ovl02_8017d460(void) {
    extern s32 ovl02_8017bec8();
    extern s32 ovl02_D_80186c94;

    (*(s32 *)((s8 *)(*(void **)((s32)&ovl02_D_80186c94)) + (0x42C))) = 0;
    ovl02_8017bec8(0xA);
    *(s32 *)((s32)&ovl02_D_8018576c) = ovl02_8017bec8(3);
    ovl02_8017bec8(0x10);
    if ((u32) (*(s32 *)((s32)&ovl02_D_8018576c) - 2) < 2U) {
        *(s32 *)((s32)&ovl02_D_80185778) = ovl02_8017bec8(1);
        *(s32 *)((s32)&ovl02_D_80185770) = ovl02_8017bec8(3) - 1;
    }
    if (*(s32 *)((s32)&ovl02_D_8018576c) == 3) {
        *(s32 *)((s32)&ovl02_D_8018577c) = ovl02_8017bec8(1);
        *(s32 *)((s32)&ovl02_D_80185774) = ovl02_8017bec8(3) - 1;
    }
    ovl02_8017dd78();
    ovl02_8017d61c();
}

void *ovl02_8017d524(void) {
    extern s32 ovl02_8017bbe8();
    extern void *ovl02_8017bec8();
    extern S_80186c94 *ovl02_D_80186c94;

    s32 temp_a0;
    void *var_s1;

    if (ovl02_D_80186c94->f41C != 0) {
        var_s1 = NULL;
        if (ovl02_D_80185748 >= 0xAF1) {
            var_s1 = ovl02_8017bec8(3);
        }
    } else {
        var_s1 = NULL;
    }
    if (ovl02_D_80186c94->f420 == 1) {
        ovl02_D_80186c94->f430 = ovl02_8017bec8(7);
    }
    temp_a0 = (s32) ovl02_8017bec8(5);
    {
        S_80186c94 *p = ovl02_D_80186c94;
        s32 v;
        if (p->f41C != 0) {
            if (p->f424 != 0) {
                v = ovl02_D_80185560[temp_a0];
            } else {
                v = temp_a0 * 2;
            }
        } else {
            v = temp_a0;
        }
        p->f434 = v;
    }
    if (ovl02_8017bec8(1) != NULL) {
        ovl02_8017bec8(1);
        ovl02_8017bbe8(7);
        ovl02_8017dd78();
    }
    return var_s1;
}

void ovl02_8017d61c(void) {
    extern u32 ovl02_8017bbb0(s32);
    extern u32 ovl02_8017bec8(s32);

    u32 code;
    s32 ext_ID;

    ovl02_8017d214();
    while ((code = ovl02_8017bbb0(32)) == 0x1B5 || code == 0x1B2) {
        if (code == 0x1B5) {
            ovl02_8017bd8c();
            ext_ID = ovl02_8017bec8(4);
            switch (ext_ID) {
            case 1:
                ovl02_8017d744();
                break;
            case 2:
                ovl02_8017d81c();
                break;
            case 3:
                ovl02_8017d880();
                break;
            case 5:
                ovl02_8017d9e4();
                break;
            case 7:
                ovl02_8017da9c();
                break;
            case 8:
                ovl02_8017db54();
                break;
            case 9:
                ovl02_8017dca4();
                break;
            case 10:
                ovl02_8017dd70();
                break;
            default:
                break;
            }
        } else {
            ovl02_8017bd8c();
        }
        ovl02_8017d214();
    }
}

void ovl02_8017d744(void) {
    extern s32 ovl02_8017bbe8();
    extern s32 ovl02_8017bec8();
    extern s32 ovl02_D_80186c94;

    s32 temp_s0;
    s32 temp_s1;
    void *temp_v1;

    temp_v1 = *(void **)((s32)&ovl02_D_80186c94);
    (*(s32 *)((s8 *)(temp_v1) + (0x41C))) = 1;
    (*(s32 *)((s8 *)(temp_v1) + (0x420))) = 0;
    ovl02_8017bec8(8);
    *(s32 *)((s32)&ovl02_D_80185788) = ovl02_8017bec8(1);
    *(s32 *)((s32)&ovl02_D_8018575c) = ovl02_8017bec8(2);
    temp_s0 = ovl02_8017bec8(2);
    temp_s1 = ovl02_8017bec8(2);
    ovl02_8017bec8(0xC);
    ovl02_8017bbe8(1);
    ovl02_8017bec8(8);
    ovl02_8017bec8(1);
    ovl02_8017bec8(2);
    ovl02_8017bec8(5);
    *(s32 *)((s32)&ovl02_D_80185744) = (temp_s0 << 0xC) | (*(s32 *)((s32)&ovl02_D_80185744) & 0xFFF);
    *(s32 *)((s32)&ovl02_D_80185748) = (temp_s1 << 0xC) | (*(s32 *)((s32)&ovl02_D_80185748) & 0xFFF);
}

void ovl02_8017d81c(void) {
    extern s32 ovl02_8017bbe8();
    extern s32 ovl02_8017bec8();

    ovl02_8017bec8(3);
    if (ovl02_8017bec8(1) != 0) {
        ovl02_8017bec8(8);
        ovl02_8017bec8(8);
        *(s32 *)((s32)&ovl02_D_80185818) = ovl02_8017bec8(8);
    }
    ovl02_8017bec8(0xE);
    ovl02_8017bbe8(1);
    ovl02_8017bec8(0xE);
}

void ovl02_8017d880(void) {
    extern s32 ovl02_8017bec8(s32);
    extern LayerData_u10 *ovl02_D_80186c94;

    s32 i;

    if (ovl02_8017bec8(1)) {
        for (i = 0; i < 64; i++) {
            ovl02_D_80186c94->chroma_intra[ovl02_D_801854a0[i]] =
                ovl02_D_80186c94->intra[ovl02_D_801854a0[i]] = ovl02_8017bec8(8);
        }
    }
    if (ovl02_8017bec8(1)) {
        for (i = 0; i < 64; i++) {
            ovl02_D_80186c94->chroma_non_intra[ovl02_D_801854a0[i]] =
                ovl02_D_80186c94->non_intra[ovl02_D_801854a0[i]] = ovl02_8017bec8(8);
        }
    }
    if (ovl02_8017bec8(1)) {
        for (i = 0; i < 64; i++) {
            ovl02_D_80186c94->chroma_intra[ovl02_D_801854a0[i]] = ovl02_8017bec8(8);
        }
    }
    if (ovl02_8017bec8(1)) {
        for (i = 0; i < 64; i++) {
            ovl02_D_80186c94->chroma_non_intra[ovl02_D_801854a0[i]] = ovl02_8017bec8(8);
        }
    }
}

void ovl02_8017d9e4(void) {
    extern s32 ovl02_8017bbe8();
    extern s32 ovl02_8017bec8();
    extern s32 ovl02_D_80186c94;

    (*(s32 *)((s8 *)(*(void **)((s32)&ovl02_D_80186c94)) + (0x420))) = (s32) (ovl02_8017bec8(2) + 1);
    ovl02_8017bec8(4);
    if ((*(s32 *)((s8 *)(*(void **)((s32)&ovl02_D_80186c94)) + (0x420))) == 2) {
        *(s32 *)((s32)&ovl02_D_801857c4) = ovl02_8017bec8(0xE);
        ovl02_8017bbe8(1);
        *(s32 *)((s32)&ovl02_D_801857c8) = ovl02_8017bec8(0xE);
        *(s32 *)((s32)&ovl02_D_801857cc) = ovl02_8017bec8(5);
        *(s32 *)((s32)&ovl02_D_801857d0) = ovl02_8017bec8(5);
        *(s32 *)((s32)&ovl02_D_801857d4) = ovl02_8017bec8(5);
        *(s32 *)((s32)&ovl02_D_801857d8) = ovl02_8017bec8(5);
    }
}

void ovl02_8017da9c(void) {
    extern s32 ovl02_8017bbe8();
    extern s32 ovl02_8017bec8();

    s16 sp10[4];
    s16 sp18[4];
    s32 i;
    s32 n;

    if ((ovl02_D_80185788 != 0) || (ovl02_D_801857a0 != 3)) {
        n = 1;
    } else {
        n = 2;
        if (ovl02_D_801857b4 != 0) {
            n = 3;
        }
    }
    for (i = 0; i < n; i++) {
        sp10[i] = ovl02_8017bec8(0x10);
        ovl02_8017bbe8(1);
        sp18[i] = ovl02_8017bec8(0x10);
        ovl02_8017bbe8(1);
    }
}

void ovl02_8017db54(void) {
    extern s32 ovl02_8017bec8();
    extern s32 ovl02_D_80186c94;

    *(s32 *)((s32)&ovl02_D_8018578c) = ovl02_8017bec8(4) - 1;
    *(s32 *)((s32)&ovl02_D_80185790) = ovl02_8017bec8(4) - 1;
    *(s32 *)((s32)&ovl02_D_80185794) = ovl02_8017bec8(4) - 1;
    *(s32 *)((s32)&ovl02_D_80185798) = ovl02_8017bec8(4) - 1;
    *(s32 *)((s32)&ovl02_D_8018579c) = ovl02_8017bec8(2);
    *(s32 *)((s32)&ovl02_D_801857a0) = ovl02_8017bec8(2);
    *(s32 *)((s32)&ovl02_D_801857a4) = ovl02_8017bec8(1);
    *(s32 *)((s32)&ovl02_D_801857a8) = ovl02_8017bec8(1);
    *(s32 *)((s32)&ovl02_D_801857ac) = ovl02_8017bec8(1);
    (*(s32 *)((s8 *)(*(void **)((s32)&ovl02_D_80186c94)) + (0x424))) = ovl02_8017bec8(1);
    *(s32 *)((s32)&ovl02_D_801857b0) = ovl02_8017bec8(1);
    (*(s32 *)((s8 *)(*(void **)((s32)&ovl02_D_80186c94)) + (0x428))) = ovl02_8017bec8(1);
    *(s32 *)((s32)&ovl02_D_801857b4) = ovl02_8017bec8(1);
    ovl02_8017bec8(1);
    *(s32 *)((s32)&ovl02_D_801857b8) = ovl02_8017bec8(1);
    if (ovl02_8017bec8(1) != 0) {
        ovl02_8017bec8(1);
        ovl02_8017bec8(3);
        ovl02_8017bec8(1);
        ovl02_8017bec8(7);
        ovl02_8017bec8(8);
    }
}

void ovl02_8017dca4(void) {
    extern s32 ovl02_8017bbe8();
    extern s32 ovl02_8017bec8();
    extern s32 ovl02_D_80186c94;

    s32 *p;

    (*(s32 *)((s8 *)(ovl02_D_80186c94) + (0x42C))) = 1;
    ovl02_D_801857dc = ovl02_8017bec8(0xA);
    ovl02_8017bbe8(1);
    p = &ovl02_D_801857e0;
    *p = ovl02_8017bec8(0xF);
    if (*p >= 0x4000) {
        *p -= 0x8000;
    }
    ovl02_8017bbe8(1);
    p = &ovl02_D_801857e4;
    *p = ovl02_8017bec8(0xF);
    if (*p >= 0x4000) {
        *p -= 0x8000;
    }
    ovl02_D_801857c0 = ovl02_8017bec8(2);
    ovl02_D_801857e8 = ovl02_8017bec8(1);
    ovl02_D_801857ec = ovl02_8017bec8(1);
}

void ovl02_8017dd70(void) {

}

void ovl02_8017dd78(void) {
    extern s32 ovl02_8017bbe8();

    do {
        if (ovl02_8017bbcc() == 0) {
            break;
        }
        ovl02_8017bbe8(8);
    } while (1);
}
