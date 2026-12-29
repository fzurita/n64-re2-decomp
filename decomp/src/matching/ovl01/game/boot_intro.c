/* Merged Pure-C TU: ovl01/game/ovl01_mod_004 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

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
    TexInfo *tex;   /* 0x24 */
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
extern s32 prim_draw_poly_ft4_quad(s32, Sprite27 *, s32);
extern void prim_set_xy4(Sprite27 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void prim_set_uv4_ft4(Sprite27 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern Sprite27 *prim_load_rom_tex(s32, TexInfo *, s32, s32);
extern void msg_printf_small(s32, s32, s32, s32, void *);
extern void msg_printf_large(s32, s32, s32, s32, void *);
extern void msg_update_all(void);
extern void task_sleep(s32);
extern void task_exit(void);
extern s32 pad_ring_get_port(s32, s32);
extern void re2_memset(void *, s32, s32);
extern s32 main_frame_tick();
extern s32 main_system_init();

void boot_intro_logo_sequence(void) {
    TexInfo tex;
    Quad16 q0;
    Quad16 q1;
    f32 angles[10];
    f32 alpha;
    Sprite27 *spr;
    u16 w, h;
    u32 cnt;
    u8 state;
    f32 ang, t, prev_ang, old0, span;
    s32 i;

    fade_set_bg_clear_mode(0, 0);
    g_pause_disable_flag = 1;
    if (pad_ring_get_port(g_pad_ring_mgr, 0) == 0) {
        f32 blink = 0.0f;
        while (1) {
            blink += 0.01666f;
            fade_set_bg_clear_mode(2, 0);
            if (blink < 0.5f) {
                msg_printf_large(0x69, 0x6E, 2, 0x4000, &k_str_no_controller);
            } else if (blink < 1.0f) {
                msg_printf_small(0x73, 0x6E, 2, 0x4000, &k_str_no_controller);
            } else {
                blink = 0.0f;
            }
            msg_update_all();
            task_sleep(1);
        }
    }

    fade_set_bg_clear_mode(0, 0);
    g_pause_disable_flag = 1;
    main_queue_bg_image(0xFDB);
    fade_start_channel(0x200, -0x400, 7, 0);
    while (fade_is_channel_done(0) == 0) {
        task_sleep(1);
    }
    for (cnt = 0; cnt < 0x50U; cnt++) {
        task_sleep(1);
    }
    fade_start_channel(0x200, 0x400, 7, 0);
    while (fade_is_channel_done(0) == 0) {
        task_sleep(1);
    }

    fade_set_bg_clear_mode(2, 0);
    g_pause_disable_flag = 0;
    {
        Sprite27 *tmp = prim_load_rom_tex(g_arena_room_scratch_buf + 0x52C38, &tex, 0x15D8, 0);
        TexInfo *pt;
        prim_reset_rdp_cache();
        spr = tmp;
        spr->b = 0xFF;
        spr->g = 0xFF;
        spr->r = 0xFF;
        spr->a = 4;
        spr->z1 = 0;
        spr->z0 = 0;
        spr->z3 = 0;
        spr->z2 = 0;
        pt = &tex;
        spr->tex = pt;
        w = pt->w;
        h = pt->h;
        tex.cx = (u32)((f32)(320 - w) * 0.5f);
        tex.cy = (u32)((f32)(240 - h) * 0.5f);

        prim_set_uv4_ft4(spr, 0, 0, (u16)(spr->tex->w - 1), 0, 0, (u16)(spr->tex->h - 1),
                      (u16)(spr->tex->w - 1), (u16)(spr->tex->h - 1));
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

    fade_start_channel(0x200, -0x400, 7, 0);
    while (fade_is_channel_done(0) == 0) {
        task_sleep(1);
    }

    g_demo_skip_flag = 0;
    re2_memset(angles, 0, sizeof(angles));
    state = 1;
    ang = 0.0f;
    alpha = 255.0f;
    t = 0.0f;
    old0 = 0.0f;

    while (1) {
        if (state == 0) {
            break;
        }
        if (state == 1) {
            if (t > 2.0f) {
                state = 2;
            }
            g_game_state_hi.ot_head = prim_draw_poly_ft4_quad(g_game_state_hi.ot_head, spr, 0);
        } else if (state == 2) {
            f32 dt = t - 2.0f;
            f32 ratio = 1.0f;
            f32 count_f;
            f32 k;
            prev_ang = ang;
            if (dt > 0.6f) {
                ratio = 1.0f;
            } else {
                ratio = dt / 0.6f;
            }
            ang += ratio * 0.5235988f + 0.0f;
            fade_set_bg_clear_mode(2, 0);
            count_f = 0.0f;
            if (t > 2.0f) {
                alpha = ((4.65f - t) * 255.0f) / 2.65f;
            }
            span = (t / 4.65f) * 6.5f;
            for (i = 0; i < 10; i++) {
                count_f += 1.0f;
                if (angles[i] == 0.0f) {
                    angles[i] = ang;
                    break;
                }
            }
            if (count_f == 10.0f) {
                old0 = angles[0];
                angles[9] = ang;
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
            for (i = 0; i < 10; i++) {
                if (angles[i] != 0.0f) {
                    main_rotate_sprite_quad_2d(spr, &q0, angles[i]);
                    spr->b = (u32)(((f32)(i + 1) / count_f) * alpha);
                    g_game_state_hi.ot_head = prim_draw_poly_ft4_quad(g_game_state_hi.ot_head, spr, 0);
                }
                if (old0 != 0.0f) {
                    main_rotate_sprite_quad_2d(spr, &q0, old0);
                    old0 = 0.0f;
                    spr->b = 0;
                    g_game_state_hi.ot_head = prim_draw_poly_ft4_quad(g_game_state_hi.ot_head, spr, 0);
                }
            }
            if (t > 4.6167f) {
                state = 0;
            }
        }
        { u32 da = (u32)spr ^ 1U, db = da ^ (u32)state; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; }
        t += 0.016666f;
        task_sleep(1);
    }

    fade_set_bg_clear_mode(0, 0);
    g_pause_disable_flag = 1;
    main_queue_bg_image(0x14B9);
    fade_start_channel(0x200, -0x400, 7, 0);
    while (fade_is_channel_done(0) == 0) {
        task_sleep(1);
    }
    for (cnt = 0; cnt < 0x50U; cnt++) {
        task_sleep(1);
    }
    g_screen_fade_ctrl.intro_sync_state = 1;
    do {
        task_sleep(1);
    } while (g_screen_fade_ctrl.intro_sync_state != 2);
    fade_start_channel(0x200, 0x400, 7, 0);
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

s32 boot_intro_spin_delay_ptr(s32 arg0) {
    s32 var_v1;

    var_v1 = 0x1F;
    do {
        var_v1 -= 1;
    } while (var_v1 != -1);
    return arg0;
}

void boot_intro_touch_global(void) {
    boot_intro_spin_delay_ptr(&g_game_state);
}
