/* Merged Pure-C TU: ovl01/game/ovl01_mod_248 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x19A3C];
    u32 f_19a3c;
    u8 pad1[0x1C];
    s32 f_19a5c;
} S_800c76b0;
typedef struct {
    u16 f0;
    u16 f2;
    u8 pad4[0x10E];
} S_112;
typedef struct {
    u8 pad_0[0x2];
    u16 f_0x2;
    u8 pad_end[0x10E];
} Elem9f47c;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
} S_800c76b0_u1;

extern s32 D_800e90f8;
extern s32 D_80135c9c;
extern s32 D_800e8ce0;
extern volatile s32 D_801344c0;
extern volatile s32 D_801344c4;
extern volatile s32 D_801344c8;
extern s32 D_801344dc;
extern volatile s32 D_801344f8;
extern s32 D_80134500;
extern volatile s32 D_801344cc;
extern volatile s32 D_801344d0;
extern volatile s32 D_801344d4;
extern volatile s32 D_801344d8;
extern volatile s32 D_801344fc;
extern s32 D_80184b30[];
extern volatile u8 D_80184b38;
extern s32 D_80184b3c;

extern void gfx_request_screen_reset(void);
extern void pad_rumble_reset_all(void);
extern void fade_set_bg_clear_mode(s32, s32);
extern void fade_start_channel(s32, s32, s32, s32);
extern void bitflag_clear(void *, s32);
extern s32 bitflag_test(void *, s32);
extern void osCreateMesgQueue(void *, void *, s32);
extern void osViSwapBuffer(s32);
extern void fmvrsp_dispatch_yuv2rgb(void *, s32);
extern void fmvrsp_dispatch_fb_blend(s32, s32);
extern s32 mpeg_check_skip_button(void);
extern void osSendMesg(void *, s32, s32);

void fmvplay_start_movie(s32 arg0) {
    extern S_800c76b0 D_800c76b0;
    extern volatile s32 D_801344b0;
    extern S_112 D_80134510[];
    extern s32 D_8018547c;

    s32 mask;
    s32 flag;
    s32 da = arg0, db = mask;

    mask = (D_800c76b0.f_19a5c < 0) ? 0x2000 : 0x1000;
    D_801344b0 = 0;
    while ((da ^= db, db ^= da, da ^= db, db ^= da, D_80134510[D_801344b0].f0 != arg0) || !(D_80134510[D_801344b0].f2 & mask)) {
        D_801344b0++;
        if (D_801344b0 >= D_80135c9c) {
            break;
        }
    }
    flag = (D_8018547c != 0 && (D_80134510[D_801344b0].f2 & 0x20));
    if (!flag) {
        D_8018547c = 0;
        D_800c76b0.f_19a3c = (D_800c76b0.f_19a3c | 0x200) & ~0x8000;
        gfx_request_screen_reset();
        pad_rumble_reset_all();
        D_800e90f8 = 1;
    }
}

void fmvplay_finish_movie(void) {
    extern S_800c76b0_u1 D_800c76b0;
    extern s32 D_801344b0;
    extern Elem9f47c D_80134510[];

    if (D_80134510[D_801344b0].f_0x2 & 1) {
        fade_set_bg_clear_mode(0, 0);
    }
    if (D_80134510[D_801344b0].f_0x2 & 0x40) {
        fade_set_bg_clear_mode(2, 0);
    }
    if (D_80134510[D_801344b0].f_0x2 & 0x80) {
        fade_set_bg_clear_mode(2, 0xFFFF);
    }
    D_800c76b0.f19A3C &= ~0x8000;
    D_800c76b0.f19A3C &= ~0x200;
    if (bitflag_test(&D_800e8ce0, 0xC3) != 0) {
        bitflag_clear(&D_800e8ce0, 0xC3);
        fade_start_channel(0x200, -0x1800, 7, 1);
    }
}

void fmvplay_init_display_state(void) {
    extern volatile s32 D_801344f4;

    osCreateMesgQueue(&D_801344dc, &D_80134500, 1);
    D_801344c4 = D_801344c8 = 0;
    D_801344f4 = 0;
    D_801344f8 = 0;
    D_801344c0 = 3;
}

void fmvplay_step_vblank_pipeline(void) {
    extern volatile s32 D_801344f4;
    extern volatile s32 D_8018547c;

    s32 state;

    D_801344c4 = D_801344c8;
    state = D_801344c4;
    switch (state) {
    case 0:
        D_801344d4 = 0;
        D_801344d8 = 0;
        break;
    case 1:
        while (D_801344f4 != 0) {
        }
        fmvrsp_dispatch_fb_blend(D_80184b30[D_80184b38 ^ 1], D_80184b30[D_80184b38]);
        D_801344cc = 0;
        D_801344c8 = 2;
        D_801344d4++;
        break;
    case 2:
        D_801344cc++;
        D_80184b38 ^= 1;
        osViSwapBuffer(D_80184b30[D_80184b38]);
        D_801344c8 = 3;
        break;
    case 3:
        D_801344cc = 0;
        if (D_801344d8 != 0) {
            if (mpeg_check_skip_button() != 0) {
                D_8018547c = 1;
                D_801344d8 = 0;
            } else {
                if (!(D_801344d8 & 1)) {
                    D_801344d4++;
                }
                D_801344d8--;
            }
        } else {
            D_801344c8 = 4;
        }
        break;
    case 4:
        D_801344cc++;
        if (D_801344d0 != 0) {
            D_801344d0 = 0;
            D_801344fc = D_80184b38 ^ 1;
            fmvrsp_dispatch_yuv2rgb(&D_80184b3c, D_80184b30[D_80184b38 ^ 1]);
            D_801344d4++;
            D_801344c8 = 1;
        }
        break;
    }
    D_801344f8++;
}

void fmvplay_rsp_done_callback(void) {
    extern volatile u32 D_801344f4;

    switch (D_801344f4) {
    case 1:
        osSendMesg(&D_801344dc, 0, 0);
        D_801344f4 = 0;
        break;
    case 2:
        D_801344f4 = 0;
        break;
    case 4:
        D_801344f4 = 0;
        break;
    }
}
