/* Merged Pure-C TU: ovl02/ovl02_mod_08 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s32 a;
    s32 b;
} Pair8;
typedef struct {
    u8 pad0[0xAC];
    u16 fAC;
    u16 fAE;
    u8 padB0[2];
    s16 fB2[16];
    s16 fD2[16];
    s16 fF2[4];
    s16 fFA[4];
    s16 f102[4];
    s16 f10A[4];
} S_80134510;
typedef struct {
    u16 f0;
    u8 pad[0x110];
} S_80134510_u1;

extern s32 ovl02_D_801857a0;
extern s32 ovl02_D_801857a4;
extern s32 D_800c52dc;
extern u8 D_80119e74;
extern volatile s32 D_801344d4;
extern volatile s32 ovl02_D_80185474;
extern volatile s32 ovl02_D_80185478;
extern volatile s32 ovl02_D_80185480;
extern volatile s32 ovl02_D_80185484;
extern volatile s32 ovl02_D_80185488;

extern s32 mpeg_get_bits();
extern s32 mpeg_get_motion_code();
extern s32 mpeg_get_dmvector();
extern s32 rom_archive_load_entry();
extern s32 se_bank_push_group();
extern s32 sndSeqVolume();
extern s32 sndSeqPlay();
extern s32 se_bank_remove_group();
extern s32 sndSeqStop();
extern s32 speech_player_play(s32, s32, s32, s32, s32, s32, s32);
extern void sndSilence(void);
void mpeg_motion_vector(s32 *PMV, s32 *dmvector, s32 h_r_size, s32 v_r_size, s32 dmv, s32 mvscale, s32 full_pel_vector);
void mpeg_decode_motion_vector(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void mpeg_motion_vectors(Pair8 *arg0, s32 arg1, s32 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9) {
    s32 temp_v0;

    if (arg4 == 1) {
        if ((arg5 == 0) && (arg8 == 0)) {
            temp_v0 = mpeg_get_bits(1);
            arg2[arg3] = temp_v0;
            arg2[arg3 + 2] = temp_v0;
        }
        mpeg_motion_vector(&arg0[arg3], arg1, arg6, arg7, arg8, arg9, 0);
        arg0[arg3 + 2].a = arg0[arg3].a;
        arg0[arg3 + 2].b = arg0[arg3].b;
        return;
    }
    arg2[arg3] = mpeg_get_bits(1);
    mpeg_motion_vector(&arg0[arg3], arg1, arg6, arg7, arg8, arg9, 0);
    arg2[arg3 + 2] = mpeg_get_bits(1);
    mpeg_motion_vector(&arg0[arg3 + 2], arg1, arg6, arg7, arg8, arg9, 0);
}

void mpeg_motion_vector(s32 *PMV, s32 *dmvector, s32 h_r_size, s32 v_r_size, s32 dmv, s32 mvscale, s32 full_pel_vector) {
    s32 motion_code;
    s32 motion_residual;

    motion_code = mpeg_get_motion_code();
    motion_residual = (h_r_size != 0 && motion_code != 0) ? mpeg_get_bits(h_r_size) : 0;
    mpeg_decode_motion_vector(&PMV[0], h_r_size, motion_code, motion_residual, full_pel_vector);
    if (dmv) {
        dmvector[0] = mpeg_get_dmvector();
    }

    motion_code = mpeg_get_motion_code();
    motion_residual = (v_r_size != 0 && motion_code != 0) ? mpeg_get_bits(v_r_size) : 0;
    if (mvscale) {
        PMV[1] >>= 1;
    }
    mpeg_decode_motion_vector(&PMV[1], v_r_size, motion_code, motion_residual, full_pel_vector);
    if (mvscale) {
        PMV[1] <<= 1;
    }
    if (dmv) {
        dmvector[1] = mpeg_get_dmvector();
    }
}

void mpeg_decode_motion_vector(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 var_t0;
    s32 temp_t1;

    var_t0 = *arg0;
    temp_t1 = 0x10 << arg1;
    if (arg4 != 0) {
        var_t0 >>= 1;
    }
    if (arg2 > 0) {
        s32 next = var_t0 + 1;
        var_t0 = next + (((arg2 - 1) << arg1) + arg3);
        if (var_t0 >= temp_t1) {
            var_t0 -= temp_t1 * 2;
        }
    } else if (arg2 < 0) {
        s32 next = var_t0 - 1;
        var_t0 = next - (((-arg2 - 1) << arg1) + arg3);
        if (var_t0 < -temp_t1) {
            var_t0 += temp_t1 * 2;
        }
    }
    *arg0 = var_t0;
    if (arg4 != 0) {
        *arg0 = var_t0 * 2;
    }
}

void mpeg_dual_prime_arithmetic(s32 DMV[][2], s32 *dmvector, s32 mvx, s32 mvy) {
    if (ovl02_D_801857a0 == 3) {
        if (ovl02_D_801857a4) {
            DMV[0][0] = (mvx > 0 ? (mvx + 1) >> 1 : mvx >> 1) + dmvector[0];
            DMV[0][1] = (mvy > 0 ? (mvy + 1) >> 1 : mvy >> 1) + dmvector[1] - 1;
            DMV[1][0] = ((3 * mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[1][1] = ((3 * mvy + (mvy > 0)) >> 1) + dmvector[1] + 1;
        } else {
            DMV[0][0] = ((3 * mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[0][1] = ((3 * mvy + (mvy > 0)) >> 1) + dmvector[1] - 1;
            DMV[1][0] = (mvx > 0 ? (mvx + 1) >> 1 : mvx >> 1) + dmvector[0];
            DMV[1][1] = (mvy > 0 ? (mvy + 1) >> 1 : mvy >> 1) + dmvector[1] + 1;
        }
    } else {
        s32 y;
        DMV[0][0] = (mvx > 0 ? (mvx + 1) >> 1 : mvx >> 1) + dmvector[0];
        y = (mvy > 0 ? (mvy + 1) >> 1 : mvy >> 1) + dmvector[1];
        DMV[0][1] = y;
        if (ovl02_D_801857a0 == 1) {
            DMV[0][1] = y - 1;
        } else {
            DMV[0][1] = y + 1;
        }
    }
}

s32 mpeg_audio_start_bgm(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;

    rom_archive_load_entry(arg0, (D_800c52dc + 0x3B807) & ~7, 0, 0);
    arg1 = (u16)arg1;
    se_bank_push_group(arg1, 8, 1);
    temp_v0 = sndSeqPlay(arg1, (u16)arg2, (D_800c52dc + 0x3B807) & ~7, 0);
    sndSeqVolume(((u32)(D_80119e74 * 0x7F) / 100U) & 0xFF, 0, temp_v0, 0);
    return temp_v0;
}

void mpeg_audio_stop_bgm(s32 arg0) {
    sndSeqStop();
    se_bank_remove_group(8, 1);
}

void mpeg_audio_sync_frame(void) {
    extern void speech_player_stop(s32);
    extern volatile s32 D_801344b0;
    extern S_80134510 D_80134510[];

    if ((D_801344d4 & ~1) == D_80134510[D_801344b0].fD2[ovl02_D_80185474]) {
        s32 handle;
        if (ovl02_D_80185484 != -1) {
            speech_player_stop(ovl02_D_80185484);
        }
        handle = speech_player_play(
            D_80134510[D_801344b0].fB2[ovl02_D_80185474],
            D_80134510[D_801344b0].fAC,
            0x7F,
            ((u32)(D_80134510[D_801344b0].fAE * D_80119e74) / 100U) & 0xFF,
            0x3F,
            0x3F,
            0
        );
        ovl02_D_80185484 = ovl02_D_80185480;
        ovl02_D_80185480 = handle;
        ovl02_D_80185474++;
    }
    if ((D_801344d4 & ~1) == D_80134510[D_801344b0].fFA[ovl02_D_80185478]) {
        if (ovl02_D_80185488 != -1) {
            mpeg_audio_stop_bgm(ovl02_D_80185488);
        }
        ovl02_D_80185488 = mpeg_audio_start_bgm(
            D_80134510[D_801344b0].fF2[ovl02_D_80185478],
            D_80134510[D_801344b0].f10A[ovl02_D_80185478],
            D_80134510[D_801344b0].f102[ovl02_D_80185478]
        );
        ovl02_D_80185478++;
    }
}

void mpeg_audio_stop_all(void) {
    extern void speech_player_stop();
    extern s32 D_801344b0;
    extern S_80134510_u1 D_80134510[];

    if (ovl02_D_80185480 != -1) {
        speech_player_stop(ovl02_D_80185480);
        ovl02_D_80185480 = -1;
    }
    if (ovl02_D_80185484 != -1) {
        speech_player_stop(ovl02_D_80185484);
        ovl02_D_80185484 = -1;
    }
    if (ovl02_D_80185488 != -1) {
        mpeg_audio_stop_bgm(ovl02_D_80185488);
        ovl02_D_80185488 = -1;
    }
    if (D_80134510[D_801344b0].f0 == 3) {
        sndSilence();
    }
}
