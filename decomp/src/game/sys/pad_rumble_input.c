/* game/sys/pad_rumble_input.c (10 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"
#include "n64_pad.h"

/* PS1-compatible virtual controller bitmask written into g_game_state */
#define PS1_BTN_L2              0x0001
#define PS1_BTN_R2              0x0002
#define PS1_BTN_L1              0x0004
#define PS1_BTN_R1              0x0008
#define PS1_BTN_TRIANGLE        0x0010
#define PS1_BTN_CIRCLE          0x0020
#define PS1_BTN_CROSS           0x0040
#define PS1_BTN_SQUARE          0x0080
#define PS1_BTN_TRI_SQR         (PS1_BTN_TRIANGLE | PS1_BTN_SQUARE)
#define PS1_BTN_SELECT          0x0100
#define PS1_BTN_START           0x0800
#define PS1_BTN_UP              0x1000
#define PS1_BTN_RIGHT           0x2000
#define PS1_BTN_DOWN            0x4000
#define PS1_BTN_LEFT            0x8000

#define PAD_P1_STICK_THRESH     40
#define PAD_P1_STICK_RELEASE    28
#define PAD_P1_DPAD_EMU_FAST    80
#define PAD_P1_DPAD_EMU_SLOW    40
#define PAD_P2_STICK_THRESH     60
#define PAD_REMAP_BIT_COUNT     16
#define PAD_SYS_DEMO_MODE       0x2000
#define PAD_SYS_DEMO_PLAYBACK   0x40000000
#define PAD_SYS_DEMO_DONE       0x1000
#define PAD_GAME_NO_RUMBLE      0x8000
#define PAD_STATUS_INPUT_LOCK   0x01000000
#define PAD_LOCKED_ALLOW_MASK   0x3C00
#define RUMBLE_QUEUE_CAP        32
#define RUMBLE_QUEUE_CAP_U      0x20U
#define RUMBLE_QUEUE_RESET_CNT  0x21U
#define RUMBLE_SLOT_STRIDE      0x0A
#define RUMBLE_RAMP_SHIFT       7

typedef struct {
    u8 stick_x;
    u8 stick_y;
    u16 buttons;
} PadSample;
typedef struct {
    u32 capacity;
    RE2_PTR_CELL(PadSample) buf;
    u32 head;
    u32 tail;
} PadRing;
typedef struct {
    RE2_PTR_CELL(PadRing) ring;
} PadHandle;
typedef union {
    u32 l;
    struct {
#if defined(__mips__) || defined(_MIPS_SZPTR)
        u16 h;
        u16 l;
#else
        u16 l;
        u16 h;
#endif
    } w;
} U32Split;
typedef struct {
    u8 pad0[0x1820E];
    u8 p1_btn_hi;
    u8 p1_btn_lo;
    u8 p1_stick_x;
    u8 p1_stick_y;
    u8 pad18212[0x20];
    u8 p2_btn_hi;
    u8 p2_btn_lo;
    u8 p2_stick_x;
    u8 p2_stick_y;
    u8 pad18236[0x1E];
    U32Split raw_held;
    U32Split raw_trig;
    u16 p1_raw_held;
    u16 p1_raw_trig;
    u16 p2_raw_held;
    u16 p2_raw_trig;
    u32 mapped_held;
    u32 mapped_trig;
    u32 mapped_prev;
    u8 pad18270[0x17CC];
    u32 sys_flags;
    u8 pad19A40[0x1C];
    u32 game_flags;
    u32 status_flags;
    u8 pad19A64[0x74F2];
    u16 demo_frame_idx;
} GameStatePadUpdate;
typedef struct {
    s8 active;
    s8 duty;
    s16 delay;
    s16 duration;
    s16 ramp_step;
} RumbleSmallSlot;
typedef struct RumbleLargeSlot {
    u8 active;
    s8 duty;
    u16 delay;
    s16 duration;
    u16 ramp_step;
    u16 ramp_accum;
} RumbleLargeSlot;
typedef struct {
    s8 active;
    s16 delay;
    s16 duration;
    s16 ramp_step;
    s16 ramp_accum;
} RumbleRampSlot;
typedef struct {
    u8 active;
    u8 duty;
    u16 delay;
    u16 duration;
    s16 ramp_step;
    u16 ramp_accum;
} RumbleStepSlot;

extern s32 g_msg_choice_input_active;
extern s32 g_pad_ring_mgr;
extern s32 g_pad_menu_mode_stack;
extern s32 k_pad_dpad_emulate_enabled;
extern s32 g_pad_stick_dir_pressed;
extern s32 g_pad_stick_dir_held;
extern Re2MsgWork g_msg_work;
extern u16 k_pad_btn_remap_table[];
extern u32 g_pad_input_lock_mask_prev;
extern u8 g_pad_key_repeat_timer;
extern u8 g_n64_sched_rumble_duty[2];
extern Re2GameLoopCtrl g_gameloop_ctrl;
extern s32 g_pad_rumble_active_flag;
extern u8 g_game_state[];
extern u8 g_screen_fade_ctrl[];
extern RumbleStepSlot g_pad_rumble_small_queue[];
extern RumbleStepSlot g_pad_rumble_large_queue[];
extern RE2_PTR_CELL(void) g_pad_rumble_small_cur_slot;
extern RE2_PTR_CELL(void) g_pad_rumble_large_cur_slot;

extern void pad_ring_poll_all(void *);
extern PadHandle *pad_ring_get_port(void *, u32);
extern void n64_sched_reset_all_prof(void);
u8 pad_rumble_step_queue(RumbleStepSlot *slot);
u8 *pad_rumble_alloc_slot(u8 *queue);
u32 pad_rumble_count_active(u8 *queue);

static __inline__ u32 ring_count(PadRing *r) {
    u32 t = r->tail;
    u32 h = r->head;
    if (t == h) {
        return 0;
    } else if (h < t) {
        return t - h;
    } else {
        return r->capacity - (h - t);
    }
}

static __inline__ PadSample *ring_get_back(PadRing *r, u32 back) {
    u32 count = ring_count(r);
    if (count < back) {
        return NULL;
    }
    {
        u32 idx = back + 1;
        u32 pos;
        if (r->tail < idx) {
            pos = r->capacity - (idx - r->tail);
        } else {
            pos = r->tail - idx;
        }
        return &RE2_PTR_GET(r->buf, PadSample)[pos];
    }
}

static __inline__ u16 pad_btn_at(PadHandle *p, u32 back, u16 mask) {
    PadSample *s = ring_get_back(RE2_PTR_GET(p->ring, PadRing), back);
    return (s == NULL) ? 0 : (s->buttons & mask);
}

static __inline__ u32 btn_held(PadHandle *p, u16 mask) {
    u32 n = 0;
    while (1) {
        if (pad_btn_at(p, n, mask) == 0) {
            break;
        }
        n++;
    }
    return n;
}

static __inline__ u32 pad_btn_at_u32(PadHandle *p, u32 back, u32 mask) {
    PadSample *s = ring_get_back(RE2_PTR_GET(p->ring, PadRing), back);
    return (s == NULL) ? 0 : (s->buttons & mask);
}

static __inline__ u32 btn_held_u32(PadHandle *p, u16 mask) {
    u32 m = mask;
    u32 n = 0;
    while (1) {
        if (pad_btn_at_u32(p, n, m) == 0) {
            break;
        }
        n++;
    }
    return n;
}

static __inline__ s8 get_stick_x(PadHandle *p) {
    PadSample *s = ring_get_back(RE2_PTR_GET(p->ring, PadRing), 0);
    if (s != NULL) {
        return s->stick_x;
    }
    return 0;
}

static __inline__ s8 get_stick_y(PadHandle *p) {
    PadSample *s = ring_get_back(RE2_PTR_GET(p->ring, PadRing), 0);
    if (s != NULL) {
        return s->stick_y;
    }
    return 0;
}

void pad_ctrl_poll_ring_samples(void) {
    u16 bits = 0;
    PadHandle *pad;
    s32 stick_bits;

    pad_ring_poll_all(RE2_PTR(void, g_pad_ring_mgr));
    pad = pad_ring_get_port(RE2_PTR(void, g_pad_ring_mgr), 0);
    if (pad == NULL) {
        return;
    }

    if ((g_pad_menu_mode_stack & 1) || (g_msg_choice_input_active != 0)) {
        if (k_pad_dpad_emulate_enabled != 0) {
            if (btn_held(pad, L_JPAD) != 0) {
                bits |= PS1_BTN_LEFT;
            }
            if (btn_held(pad, R_JPAD) != 0) {
                bits |= PS1_BTN_RIGHT;
            }
            if (btn_held(pad, U_JPAD) != 0) {
                bits |= PS1_BTN_UP;
            }
            if (btn_held(pad, D_JPAD) != 0) {
                bits |= PS1_BTN_DOWN;
            }
        }
#if defined(__mips__) || defined(_MIPS_SZPTR)
        if (get_stick_y(pad) > PAD_P1_STICK_THRESH) {
            bits |= PS1_BTN_UP;
        }
        if (get_stick_y(pad) < -PAD_P1_STICK_THRESH) {
            bits |= PS1_BTN_DOWN;
        }
        if (get_stick_x(pad) > PAD_P1_STICK_THRESH) {
            bits |= PS1_BTN_RIGHT;
        }
        if (get_stick_x(pad) < -PAD_P1_STICK_THRESH) {
            bits |= PS1_BTN_LEFT;
        }
#else
        {
            s8 sy = get_stick_y(pad);
            s8 sx = get_stick_x(pad);
            s32 prev = g_pad_stick_dir_held;
            if (sy > ((prev & PS1_BTN_UP) ? PAD_P1_STICK_RELEASE : PAD_P1_STICK_THRESH)) {
                bits |= PS1_BTN_UP;
            }
            if (sy < -((prev & PS1_BTN_DOWN) ? PAD_P1_STICK_RELEASE : PAD_P1_STICK_THRESH)) {
                bits |= PS1_BTN_DOWN;
            }
            if (sx > ((prev & PS1_BTN_RIGHT) ? PAD_P1_STICK_RELEASE : PAD_P1_STICK_THRESH)) {
                bits |= PS1_BTN_RIGHT;
            }
            if (sx < -((prev & PS1_BTN_LEFT) ? PAD_P1_STICK_RELEASE : PAD_P1_STICK_THRESH)) {
                bits |= PS1_BTN_LEFT;
            }
        }
#endif
        g_msg_choice_input_active = 0;
    } else {
        ((GameStatePadUpdate *)g_game_state)->p1_stick_x = get_stick_x(pad);
        ((GameStatePadUpdate *)g_game_state)->p1_stick_y = get_stick_y(pad);
        if (k_pad_dpad_emulate_enabled != 0) {
            if (btn_held(pad, L_JPAD) != 0) {
                ((GameStatePadUpdate *)g_game_state)->p1_stick_x = (((Re2GameState *)g_game_state)->control_mode < 2U) ? -PAD_P1_DPAD_EMU_FAST : -PAD_P1_DPAD_EMU_SLOW;
            }
            if (btn_held(pad, R_JPAD) != 0) {
                ((GameStatePadUpdate *)g_game_state)->p1_stick_x = (((Re2GameState *)g_game_state)->control_mode < 2U) ? PAD_P1_DPAD_EMU_FAST : PAD_P1_DPAD_EMU_SLOW;
            }
            if (btn_held(pad, U_JPAD) != 0) {
                ((GameStatePadUpdate *)g_game_state)->p1_stick_y = PAD_P1_DPAD_EMU_SLOW;
            }
            if (btn_held(pad, D_JPAD) != 0) {
                ((GameStatePadUpdate *)g_game_state)->p1_stick_y = -PAD_P1_DPAD_EMU_SLOW;
            }
        }
    }

    stick_bits = 0;
#if defined(__mips__) || defined(_MIPS_SZPTR)
    if (get_stick_y(pad) > PAD_P1_STICK_THRESH) {
        stick_bits |= PS1_BTN_UP;
    }
    if (get_stick_y(pad) < -PAD_P1_STICK_THRESH) {
        stick_bits |= PS1_BTN_DOWN;
    }
    if (get_stick_x(pad) > PAD_P1_STICK_THRESH) {
        stick_bits |= PS1_BTN_RIGHT;
    }
    if (get_stick_x(pad) < -PAD_P1_STICK_THRESH) {
        stick_bits |= PS1_BTN_LEFT;
    }
#else
    {
        s8 sy = get_stick_y(pad);
        s8 sx = get_stick_x(pad);
        s32 prev = g_pad_stick_dir_held;
        if (sy > ((prev & PS1_BTN_UP) ? PAD_P1_STICK_RELEASE : PAD_P1_STICK_THRESH)) {
            stick_bits |= PS1_BTN_UP;
        }
        if (sy < -((prev & PS1_BTN_DOWN) ? PAD_P1_STICK_RELEASE : PAD_P1_STICK_THRESH)) {
            stick_bits |= PS1_BTN_DOWN;
        }
        if (sx > ((prev & PS1_BTN_RIGHT) ? PAD_P1_STICK_RELEASE : PAD_P1_STICK_THRESH)) {
            stick_bits |= PS1_BTN_RIGHT;
        }
        if (sx < -((prev & PS1_BTN_LEFT) ? PAD_P1_STICK_RELEASE : PAD_P1_STICK_THRESH)) {
            stick_bits |= PS1_BTN_LEFT;
        }
    }
#endif
    g_pad_stick_dir_pressed = (g_pad_stick_dir_held ^ stick_bits) & stick_bits;
    g_pad_stick_dir_held = stick_bits;

    if (btn_held(pad, L_TRIG) != 0) {
        n64_sched_reset_all_prof();
    }
    if (btn_held(pad, START_BUTTON) != 0) {
        bits |= PS1_BTN_CIRCLE;
    }
    if (btn_held(pad, A_BUTTON) != 0) {
        bits |= PS1_BTN_CROSS;
    }
    if (btn_held(pad, B_BUTTON) != 0) {
        bits |= PS1_BTN_TRI_SQR;
    }
    if (btn_held(pad, U_CBUTTONS) != 0) {
        bits |= PS1_BTN_SELECT;
    }
    if (btn_held(pad, D_CBUTTONS) != 0) {
        bits |= PS1_BTN_L1;
    }
    if (btn_held(pad, L_CBUTTONS) != 0) {
        bits |= PS1_BTN_R2;
    }
    if (btn_held(pad, R_TRIG) != 0) {
        bits |= PS1_BTN_R1;
    }
    if (btn_held(pad, L_TRIG) != 0) {
        bits |= PS1_BTN_L2;
    }
    if (btn_held(pad, Z_TRIG) != 0) {
        bits |= PS1_BTN_CROSS;
    }

    ((GameStatePadUpdate *)g_game_state)->p1_btn_lo = ~bits;
    ((GameStatePadUpdate *)g_game_state)->p1_btn_hi = ~(bits >> 8);

    pad = pad_ring_get_port(RE2_PTR(void, g_pad_ring_mgr), 1);
    if (pad != NULL) {
        bits = 0;
        if (get_stick_y(pad) > PAD_P2_STICK_THRESH) {
            bits |= PS1_BTN_UP;
        }
        if (get_stick_y(pad) < -PAD_P2_STICK_THRESH) {
            bits |= PS1_BTN_DOWN;
        }
        if (get_stick_x(pad) > PAD_P2_STICK_THRESH) {
            bits |= PS1_BTN_RIGHT;
        }
        if (get_stick_x(pad) < -PAD_P2_STICK_THRESH) {
            bits |= PS1_BTN_LEFT;
        }
        if (btn_held(pad, L_CBUTTONS) != 0) {
            bits |= PS1_BTN_SQUARE;
        }
        if (btn_held_u32(pad, R_CBUTTONS) != 0) {
            bits |= PS1_BTN_CIRCLE;
        }
        if (btn_held(pad, U_CBUTTONS) != 0) {
            bits |= PS1_BTN_TRIANGLE;
        }
        if (btn_held(pad, D_CBUTTONS) != 0) {
            bits |= PS1_BTN_CROSS;
        }
        if (btn_held(pad, START_BUTTON) != 0) {
            bits |= PS1_BTN_START;
        }
        if (btn_held(pad, B_BUTTON) != 0) {
            bits |= PS1_BTN_SELECT;
        }
        if (btn_held(pad, R_TRIG) != 0) {
            bits |= PS1_BTN_R1;
        }
        ((GameStatePadUpdate *)g_game_state)->p2_btn_lo = ~bits;
        ((GameStatePadUpdate *)g_game_state)->p2_btn_hi = ~(bits >> 8);
        ((GameStatePadUpdate *)g_game_state)->p2_stick_x = get_stick_x(pad);
        ((GameStatePadUpdate *)g_game_state)->p2_stick_y = get_stick_y(pad);
    }
}

void pad_ctrl_update_state(void) {
    u8 i;
    u32 raw;
    u32 trg;

    if (!(((GameStatePadUpdate *)g_game_state)->sys_flags & PAD_SYS_DEMO_MODE) && !(((GameStatePadUpdate *)g_game_state)->game_flags & PAD_GAME_NO_RUMBLE)) {
        g_n64_sched_rumble_duty[0] = pad_rumble_step_queue((RumbleStepSlot *)g_pad_rumble_small_queue);
        g_n64_sched_rumble_duty[1] = pad_rumble_step_queue((RumbleStepSlot *)g_pad_rumble_large_queue);
    } else {
        g_n64_sched_rumble_duty[1] = 0;
        g_n64_sched_rumble_duty[0] = 0;
    }

    ((GameStatePadUpdate *)g_game_state)->raw_trig.l = ((GameStatePadUpdate *)g_game_state)->raw_held.l;
    pad_ctrl_poll_ring_samples();

    if (!(((GameStatePadUpdate *)g_game_state)->sys_flags & PAD_SYS_DEMO_MODE)) {
        ((GameStatePadUpdate *)g_game_state)->raw_held.l = ~((((GameStatePadUpdate *)g_game_state)->p2_btn_hi << 24) + (((GameStatePadUpdate *)g_game_state)->p2_btn_lo << 16) + (((GameStatePadUpdate *)g_game_state)->p1_btn_hi << 8) | ((GameStatePadUpdate *)g_game_state)->p1_btn_lo);
    } else {
        raw = ~((((GameStatePadUpdate *)g_game_state)->p2_btn_hi << 24) + (((GameStatePadUpdate *)g_game_state)->p2_btn_lo << 16) + (((GameStatePadUpdate *)g_game_state)->p1_btn_hi << 8) | ((GameStatePadUpdate *)g_game_state)->p1_btn_lo);
        ((GameStatePadUpdate *)g_game_state)->raw_held.l = raw;
        if ((((((GameStatePadUpdate *)g_game_state)->raw_trig.l ^ raw) & raw) & PS1_BTN_CIRCLE) || ((GameStatePadUpdate *)g_game_state)->demo_frame_idx >= g_gameloop_ctrl.demo_max_frames) {
            if (((GameStatePadUpdate *)g_game_state)->sys_flags & PAD_SYS_DEMO_PLAYBACK) {
                if (((GameStatePadUpdate *)g_game_state)->demo_frame_idx < g_gameloop_ctrl.demo_max_frames) {
                    ((Re2ScreenFadeCtrl *)g_screen_fade_ctrl)->demo_fast_fade = 1;
                }
                ((GameStatePadUpdate *)g_game_state)->raw_held.l = 0;
                ((GameStatePadUpdate *)g_game_state)->demo_frame_idx = g_gameloop_ctrl.demo_max_frames + 1;
            } else {
                ((GameStatePadUpdate *)g_game_state)->sys_flags |= PAD_SYS_DEMO_DONE;
            }
            g_msg_work.msg_status = 0;
            g_msg_work.demo_flag1 = 0;
            g_msg_work.demo_flag2 = 0;
            g_msg_work.msg_item_id = 0;
        } else if (((GameStatePadUpdate *)g_game_state)->sys_flags & PAD_SYS_DEMO_PLAYBACK) {
            ((GameStatePadUpdate *)g_game_state)->p1_stick_x = 0;
            ((GameStatePadUpdate *)g_game_state)->p1_stick_y = 0;
            ((GameStatePadUpdate *)g_game_state)->raw_held.l = g_gameloop_ctrl.demo_inputs[((GameStatePadUpdate *)g_game_state)->demo_frame_idx++];
        }
    }

    ((GameStatePadUpdate *)g_game_state)->mapped_prev = ((GameStatePadUpdate *)g_game_state)->mapped_held;
    ((GameStatePadUpdate *)g_game_state)->mapped_held = 0;
    i = PAD_REMAP_BIT_COUNT;
    do {
        i--;
        if (((GameStatePadUpdate *)g_game_state)->raw_held.l & k_pad_btn_remap_table[i]) {
            ((GameStatePadUpdate *)g_game_state)->mapped_held |= (1 << i);
        }
    } while (i != 0);

    if (((GameStatePadUpdate *)g_game_state)->status_flags & PAD_STATUS_INPUT_LOCK) {
        g_pad_input_lock_mask_prev = ((GameStatePadUpdate *)g_game_state)->status_flags;
        ((GameStatePadUpdate *)g_game_state)->p1_stick_x = 0;
        ((GameStatePadUpdate *)g_game_state)->p1_stick_y = 0;
        ((GameStatePadUpdate *)g_game_state)->mapped_held &= PAD_LOCKED_ALLOW_MASK;
    } else if (g_pad_input_lock_mask_prev & PAD_STATUS_INPUT_LOCK) {
        g_pad_input_lock_mask_prev = 0;
        ((GameStatePadUpdate *)g_game_state)->p1_stick_x = 0;
        ((GameStatePadUpdate *)g_game_state)->p1_stick_y = 0;
        ((GameStatePadUpdate *)g_game_state)->mapped_prev = ((GameStatePadUpdate *)g_game_state)->mapped_held;
    }

    ((GameStatePadUpdate *)g_game_state)->raw_trig.l = (((GameStatePadUpdate *)g_game_state)->raw_trig.l ^ ((GameStatePadUpdate *)g_game_state)->raw_held.l) & ((GameStatePadUpdate *)g_game_state)->raw_held.l;
    ((GameStatePadUpdate *)g_game_state)->mapped_trig = (((GameStatePadUpdate *)g_game_state)->mapped_prev ^ ((GameStatePadUpdate *)g_game_state)->mapped_held) & ((GameStatePadUpdate *)g_game_state)->mapped_held;
    ((GameStatePadUpdate *)g_game_state)->p1_raw_held = ((GameStatePadUpdate *)g_game_state)->raw_held.w.l;
    ((GameStatePadUpdate *)g_game_state)->p2_raw_held = ((GameStatePadUpdate *)g_game_state)->raw_held.l >> 16;
    ((GameStatePadUpdate *)g_game_state)->p2_raw_trig = ((GameStatePadUpdate *)g_game_state)->raw_trig.l >> 16;
    ((GameStatePadUpdate *)g_game_state)->p1_raw_trig = ((GameStatePadUpdate *)g_game_state)->raw_trig.w.l;
#if !defined(__mips__) && !defined(_MIPS_SZPTR)
    /* Mirror P1 low u16 into upper u16 of raw_trig (+0x1825A) so BE u16 readers
     * at g_game_state+0x1825A see P1's edge-triggered buttons on little-endian. */
    ((GameStatePadUpdate *)g_game_state)->raw_trig.w.h = ((GameStatePadUpdate *)g_game_state)->raw_trig.w.l;
#endif

    if (((GameStatePadUpdate *)g_game_state)->raw_trig.l & ((Re2ScreenFadeCtrl *)g_screen_fade_ctrl)->repeat_mask) {
        g_pad_key_repeat_timer = ((Re2ScreenFadeCtrl *)g_screen_fade_ctrl)->repeat_delay;
    } else {
        if (g_pad_key_repeat_timer != 0) {
            if (((GameStatePadUpdate *)g_game_state)->raw_held.l & ((Re2ScreenFadeCtrl *)g_screen_fade_ctrl)->repeat_mask) {
                g_pad_key_repeat_timer--;
            }
            ((GameStatePadUpdate *)g_game_state)->sys_flags &= S32_MAX_VAL;
            return;
        }
        g_pad_key_repeat_timer = ((Re2ScreenFadeCtrl *)g_screen_fade_ctrl)->repeat_rate;
    }
    ((GameStatePadUpdate *)g_game_state)->sys_flags |= S32_SIGN_BIT;
}

void pad_ctrl_set_repeat_config(s32 repeat_mask, s16 repeat_cfg) {
    Re2ScreenFadeCtrl *p = (Re2ScreenFadeCtrl *)g_screen_fade_ctrl;
    p->repeat_mask = repeat_mask;
#if defined(__mips__) || defined(_MIPS_SZPTR)
    *(s16 *)&p->repeat_delay = repeat_cfg;
#else
    p->repeat_delay = (u8)((u16)repeat_cfg >> 8);
    p->repeat_rate = (u8)((u16)repeat_cfg & BYTE_MASK);
#endif
}

void pad_rumble_add_small(s32 duration, s32 delay) {
    RumbleSmallSlot *p;
    g_pad_rumble_active_flag = 1;
    if ((pad_rumble_count_active((u8 *)g_pad_rumble_small_queue) < RUMBLE_QUEUE_CAP_U) && (duration != 0)) {
        RE2_PTR_SET(g_pad_rumble_small_cur_slot, void, pad_rumble_alloc_slot((u8 *)g_pad_rumble_small_queue));
        RE2_PTR_GET(g_pad_rumble_small_cur_slot, RumbleSmallSlot)->active = 1;
        p = RE2_PTR_GET(g_pad_rumble_small_cur_slot, RumbleSmallSlot);
        p->duty = (duration != 0);
        p->duration = duration;
        RE2_PTR_GET(g_pad_rumble_small_cur_slot, RumbleSmallSlot)->delay = delay;
        RE2_PTR_GET(g_pad_rumble_small_cur_slot, RumbleSmallSlot)->ramp_step = 0;
    }
}

void pad_rumble_add_large(s32 duration, s32 duty, s32 delay) {
    RumbleLargeSlot *p;
    g_pad_rumble_active_flag = 1;
    if ((pad_rumble_count_active((u8 *)g_pad_rumble_large_queue) < RUMBLE_QUEUE_CAP_U) && (duration != 0)) {
        RE2_PTR_SET(g_pad_rumble_large_cur_slot, void, pad_rumble_alloc_slot((u8 *)g_pad_rumble_large_queue));
        RE2_PTR_GET(g_pad_rumble_large_cur_slot, RumbleLargeSlot)->active = 1;
        p = RE2_PTR_GET(g_pad_rumble_large_cur_slot, RumbleLargeSlot);
        p->duty = duty;
        p->duration = duration;
        RE2_PTR_GET(g_pad_rumble_large_cur_slot, RumbleLargeSlot)->delay = delay;
        RE2_PTR_GET(g_pad_rumble_large_cur_slot, RumbleLargeSlot)->ramp_step = 0;
    }
}

void pad_rumble_add_ramp(s32 duration, s32 start_duty, s32 end_duty, s32 delay) {
    g_pad_rumble_active_flag = 1;
    if (pad_rumble_count_active((u8 *)g_pad_rumble_large_queue) < RUMBLE_QUEUE_CAP_U && duration != 0) {
        RE2_PTR_SET(g_pad_rumble_large_cur_slot, void, pad_rumble_alloc_slot((u8 *)g_pad_rumble_large_queue));
        RE2_PTR_GET(g_pad_rumble_large_cur_slot, RumbleRampSlot)->active = 1;
        RE2_PTR_GET(g_pad_rumble_large_cur_slot, RumbleRampSlot)->duration = duration;
        RE2_PTR_GET(g_pad_rumble_large_cur_slot, RumbleRampSlot)->delay = delay;
        RE2_PTR_GET(g_pad_rumble_large_cur_slot, RumbleRampSlot)->ramp_accum = start_duty << RUMBLE_RAMP_SHIFT;
        RE2_PTR_GET(g_pad_rumble_large_cur_slot, RumbleRampSlot)->ramp_step = ((end_duty - start_duty) << RUMBLE_RAMP_SHIFT) / duration;
    }
}

void pad_rumble_reset_all(void) {
    RumbleStepSlot *large_slot;
    RumbleStepSlot *small_slot;
    u32 idx;

    idx = 0;
    large_slot = g_pad_rumble_large_queue;
    small_slot = g_pad_rumble_small_queue;
    do {
        small_slot->active = 0;
        large_slot->active = 0;
        large_slot += 1;
        idx += 1;
        small_slot += 1;
    } while (idx < RUMBLE_QUEUE_RESET_CNT);
    RE2_PTR_SET(g_pad_rumble_small_cur_slot, void, g_pad_rumble_small_queue);
    RE2_PTR_SET(g_pad_rumble_large_cur_slot, void, g_pad_rumble_large_queue);
    g_n64_sched_rumble_duty[1] = 0;
    g_n64_sched_rumble_duty[0] = 0;
}

u8 pad_rumble_step_queue(RumbleStepSlot *slot) {
    u8 max_val = 0;
    u32 i;

    for (i = 0; i < RUMBLE_QUEUE_CAP; i++, slot++) {
        if (slot->active != 0) {
            if (slot->delay != 0) {
                slot->delay--;
            } else {
                slot->duration--;
                if (slot->duration == 0) {
                    slot->active = 0;
                }
                if (slot->ramp_step != 0) {
                    slot->ramp_accum += slot->ramp_step;
                    slot->duty = slot->ramp_accum >> RUMBLE_RAMP_SHIFT;
                }
                if (max_val < slot->duty) {
                    max_val = slot->duty;
                }
            }
        }
    }
    return max_val;
}

u8 *pad_rumble_alloc_slot(u8 *queue) {
    u32 i;

    for (i = 0; i < RUMBLE_QUEUE_CAP_U; i++) {
        if (*queue == 0) {
            break;
        }
        queue += RUMBLE_SLOT_STRIDE;
    }
    return queue;
}

u32 pad_rumble_count_active(u8 *queue) {
    u32 active_count;
    u32 idx;
    u8 *slot;

    slot = queue;
    active_count = 0;
    idx = 0;
    do {
        if (*slot != 0) {
            active_count += 1;
        }
        idx += 1;
        slot += RUMBLE_SLOT_STRIDE;
    } while (idx < RUMBLE_QUEUE_CAP_U);
    return active_count;
}
