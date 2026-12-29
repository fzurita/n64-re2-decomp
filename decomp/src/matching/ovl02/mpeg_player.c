/* Merged Pure-C TU: ovl02/ovl02_mod_09 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s32 w[20];
} Copy80;
typedef struct {
    u8 pad0[8];
    u16 f8;
    u16 fA;
    u8 padC[0x112 - 0xC];
} S_80134510;
typedef struct {
    u32 cap;
    u32 *buf;
    u32 head;
    u32 tail;
} RingBuf;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
} GState;
typedef struct {
    u8 pad0[0xC];
    s16 f0C[0x28];
    u8 f5C[0x28];
    u8 f84[0x28];
    u8 padAC[0x66];
} MovieEntry;

extern s32 D_80000300;
extern Copy80 D_80012c30;
extern Copy80 D_800134f0;
extern Copy80 D_801129c8;
extern Copy80 D_80112978;
extern volatile s32 D_801344b0;
extern s32 D_8010b6d0;
extern volatile s32 D_80012820;
extern s32 D_800c56f4;
extern GState D_800c76b0;
extern s32 D_800e9254;
extern s32 D_8010b6f8;
extern s32 D_801344c0;
extern s32 ovl02_D_80184b30[];
extern volatile u8 ovl02_D_80184b38;
extern volatile s32 ovl02_D_80185470;
extern volatile s32 ovl02_D_80185474;
extern volatile s32 ovl02_D_80185478;
extern volatile s32 ovl02_D_8018547c;
extern volatile s32 ovl02_D_80185480;
extern volatile s32 ovl02_D_80185484;
extern volatile s32 ovl02_D_80185488;
extern s32 ovl02_D_8018548c;
extern volatile s32 ovl02_D_80185490[2];

extern void osViSetMode();
extern s32 osViSetSpecialFeatures();
extern s32 pad_ring_get_port();
extern s32 pad_ring_poll_all();
extern s32 rom_archive_get_unpacked_size(s32);
extern s32 gfx_get_video_mode_idx(void);
extern void gfx_apply_video_mode_entry(s32);
extern void fmvplay_finish_movie(void);
extern void fmvplay_init_display_state(void);
extern void mpeg_clip_open(s32);
extern void mpeg_audio_stop_all(void);
extern void mpeg_decode_clip_loop(s32, s32, s32);

void mpeg_setup_vi_mode(s32 arg0, s32 arg1) {
    Copy80 mode;
    Copy80 *src;

    if (D_80000300 == 2) {
        src = &D_800134f0;
    } else {
        src = &D_80012c30;
    }
    mode = *src;
    mode.w[2] = 0x108;
    mode.w[10] = 0x838;
    mode.w[15] = 0x418;
    mode.w[8] = 0x1A6;
    mode.w[11] = 0x300;
    mode.w[16] = 0x300;
    mode.w[7] = 0x6802F0;
    mode.w[12] = 0x7301AD;
    mode.w[17] = 0x7501AF;
    D_801129c8 = mode;
}

void mpeg_apply_vi_mode(void) {
    extern S_80134510 D_80134510[];

    mpeg_setup_vi_mode(D_80134510[D_801344b0].f8, D_80134510[D_801344b0].fA);
    D_80112978 = D_801129c8;
    osViSetMode(&D_80112978);
    osViSetSpecialFeatures(2);
    osViSetSpecialFeatures(8);
    osViSetSpecialFeatures(0x20);
    osViSetSpecialFeatures(0x40);
}

void mpeg_init_pad_handle(void) {
    extern s32 ovl02_D_80185498;

    *(s32 *)((s32)&ovl02_D_80185498) = pad_ring_get_port(D_8010b6d0, 0);
}

u32 mpeg_check_skip_button(void) {
    extern RingBuf **ovl02_D_80185498;

    RingBuf *rb;
    u32 t1, t0, a3, v0, a1, a0;
    s32 idx;
    u16 *v1;
    u32 mask;

    pad_ring_poll_all(D_8010b6d0);
    rb = *ovl02_D_80185498;
    t1 = rb->tail;
    t0 = rb->head;
    mask = 0x1000;
    for (a3 = 0; ; a3++) {
        s32 flag;
        if (t1 == t0) {
            v0 = 0;
        } else if (t0 < t1) {
            v0 = t1 - t0;
        } else {
            v0 = rb->cap - (t0 - t1);
        }
        v1 = NULL;
        if (v0 >= a3) {
            a1 = rb->tail;
            a0 = a3 + 1;
            if (a1 < a0) {
                idx = rb->cap - (a0 - a1);
            } else {
                idx = a1 - a0;
            }
            v1 = (u16 *)&rb->buf[idx];
        }
        if (v1 != NULL) {
            flag = (u16)(v1[1] & mask);
        } else {
            flag = 0;
        }
        if (flag == 0) {
            break;
        }
    }
    return a3;
}

void mpeg_play_movie(void) {
    extern MovieEntry D_80134510[];

    s32 flag;
    s32 mode;
    s32 cont;

    ovl02_D_8018548c = gfx_get_video_mode_idx();
    ovl02_D_80185490[1] = 0;
    ovl02_D_80185490[0] = 0;
    D_80012820 = D_8010b6f8;
    ovl02_D_80185470 = 0;
    ovl02_D_80185474 = 0;
    ovl02_D_80185478 = 0;
    ovl02_D_80185480 = -1;
    ovl02_D_80185484 = -1;
    ovl02_D_80185488 = -1;
    ovl02_D_80184b38 = (D_800c56f4 != 0);
    mpeg_init_pad_handle();
    fmvplay_init_display_state();
    D_800c76b0.f19A3C |= 0x8000;
    do {
        flag = 0;
        if (D_80134510[D_801344b0].f0C[ovl02_D_80185470] == -1 ||
            rom_archive_get_unpacked_size(D_80134510[D_801344b0].f0C[ovl02_D_80185470]) == 0) {
            flag = 1;
        }
        if (flag != 0) {
            s32 idx;
            D_80134510[D_801344b0].f0C[ovl02_D_80185470] = 0x9AF;
            idx = ovl02_D_80185470;
            D_80134510[D_801344b0].f84[idx] = 0x10;
        }
        mpeg_clip_open(D_80134510[D_801344b0].f0C[ovl02_D_80185470]);
        if (ovl02_D_80185470 == 0) {
            mode = 1;
        } else {
            s32 last = 0;
            if (D_80134510[D_801344b0].f0C[ovl02_D_80185470 + 1] == -1 ||
                ovl02_D_80185470 + 1 == 0x28) {
                last = 1;
            }
            mode = last ? 4 : 2;
        }
        mpeg_decode_clip_loop(mode, D_80134510[D_801344b0].f84[ovl02_D_80185470], D_80134510[D_801344b0].f5C[ovl02_D_80185470]);
        ovl02_D_80185470++;
        cont = 0;
        if (ovl02_D_8018547c == 0) {
            cont = (D_80134510[D_801344b0].f0C[ovl02_D_80185470] != -1);
        }
    } while (cont != 0);
    mpeg_audio_stop_all();
    D_800e9254 = ovl02_D_80184b30[ovl02_D_80184b38];
    fmvplay_finish_movie();
    gfx_apply_video_mode_entry(ovl02_D_8018548c);
    D_801344c0 = 4;
}
