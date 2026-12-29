/* game/sys/boot_intro.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"

#define BOOT_NO_CTRL_LARGE_X        0x69
#define BOOT_NO_CTRL_SMALL_X        0x73
#define BOOT_NO_CTRL_TEXT_Y         0x6E
#define BOOT_NO_CTRL_TEXT_FLAGS     0x4000
#define BOOT_NO_CTRL_BLINK_STEP_F   0.01666f
#define BOOT_BG_CAPCOM_ID           0xFDB
#define BOOT_BG_VIOLENCE_ID         0x14B9
#define BOOT_FADE_MASK_ALL          7
#define BOOT_FADE_TARGET_DEFAULT    0x200
#define BOOT_FADE_RATE_IN           (-0x400)
#define BOOT_FADE_RATE_OUT          0x400
#define BOOT_LOGO_HOLD_FRAMES       0x50U
#define BOOT_LOGO_TEX_SCRATCH_OFF   0x52C38
#define BOOT_LOGO_TEX_ARCHIVE_ID    0x15D8
#define BOOT_LOGO_TRAIL_SLOTS       10
#define BOOT_LOGO_TRAIL_SLOTS_F     10.0f
#define BOOT_LOGO_HOLD_SEC_F        2.0f
#define BOOT_LOGO_SPIN_RAMP_SEC_F   0.6f
#define BOOT_LOGO_SPIN_RATE_RAD_F   0.5235988f
#define BOOT_LOGO_FADE_END_SEC_F    4.65f
#define BOOT_LOGO_FADE_DUR_SEC_F    2.65f
#define BOOT_LOGO_TRAIL_SPAN_MAX_F  6.5f
#define BOOT_LOGO_DONE_SEC_F        4.6167f
#define BOOT_LOGO_ALPHA_MAX_F       255.0f
#define BOOT_LOGO_FRAME_DT_F        0.016666f
#define BOOT_SPIN_DELAY_ITERS       0x1F

typedef struct {
    u16 w0, w1, w2;
    u16 w;      /* 0x06 */
    u16 w4;
    u16 h;      /* 0x0A */
    u8 pad[0x20 - 0x0C];
    u16 cx;     /* 0x20 */
    u16 cy;     /* 0x22 */
    u8 pad2[4]; /* 0x24..0x27 */
} TexInfo;
typedef struct {
    u8 r, g, b, a;  /* 0x00..0x03 */
    u16 x0, y0;     /* 0x04, 0x06 */
    u16 pad_8;
    u16 z0;         /* 0x0A */
    u16 x1, y1;     /* 0x0C, 0x0E */
    u16 pad_10;
    u16 z1;         /* 0x12 */
    u16 x2, y2;     /* 0x14, 0x16 */
    u16 pad_18;
    u16 z2;         /* 0x1A */
    u16 x3, y3;     /* 0x1C, 0x1E */
    u16 pad_20;
    u16 z3;         /* 0x22 */
    F5_PTR_CELL(TexInfo) tex;   /* 0x24 */
} Sprite27;
typedef struct {
    u16 v[8];
} Quad16;
typedef struct {
    u8 pad[0x204];
    s32 ot_head;
} GameStateHi;
typedef struct {
    u8 pad[0xCB];
    u8 fade_active;
    u8 pad_CC;
    u8 intro_sync_state;
} ScreenFadeCtrl;

extern s32 k_str_no_controller;
extern s32 g_arena_room_scratch_buf;
extern GameStateHi g_game_state_hi;
extern ScreenFadeCtrl g_screen_fade_ctrl;
extern u8 g_pause_disable_flag;
extern u8 g_demo_skip_flag;
extern s32 g_pad_ring_mgr;
extern s32 g_game_state;

extern void main_queue_bg_image(s32);
extern void fade_set_bg_clear_mode(s32, s32);
extern void fade_start_channel(s32, s32, s32, s32);
extern s32 fade_is_channel_done(s32);
extern void main_rotate_sprite_quad_2d(Sprite27 *, Quad16 *, f32);
extern void prim_reset_rdp_cache(void);
extern void *prim_draw_poly_ft4_quad(void *, Sprite27 *, u8);
extern void prim_set_xy4(Sprite27 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void prim_set_uv4_ft4(Sprite27 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern Sprite27 *prim_load_rom_tex(void *, TexInfo *, u16, s32);
extern s32 msg_printf_small(s32, s32, s32, s32, void *, ...);
extern s32 msg_printf_large(s32, s32, s32, s32, void *, ...);
extern void msg_update_all(void);
extern void task_sleep(s32);
extern void task_exit(void);
extern void *pad_ring_get_port(void *, u32);
extern void re2_memset(void *, s32, s32);
extern void main_frame_tick(void);
extern void main_system_init(void);

void boot_intro_logo_sequence(void) {
    TexInfo tex;
    Quad16 q0;
    Quad16 q1;
    f32 angles[BOOT_LOGO_TRAIL_SLOTS];
    f32 alpha;
    Sprite27 *spr;
    u16 w, h;
    u32 cnt;
    u8 state;
    f32 ang, t, prev_ang, old0, span;
    s32 i;

    fade_set_bg_clear_mode(0, 0);
    g_pause_disable_flag = 1;
    if (pad_ring_get_port(F5_PTR(void, g_pad_ring_mgr), 0) == NULL) {
        f32 blink = 0.0f;
        while (1) {
            blink += BOOT_NO_CTRL_BLINK_STEP_F;
            fade_set_bg_clear_mode(2, 0);
            if (blink < 0.5f) {
                msg_printf_large(BOOT_NO_CTRL_LARGE_X, BOOT_NO_CTRL_TEXT_Y, 2, BOOT_NO_CTRL_TEXT_FLAGS, &k_str_no_controller);
            } else if (blink < 1.0f) {
                msg_printf_small(BOOT_NO_CTRL_SMALL_X, BOOT_NO_CTRL_TEXT_Y, 2, BOOT_NO_CTRL_TEXT_FLAGS, &k_str_no_controller);
            } else {
                blink = 0.0f;
            }
            msg_update_all();
            task_sleep(1);
        }
    }

    fade_set_bg_clear_mode(0, 0);
    g_pause_disable_flag = 1;
    main_queue_bg_image(BOOT_BG_CAPCOM_ID);
    fade_start_channel(BOOT_FADE_TARGET_DEFAULT, BOOT_FADE_RATE_IN, BOOT_FADE_MASK_ALL, 0);
    while (fade_is_channel_done(0) == 0) {
        task_sleep(1);
    }
    for (cnt = 0; cnt < BOOT_LOGO_HOLD_FRAMES; cnt++) {
        task_sleep(1);
    }
    fade_start_channel(BOOT_FADE_TARGET_DEFAULT, BOOT_FADE_RATE_OUT, BOOT_FADE_MASK_ALL, 0);
    while (fade_is_channel_done(0) == 0) {
        task_sleep(1);
    }

    fade_set_bg_clear_mode(2, 0);
    g_pause_disable_flag = 0;
    {
        Sprite27 *tmp = prim_load_rom_tex(F5_PTR(void, g_arena_room_scratch_buf + BOOT_LOGO_TEX_SCRATCH_OFF), &tex, BOOT_LOGO_TEX_ARCHIVE_ID, 0);
        TexInfo *pt;
        prim_reset_rdp_cache();
        spr = tmp;
        spr->b = BYTE_MASK;
        spr->g = BYTE_MASK;
        spr->r = BYTE_MASK;
        spr->a = 4;
        spr->z1 = 0;
        spr->z0 = 0;
        spr->z3 = 0;
        spr->z2 = 0;
        pt = &tex;
        F5_PTR_SET(spr->tex, TexInfo, pt);
        w = pt->w;
        h = pt->h;
        tex.cx = (u32)((f32)(RE2_SCREEN_WIDTH - w) * 0.5f);
        tex.cy = (u32)((f32)(RE2_SCREEN_HEIGHT - h) * 0.5f);

        prim_set_uv4_ft4(spr, 0, 0, (u16)(F5_PTR_GET(spr->tex, TexInfo)->w - 1), 0, 0, (u16)(F5_PTR_GET(spr->tex, TexInfo)->h - 1),
                      (u16)(F5_PTR_GET(spr->tex, TexInfo)->w - 1), (u16)(F5_PTR_GET(spr->tex, TexInfo)->h - 1));
        prim_set_xy4(spr, tex.cx, tex.cy, (u16)(tex.cx + w), tex.cy, tex.cx, (u16)(tex.cy + h),
                      (u16)(tex.cx + w), (u16)(tex.cy + h));

        q1.v[0] = spr->x0;
        q1.v[1] = spr->y0;
        q1.v[2] = spr->x1;
        q1.v[3] = spr->y1;
        q1.v[4] = spr->x2;
        q1.v[5] = spr->y2;
        q1.v[6] = spr->x3;
        q1.v[7] = spr->y3;
        q0 = q1;
    }

    fade_start_channel(BOOT_FADE_TARGET_DEFAULT, BOOT_FADE_RATE_IN, BOOT_FADE_MASK_ALL, 0);
    while (fade_is_channel_done(0) == 0) {
        task_sleep(1);
    }

    g_demo_skip_flag = 0;
    re2_memset(angles, 0, sizeof(angles));
    state = 1;
    ang = 0.0f;
    alpha = BOOT_LOGO_ALPHA_MAX_F;
    t = 0.0f;
    old0 = 0.0f;

    while (1) {
        if (state == 0) {
            break;
        }
        if (state == 1) {
            if (t > BOOT_LOGO_HOLD_SEC_F) {
                state = 2;
            }
            g_game_state_hi.ot_head = F5_PTR_ADDR(prim_draw_poly_ft4_quad(F5_PTR(void, g_game_state_hi.ot_head), spr, 0));
        } else if (state == 2) {
            f32 dt = t - BOOT_LOGO_HOLD_SEC_F;
            f32 ratio = 1.0f;
            f32 count_f;
            f32 k;
            prev_ang = ang;
            if (dt > BOOT_LOGO_SPIN_RAMP_SEC_F) {
                ratio = 1.0f;
            } else {
                ratio = dt / BOOT_LOGO_SPIN_RAMP_SEC_F;
            }
            ang += ratio * BOOT_LOGO_SPIN_RATE_RAD_F + 0.0f;
            fade_set_bg_clear_mode(2, 0);
            count_f = 0.0f;
            if (t > BOOT_LOGO_HOLD_SEC_F) {
                alpha = ((BOOT_LOGO_FADE_END_SEC_F - t) * BOOT_LOGO_ALPHA_MAX_F) / BOOT_LOGO_FADE_DUR_SEC_F;
            }
            span = (t / BOOT_LOGO_FADE_END_SEC_F) * BOOT_LOGO_TRAIL_SPAN_MAX_F;
            for (i = 0; i < BOOT_LOGO_TRAIL_SLOTS; i++) {
                count_f += 1.0f;
                if (angles[i] == 0.0f) {
                    angles[i] = ang;
                    break;
                }
            }
            if (count_f == BOOT_LOGO_TRAIL_SLOTS_F) {
                old0 = angles[0];
                angles[BOOT_LOGO_TRAIL_SLOTS - 1] = ang;
            }
            k = count_f - 1.0f;
            i = 0;
            while (1) {
                f32 frac;
                if (!((f32)i < k)) {
                    break;
                }
                frac = (k - (f32)i) / count_f;
                if (frac < 0.0f) {
                    frac = 0.0f;
                }
                angles[i] = ang - ((ang - prev_ang) * frac * span);
                i++;
            }
            for (i = 0; i < BOOT_LOGO_TRAIL_SLOTS; i++) {
                if (angles[i] != 0.0f) {
                    main_rotate_sprite_quad_2d(spr, &q0, angles[i]);
                    spr->b = (u32)(((f32)(i + 1) / count_f) * alpha);
                    g_game_state_hi.ot_head = F5_PTR_ADDR(prim_draw_poly_ft4_quad(F5_PTR(void, g_game_state_hi.ot_head), spr, 0));
                }
                if (old0 != 0.0f) {
                    main_rotate_sprite_quad_2d(spr, &q0, old0);
                    old0 = 0.0f;
                    spr->b = 0;
                    g_game_state_hi.ot_head = F5_PTR_ADDR(prim_draw_poly_ft4_quad(F5_PTR(void, g_game_state_hi.ot_head), spr, 0));
                }
            }
            if (t > BOOT_LOGO_DONE_SEC_F) {
                state = 0;
            }
        }
        { u32 da = F5_PTR_ADDR(spr) ^ 1U, db = da ^ (u32)state; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; }
        t += BOOT_LOGO_FRAME_DT_F;
        task_sleep(1);
    }

    fade_set_bg_clear_mode(0, 0);
    g_pause_disable_flag = 1;
    main_queue_bg_image(BOOT_BG_VIOLENCE_ID);
    fade_start_channel(BOOT_FADE_TARGET_DEFAULT, BOOT_FADE_RATE_IN, BOOT_FADE_MASK_ALL, 0);
    while (fade_is_channel_done(0) == 0) {
        task_sleep(1);
    }
    for (cnt = 0; cnt < BOOT_LOGO_HOLD_FRAMES; cnt++) {
        task_sleep(1);
    }
    g_screen_fade_ctrl.intro_sync_state = 1;
    do {
        task_sleep(1);
    } while (g_screen_fade_ctrl.intro_sync_state != 2);
    fade_start_channel(BOOT_FADE_TARGET_DEFAULT, BOOT_FADE_RATE_OUT, BOOT_FADE_MASK_ALL, 0);
    while (fade_is_channel_done(0) == 0) {
        task_sleep(1);
    }
    fade_set_bg_clear_mode(2, 0);
    g_screen_fade_ctrl.fade_active = 0;
    g_screen_fade_ctrl.intro_sync_state = 0;
    task_exit();
}

void boot_intro_main_entry(void) {
    main_system_init();
    do {
        main_frame_tick();
    } while (1);
}

s32 boot_intro_spin_delay_ptr(s32 ptr) {
    s32 delay_cnt;

    delay_cnt = BOOT_SPIN_DELAY_ITERS;
    do {
        delay_cnt -= 1;
    } while (delay_cnt != -1);
    return ptr;
}

void boot_intro_touch_global(void) {
    boot_intro_spin_delay_ptr((s32)F5_PTR_ADDR(&g_game_state));
}
