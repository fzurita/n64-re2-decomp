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

extern u32 mpeg_get_bits32();
extern void mpeg_flush_buffer32(void);
extern s32 mpeg_get_bits1();
s32 mpeg_get_hdr(void);
s32 mpeg_next_start_code(void);
void mpeg_sequence_header(void);
void mpeg_gop_header(void);
void mpeg_picture_header(void);
void mpeg_extension_and_user_data(void);
void mpeg_sequence_extension(void);
void mpeg_sequence_display_extension(void);
void mpeg_quant_matrix_extension(void);
void mpeg_sequence_scalable_extension(void);
void mpeg_picture_display_extension(void);
void mpeg_picture_coding_extension(void);
void mpeg_picture_spatial_scalable_extension(void);
void mpeg_picture_temporal_scalable_extension(void);
void mpeg_extra_bit_information(void);

s32 mpeg_get_headers(void) {
    extern s32 ovl02_D_80186c94;

    s32 temp_s1;

    *(s32 *)((s32)&ovl02_D_80186c94) = ((s32)&ovl02_D_80185824);
    temp_s1 = mpeg_get_hdr();
    if (*(s32 *)((s32)&ovl02_D_80185810) != 0) {
        *(s32 *)((s32)&ovl02_D_80186c94) = ((s32)&ovl02_D_8018625c);
        mpeg_get_hdr();
        *(s32 *)((s32)&ovl02_D_80186c94) = ((s32)&ovl02_D_80185824);
    }
    return temp_s1;
}

s32 mpeg_get_hdr(void) {
    u32 code;

    for (;;) {
        mpeg_next_start_code();
        code = mpeg_get_bits32();
        switch (code) {
        case 0x1B3:
            mpeg_sequence_header();
            break;
        case 0x1B8:
            mpeg_gop_header();
            break;
        case 0x100:
            mpeg_picture_header();
            return 1;
        case 0x1B7:
            return 0;
        default:
            break;
        }
    }
}

s32 mpeg_next_start_code(void) {
    extern s32 mpeg_show_bits();
    extern s32 mpeg_flush_buffer();
    extern s32 ovl02_D_80186c94;

    s32 temp_v0;
    s32 var_a0;

    var_a0 = (*(s32 *)((s8 *)(ovl02_D_80186c94) + (0x10)));
    var_a0 &= 7;
    do {
        mpeg_flush_buffer(var_a0);
        temp_v0 = mpeg_show_bits(0x18);
        var_a0 = 8;
    } while (temp_v0 != 1);
    return temp_v0;
}

void mpeg_sequence_header(void) {
    extern void mpeg_flush_buffer(s32);
    extern s32 mpeg_get_bits(s32);
    extern LayerData *ovl02_D_80186c94;

    s32 i;

    ovl02_D_80185744 = mpeg_get_bits(12);
    ovl02_D_80185748 = mpeg_get_bits(12);
    mpeg_get_bits(4);
    mpeg_get_bits(4);
    mpeg_get_bits(18);
    mpeg_flush_buffer(1);
    mpeg_get_bits(10);
    mpeg_get_bits(1);
    if (mpeg_get_bits(1)) {
        for (i = 0; i < 64; i++) {
            ovl02_D_80186c94->intra_quantizer_matrix[ovl02_D_801854a0[i]] = mpeg_get_bits(8);
        }
    } else {
        for (i = 0; i < 64; i++) {
            ovl02_D_80186c94->intra_quantizer_matrix[i] = ovl02_D_80185520[i];
        }
    }
    if (mpeg_get_bits(1)) {
        for (i = 0; i < 64; i++) {
            ovl02_D_80186c94->non_intra_quantizer_matrix[ovl02_D_801854a0[i]] = mpeg_get_bits(8);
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
    mpeg_extension_and_user_data();
}

void mpeg_gop_header(void) {
    extern s32 mpeg_flush_buffer();
    extern s32 mpeg_get_bits();

    mpeg_get_bits(1);
    mpeg_get_bits(5);
    mpeg_get_bits(6);
    mpeg_flush_buffer(1);
    mpeg_get_bits(6);
    mpeg_get_bits(6);
    mpeg_get_bits(1);
    mpeg_get_bits(1);
    mpeg_extension_and_user_data();
}

void mpeg_picture_header(void) {
    extern s32 mpeg_get_bits();
    extern s32 ovl02_D_80186c94;

    (*(s32 *)((s8 *)(*(void **)((s32)&ovl02_D_80186c94)) + (0x42C))) = 0;
    mpeg_get_bits(0xA);
    *(s32 *)((s32)&ovl02_D_8018576c) = mpeg_get_bits(3);
    mpeg_get_bits(0x10);
    if ((u32) (*(s32 *)((s32)&ovl02_D_8018576c) - 2) < 2U) {
        *(s32 *)((s32)&ovl02_D_80185778) = mpeg_get_bits(1);
        *(s32 *)((s32)&ovl02_D_80185770) = mpeg_get_bits(3) - 1;
    }
    if (*(s32 *)((s32)&ovl02_D_8018576c) == 3) {
        *(s32 *)((s32)&ovl02_D_8018577c) = mpeg_get_bits(1);
        *(s32 *)((s32)&ovl02_D_80185774) = mpeg_get_bits(3) - 1;
    }
    mpeg_extra_bit_information();
    mpeg_extension_and_user_data();
}

void *mpeg_slice_header(void) {
    extern s32 mpeg_flush_buffer();
    extern void *mpeg_get_bits();
    extern S_80186c94 *ovl02_D_80186c94;

    s32 temp_a0;
    void *var_s1;

    if (ovl02_D_80186c94->f41C != 0) {
        var_s1 = NULL;
        if (ovl02_D_80185748 >= 0xAF1) {
            var_s1 = mpeg_get_bits(3);
        }
    } else {
        var_s1 = NULL;
    }
    if (ovl02_D_80186c94->f420 == 1) {
        ovl02_D_80186c94->f430 = mpeg_get_bits(7);
    }
    temp_a0 = (s32) mpeg_get_bits(5);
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
    if (mpeg_get_bits(1) != NULL) {
        mpeg_get_bits(1);
        mpeg_flush_buffer(7);
        mpeg_extra_bit_information();
    }
    return var_s1;
}

void mpeg_extension_and_user_data(void) {
    extern u32 mpeg_show_bits(s32);
    extern u32 mpeg_get_bits(s32);

    u32 code;
    s32 ext_ID;

    mpeg_next_start_code();
    while ((code = mpeg_show_bits(32)) == 0x1B5 || code == 0x1B2) {
        if (code == 0x1B5) {
            mpeg_flush_buffer32();
            ext_ID = mpeg_get_bits(4);
            switch (ext_ID) {
            case 1:
                mpeg_sequence_extension();
                break;
            case 2:
                mpeg_sequence_display_extension();
                break;
            case 3:
                mpeg_quant_matrix_extension();
                break;
            case 5:
                mpeg_sequence_scalable_extension();
                break;
            case 7:
                mpeg_picture_display_extension();
                break;
            case 8:
                mpeg_picture_coding_extension();
                break;
            case 9:
                mpeg_picture_spatial_scalable_extension();
                break;
            case 10:
                mpeg_picture_temporal_scalable_extension();
                break;
            default:
                break;
            }
        } else {
            mpeg_flush_buffer32();
        }
        mpeg_next_start_code();
    }
}

void mpeg_sequence_extension(void) {
    extern s32 mpeg_flush_buffer();
    extern s32 mpeg_get_bits();
    extern s32 ovl02_D_80186c94;

    s32 temp_s0;
    s32 temp_s1;
    void *temp_v1;

    temp_v1 = *(void **)((s32)&ovl02_D_80186c94);
    (*(s32 *)((s8 *)(temp_v1) + (0x41C))) = 1;
    (*(s32 *)((s8 *)(temp_v1) + (0x420))) = 0;
    mpeg_get_bits(8);
    *(s32 *)((s32)&ovl02_D_80185788) = mpeg_get_bits(1);
    *(s32 *)((s32)&ovl02_D_8018575c) = mpeg_get_bits(2);
    temp_s0 = mpeg_get_bits(2);
    temp_s1 = mpeg_get_bits(2);
    mpeg_get_bits(0xC);
    mpeg_flush_buffer(1);
    mpeg_get_bits(8);
    mpeg_get_bits(1);
    mpeg_get_bits(2);
    mpeg_get_bits(5);
    *(s32 *)((s32)&ovl02_D_80185744) = (temp_s0 << 0xC) | (*(s32 *)((s32)&ovl02_D_80185744) & 0xFFF);
    *(s32 *)((s32)&ovl02_D_80185748) = (temp_s1 << 0xC) | (*(s32 *)((s32)&ovl02_D_80185748) & 0xFFF);
}

void mpeg_sequence_display_extension(void) {
    extern s32 mpeg_flush_buffer();
    extern s32 mpeg_get_bits();

    mpeg_get_bits(3);
    if (mpeg_get_bits(1) != 0) {
        mpeg_get_bits(8);
        mpeg_get_bits(8);
        *(s32 *)((s32)&ovl02_D_80185818) = mpeg_get_bits(8);
    }
    mpeg_get_bits(0xE);
    mpeg_flush_buffer(1);
    mpeg_get_bits(0xE);
}

void mpeg_quant_matrix_extension(void) {
    extern s32 mpeg_get_bits(s32);
    extern LayerData_u10 *ovl02_D_80186c94;

    s32 i;

    if (mpeg_get_bits(1)) {
        for (i = 0; i < 64; i++) {
            ovl02_D_80186c94->chroma_intra[ovl02_D_801854a0[i]] =
                ovl02_D_80186c94->intra[ovl02_D_801854a0[i]] = mpeg_get_bits(8);
        }
    }
    if (mpeg_get_bits(1)) {
        for (i = 0; i < 64; i++) {
            ovl02_D_80186c94->chroma_non_intra[ovl02_D_801854a0[i]] =
                ovl02_D_80186c94->non_intra[ovl02_D_801854a0[i]] = mpeg_get_bits(8);
        }
    }
    if (mpeg_get_bits(1)) {
        for (i = 0; i < 64; i++) {
            ovl02_D_80186c94->chroma_intra[ovl02_D_801854a0[i]] = mpeg_get_bits(8);
        }
    }
    if (mpeg_get_bits(1)) {
        for (i = 0; i < 64; i++) {
            ovl02_D_80186c94->chroma_non_intra[ovl02_D_801854a0[i]] = mpeg_get_bits(8);
        }
    }
}

void mpeg_sequence_scalable_extension(void) {
    extern s32 mpeg_flush_buffer();
    extern s32 mpeg_get_bits();
    extern s32 ovl02_D_80186c94;

    (*(s32 *)((s8 *)(*(void **)((s32)&ovl02_D_80186c94)) + (0x420))) = (s32) (mpeg_get_bits(2) + 1);
    mpeg_get_bits(4);
    if ((*(s32 *)((s8 *)(*(void **)((s32)&ovl02_D_80186c94)) + (0x420))) == 2) {
        *(s32 *)((s32)&ovl02_D_801857c4) = mpeg_get_bits(0xE);
        mpeg_flush_buffer(1);
        *(s32 *)((s32)&ovl02_D_801857c8) = mpeg_get_bits(0xE);
        *(s32 *)((s32)&ovl02_D_801857cc) = mpeg_get_bits(5);
        *(s32 *)((s32)&ovl02_D_801857d0) = mpeg_get_bits(5);
        *(s32 *)((s32)&ovl02_D_801857d4) = mpeg_get_bits(5);
        *(s32 *)((s32)&ovl02_D_801857d8) = mpeg_get_bits(5);
    }
}

void mpeg_picture_display_extension(void) {
    extern s32 mpeg_flush_buffer();
    extern s32 mpeg_get_bits();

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
        sp10[i] = mpeg_get_bits(0x10);
        mpeg_flush_buffer(1);
        sp18[i] = mpeg_get_bits(0x10);
        mpeg_flush_buffer(1);
    }
}

void mpeg_picture_coding_extension(void) {
    extern s32 mpeg_get_bits();
    extern s32 ovl02_D_80186c94;

    *(s32 *)((s32)&ovl02_D_8018578c) = mpeg_get_bits(4) - 1;
    *(s32 *)((s32)&ovl02_D_80185790) = mpeg_get_bits(4) - 1;
    *(s32 *)((s32)&ovl02_D_80185794) = mpeg_get_bits(4) - 1;
    *(s32 *)((s32)&ovl02_D_80185798) = mpeg_get_bits(4) - 1;
    *(s32 *)((s32)&ovl02_D_8018579c) = mpeg_get_bits(2);
    *(s32 *)((s32)&ovl02_D_801857a0) = mpeg_get_bits(2);
    *(s32 *)((s32)&ovl02_D_801857a4) = mpeg_get_bits(1);
    *(s32 *)((s32)&ovl02_D_801857a8) = mpeg_get_bits(1);
    *(s32 *)((s32)&ovl02_D_801857ac) = mpeg_get_bits(1);
    (*(s32 *)((s8 *)(*(void **)((s32)&ovl02_D_80186c94)) + (0x424))) = mpeg_get_bits(1);
    *(s32 *)((s32)&ovl02_D_801857b0) = mpeg_get_bits(1);
    (*(s32 *)((s8 *)(*(void **)((s32)&ovl02_D_80186c94)) + (0x428))) = mpeg_get_bits(1);
    *(s32 *)((s32)&ovl02_D_801857b4) = mpeg_get_bits(1);
    mpeg_get_bits(1);
    *(s32 *)((s32)&ovl02_D_801857b8) = mpeg_get_bits(1);
    if (mpeg_get_bits(1) != 0) {
        mpeg_get_bits(1);
        mpeg_get_bits(3);
        mpeg_get_bits(1);
        mpeg_get_bits(7);
        mpeg_get_bits(8);
    }
}

void mpeg_picture_spatial_scalable_extension(void) {
    extern s32 mpeg_flush_buffer();
    extern s32 mpeg_get_bits();
    extern s32 ovl02_D_80186c94;

    s32 *p;

    (*(s32 *)((s8 *)(ovl02_D_80186c94) + (0x42C))) = 1;
    ovl02_D_801857dc = mpeg_get_bits(0xA);
    mpeg_flush_buffer(1);
    p = &ovl02_D_801857e0;
    *p = mpeg_get_bits(0xF);
    if (*p >= 0x4000) {
        *p -= 0x8000;
    }
    mpeg_flush_buffer(1);
    p = &ovl02_D_801857e4;
    *p = mpeg_get_bits(0xF);
    if (*p >= 0x4000) {
        *p -= 0x8000;
    }
    ovl02_D_801857c0 = mpeg_get_bits(2);
    ovl02_D_801857e8 = mpeg_get_bits(1);
    ovl02_D_801857ec = mpeg_get_bits(1);
}

void mpeg_picture_temporal_scalable_extension(void) {

}

void mpeg_extra_bit_information(void) {
    extern s32 mpeg_flush_buffer();

    do {
        if (mpeg_get_bits1() == 0) {
            break;
        }
        mpeg_flush_buffer(8);
    } while (1);
}
