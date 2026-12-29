/* Merged Pure-C TU: ovl01/game/ovl01_mod_150 (10 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 stick_x;
    u8 stick_y;
    u16 buttons;
} PadSample;
typedef struct {
    u32 capacity;
    PadSample *buf;
    u32 head;
    u32 tail;
} PadRing;
typedef struct {
    PadRing *ring;
} PadHandle;
typedef struct {
    u8 pad_0[0x1820E];
    u8 f_1820E;
    u8 f_1820F;
    u8 f_18210;
    u8 f_18211;
    u8 pad_18212[0x18232 - 0x18212];
    u8 f_18232;
    u8 f_18233;
    u8 f_18234;
    u8 f_18235;
    u8 pad_18236[0x2148E - 0x18236];
    u8 f_2148E;
} S_800c76b0;
typedef union {
    u32 l;
    struct {
        u16 h;
        u16 l;
    } w;
} U32Split;
typedef struct {
    u8 pad0[0x1820E];
    u8 f1820E;
    u8 f1820F;
    s8 f18210;
    s8 f18211;
    u8 pad18212[0x20];
    u8 f18232;
    u8 f18233;
    u8 pad18234[0x20];
    U32Split f18254;
    U32Split f18258;
    u16 f1825C;
    u16 f1825E;
    u16 f18260;
    u16 f18262;
    u32 f18264;
    u32 f18268;
    u32 f1826C;
    u8 pad18270[0x17CC];
    u32 f19A3C;
    u8 pad19A40[0x1C];
    u32 f19A5C;
    u32 f19A60;
    u8 pad19A64[0x74F2];
    u16 f20F56;
} GlobalC76B0;
typedef struct {
    u8 pad0[0xD00C];
    u8 fD00C;
    u8 fD00D;
    u8 fD00E;
    u8 fD00F;
} GlobalFE288;
typedef struct {
    u8 pad0[0x7C];
    u16 f7C;
    u8 pad7E[8];
    u16 f86[1];
} Struct131780;
typedef struct {
    u8 pad0[8];
    u32 f8;
    u8 fC;
    u8 fD;
    u8 padE[0xC1];
    u8 fCF;
} StructE9174;
typedef struct {
    u8 pad[8];
    s32 unk8;
    s16 unkC;
} Struct_800e9174;
typedef struct {
    s8 unk0;
    s8 unk1;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} S_8010bfa0;
typedef struct GlobalStruct_D_8010bfa4 {
    u8 f_0x0;
    s8 f_0x1;
    u16 f_0x2;
    s16 f_0x4;
    u16 f_0x6;
    u16 f_0x8;
} GlobalStruct_D_8010bfa4;
typedef struct {
    s8 f0;
    u8 pad1;
    s16 f2;
    s16 f4;
    s16 f6;
    s16 f8;
} S_bfa4;
typedef struct {
    u8 unk0;
    u8 pad[9];
} S_10;
typedef struct {
    u8 f00;
    u8 f01;
    u16 f02;
    u16 f04;
    s16 f06;
    u16 f08;
} S52e58;

extern s32 g_msg_choice_input_active;
extern s32 g_pad_ring_mgr;
extern s32 g_pad_menu_mode_stack;
extern s32 k_pad_dpad_emulate_enabled;
extern s32 g_pad_stick_dir_pressed;
extern s32 g_pad_stick_dir_held;
extern GlobalFE288 g_msg_work;
extern u16 k_pad_btn_remap_table[];
extern u32 g_pad_input_lock_mask_prev;
extern u8 g_pad_key_repeat_timer;
extern u8 g_n64_sched_rumble_duty[2];
extern Struct131780 g_gameloop_ctrl;
extern s32 g_pad_rumble_active_flag;

extern void pad_ring_poll_all(s32);
extern PadHandle *pad_ring_get_port(s32, u32);
extern void n64_sched_reset_all_prof(void);
u8 pad_rumble_step_queue(S52e58 *arg0);
u8 *pad_rumble_alloc_slot(u8 *arg0);
u32 pad_rumble_count_active(u8 *arg0);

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
        return &r->buf[pos];
    }
}

static __inline__ u16 pad_btn_at(PadHandle *p, u32 back, u16 mask) {
    PadSample *s = ring_get_back(p->ring, back);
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
    PadSample *s = ring_get_back(p->ring, back);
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
    PadSample *s = ring_get_back(p->ring, 0);
    if (s != NULL) {
        return s->stick_x;
    }
    return 0;
}

static __inline__ s8 get_stick_y(PadHandle *p) {
    PadSample *s = ring_get_back(p->ring, 0);
    if (s != NULL) {
        return s->stick_y;
    }
    return 0;
}

void pad_ctrl_poll_ring_samples(void) {
    extern S_800c76b0 g_game_state;

    u16 bits = 0;
    PadHandle *pad;
    s32 stick_bits;

    pad_ring_poll_all(g_pad_ring_mgr);
    pad = pad_ring_get_port(g_pad_ring_mgr, 0);
    if (pad == NULL) {
        return;
    }

    if ((g_pad_menu_mode_stack & 1) || (g_msg_choice_input_active != 0)) {
        if (k_pad_dpad_emulate_enabled != 0) {
            if (btn_held(pad, 0x200) != 0) {
                bits |= 0x8000;
            }
            if (btn_held(pad, 0x100) != 0) {
                bits |= 0x2000;
            }
            if (btn_held(pad, 0x800) != 0) {
                bits |= 0x1000;
            }
            if (btn_held(pad, 0x400) != 0) {
                bits |= 0x4000;
            }
        }
        if (get_stick_y(pad) > 40) {
            bits |= 0x1000;
        }
        if (get_stick_y(pad) < -40) {
            bits |= 0x4000;
        }
        if (get_stick_x(pad) > 40) {
            bits |= 0x2000;
        }
        if (get_stick_x(pad) < -40) {
            bits |= 0x8000;
        }
        g_msg_choice_input_active = 0;
    } else {
        g_game_state.f_18210 = get_stick_x(pad);
        g_game_state.f_18211 = get_stick_y(pad);
        if (k_pad_dpad_emulate_enabled != 0) {
            if (btn_held(pad, 0x200) != 0) {
                g_game_state.f_18210 = (g_game_state.f_2148E < 2U) ? -80 : -40;
            }
            if (btn_held(pad, 0x100) != 0) {
                g_game_state.f_18210 = (g_game_state.f_2148E < 2U) ? 80 : 40;
            }
            if (btn_held(pad, 0x800) != 0) {
                g_game_state.f_18211 = 40;
            }
            if (btn_held(pad, 0x400) != 0) {
                g_game_state.f_18211 = -40;
            }
        }
    }

    stick_bits = 0;
    if (get_stick_y(pad) > 40) {
        stick_bits |= 0x1000;
    }
    if (get_stick_y(pad) < -40) {
        stick_bits |= 0x4000;
    }
    if (get_stick_x(pad) > 40) {
        stick_bits |= 0x2000;
    }
    if (get_stick_x(pad) < -40) {
        stick_bits |= 0x8000;
    }
    g_pad_stick_dir_pressed = (g_pad_stick_dir_held ^ stick_bits) & stick_bits;
    g_pad_stick_dir_held = stick_bits;

    if (btn_held(pad, 0x20) != 0) {
        n64_sched_reset_all_prof();
    }
    if (btn_held(pad, 0x1000) != 0) {
        bits |= 0x20;
    }
    if (btn_held(pad, 0x8000) != 0) {
        bits |= 0x40;
    }
    if (btn_held(pad, 0x4000) != 0) {
        bits |= 0x90;
    }
    if (btn_held(pad, 8) != 0) {
        bits |= 0x100;
    }
    if (btn_held(pad, 4) != 0) {
        bits |= 4;
    }
    if (btn_held(pad, 2) != 0) {
        bits |= 2;
    }
    if (btn_held(pad, 0x10) != 0) {
        bits |= 8;
    }
    if (btn_held(pad, 0x20) != 0) {
        bits |= 1;
    }
    if (btn_held(pad, 0x2000) != 0) {
        bits |= 0x40;
    }

    g_game_state.f_1820F = ~bits;
    g_game_state.f_1820E = ~(bits >> 8);

    pad = pad_ring_get_port(g_pad_ring_mgr, 1);
    if (pad != NULL) {
        bits = 0;
        if (get_stick_y(pad) > 60) {
            bits |= 0x1000;
        }
        if (get_stick_y(pad) < -60) {
            bits |= 0x4000;
        }
        if (get_stick_x(pad) > 60) {
            bits |= 0x2000;
        }
        if (get_stick_x(pad) < -60) {
            bits |= 0x8000;
        }
        if (btn_held(pad, 2) != 0) {
            bits |= 0x80;
        }
        if (btn_held_u32(pad, 1) != 0) {
            bits |= 0x20;
        }
        if (btn_held(pad, 8) != 0) {
            bits |= 0x10;
        }
        if (btn_held(pad, 4) != 0) {
            bits |= 0x40;
        }
        if (btn_held(pad, 0x1000) != 0) {
            bits |= 0x800;
        }
        if (btn_held(pad, 0x4000) != 0) {
            bits |= 0x100;
        }
        if (btn_held(pad, 0x10) != 0) {
            bits |= 8;
        }
        g_game_state.f_18233 = ~bits;
        g_game_state.f_18232 = ~(bits >> 8);
        g_game_state.f_18234 = get_stick_x(pad);
        g_game_state.f_18235 = get_stick_y(pad);
    }
}

void pad_ctrl_update_state(void) {
    extern GlobalC76B0 g_game_state;
    extern StructE9174 g_screen_fade_ctrl;
    extern s32 g_pad_rumble_small_queue;
    extern s32 g_pad_rumble_large_queue;

    u8 i;
    u32 raw;
    u32 trg;

    if (!(g_game_state.f19A3C & 0x2000) && !(g_game_state.f19A5C & 0x8000)) {
        g_n64_sched_rumble_duty[0] = pad_rumble_step_queue(&g_pad_rumble_small_queue);
        g_n64_sched_rumble_duty[1] = pad_rumble_step_queue(&g_pad_rumble_large_queue);
    } else {
        g_n64_sched_rumble_duty[1] = 0;
        g_n64_sched_rumble_duty[0] = 0;
    }

    g_game_state.f18258.l = g_game_state.f18254.l;
    pad_ctrl_poll_ring_samples();

    if (!(g_game_state.f19A3C & 0x2000)) {
        g_game_state.f18254.l = ~((g_game_state.f18232 << 24) + (g_game_state.f18233 << 16) + (g_game_state.f1820E << 8) | g_game_state.f1820F);
    } else {
        raw = ~((g_game_state.f18232 << 24) + (g_game_state.f18233 << 16) + (g_game_state.f1820E << 8) | g_game_state.f1820F);
        g_game_state.f18254.l = raw;
        if ((((g_game_state.f18258.l ^ raw) & raw) & 0x20) || g_game_state.f20F56 >= g_gameloop_ctrl.f7C) {
            if (g_game_state.f19A3C & 0x40000000) {
                if (g_game_state.f20F56 < g_gameloop_ctrl.f7C) {
                    g_screen_fade_ctrl.fCF = 1;
                }
                g_game_state.f18254.l = 0;
                g_game_state.f20F56 = g_gameloop_ctrl.f7C + 1;
            } else {
                g_game_state.f19A3C |= 0x1000;
            }
            g_msg_work.fD00C = 0;
            g_msg_work.fD00D = 0;
            g_msg_work.fD00E = 0;
            g_msg_work.fD00F = 0;
        } else if (g_game_state.f19A3C & 0x40000000) {
            g_game_state.f18210 = 0;
            g_game_state.f18211 = 0;
            g_game_state.f18254.l = g_gameloop_ctrl.f86[g_game_state.f20F56++];
        }
    }

    g_game_state.f1826C = g_game_state.f18264;
    g_game_state.f18264 = 0;
    i = 16;
    do {
        i--;
        if (g_game_state.f18254.l & k_pad_btn_remap_table[i]) {
            g_game_state.f18264 |= (1 << i);
        }
    } while (i != 0);

    if (g_game_state.f19A60 & 0x01000000) {
        g_pad_input_lock_mask_prev = g_game_state.f19A60;
        g_game_state.f18210 = 0;
        g_game_state.f18211 = 0;
        g_game_state.f18264 &= 0x3C00;
    } else if (g_pad_input_lock_mask_prev & 0x01000000) {
        g_pad_input_lock_mask_prev = 0;
        g_game_state.f18210 = 0;
        g_game_state.f18211 = 0;
        g_game_state.f1826C = g_game_state.f18264;
    }

    g_game_state.f18258.l = (g_game_state.f18258.l ^ g_game_state.f18254.l) & g_game_state.f18254.l;
    g_game_state.f18268 = (g_game_state.f1826C ^ g_game_state.f18264) & g_game_state.f18264;
    g_game_state.f1825C = g_game_state.f18254.w.l;
    g_game_state.f18260 = g_game_state.f18254.l >> 16;
    g_game_state.f18262 = g_game_state.f18258.l >> 16;
    g_game_state.f1825E = g_game_state.f18258.w.l;

    if (g_game_state.f18258.l & g_screen_fade_ctrl.f8) {
        g_pad_key_repeat_timer = g_screen_fade_ctrl.fC;
    } else {
        if (g_pad_key_repeat_timer != 0) {
            if (g_game_state.f18254.l & g_screen_fade_ctrl.f8) {
                g_pad_key_repeat_timer--;
            }
            g_game_state.f19A3C &= 0x7FFFFFFF;
            return;
        }
        g_pad_key_repeat_timer = g_screen_fade_ctrl.fD;
    }
    g_game_state.f19A3C |= 0x80000000;
}

void pad_ctrl_set_repeat_config(s32 arg0, s16 arg1) {
    extern Struct_800e9174 g_screen_fade_ctrl;

    Struct_800e9174 *p = &g_screen_fade_ctrl;
    p->unk8 = arg0;
    p->unkC = arg1;
}

void pad_rumble_add_small(s32 arg0, s32 arg1) {
    extern S_8010bfa0 *g_pad_rumble_small_cur_slot;
    extern s32 g_pad_rumble_small_queue;

    S_8010bfa0 *p;
    g_pad_rumble_active_flag = 1;
    if ((pad_rumble_count_active(&g_pad_rumble_small_queue) < 0x20U) && (arg0 != 0)) {
        g_pad_rumble_small_cur_slot = pad_rumble_alloc_slot(&g_pad_rumble_small_queue);
        g_pad_rumble_small_cur_slot->unk0 = 1;
        p = g_pad_rumble_small_cur_slot;
        p->unk1 = (arg0 != 0);
        p->unk4 = arg0;
        g_pad_rumble_small_cur_slot->unk2 = arg1;
        g_pad_rumble_small_cur_slot->unk6 = 0;
    }
}

void pad_rumble_add_large(s32 arg0, s32 arg1, s32 arg2) {
    extern GlobalStruct_D_8010bfa4 *g_pad_rumble_large_cur_slot;
    extern s32 g_pad_rumble_large_queue;

    GlobalStruct_D_8010bfa4 *p;
    g_pad_rumble_active_flag = 1;
    if ((pad_rumble_count_active(&g_pad_rumble_large_queue) < 0x20U) && (arg0 != 0)) {
        g_pad_rumble_large_cur_slot = pad_rumble_alloc_slot(&g_pad_rumble_large_queue);
        g_pad_rumble_large_cur_slot->f_0x0 = 1;
        p = g_pad_rumble_large_cur_slot;
        p->f_0x1 = arg1;
        p->f_0x4 = arg0;
        g_pad_rumble_large_cur_slot->f_0x2 = arg2;
        g_pad_rumble_large_cur_slot->f_0x6 = 0;
    }
}

void pad_rumble_add_ramp(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern S_bfa4 *g_pad_rumble_large_cur_slot;
    extern s32 g_pad_rumble_large_queue;

    g_pad_rumble_active_flag = 1;
    if (pad_rumble_count_active(&g_pad_rumble_large_queue) < 0x20U && arg0 != 0) {
        g_pad_rumble_large_cur_slot = pad_rumble_alloc_slot(&g_pad_rumble_large_queue);
        g_pad_rumble_large_cur_slot->f0 = 1;
        g_pad_rumble_large_cur_slot->f4 = arg0;
        g_pad_rumble_large_cur_slot->f2 = arg3;
        g_pad_rumble_large_cur_slot->f8 = arg1 << 7;
        g_pad_rumble_large_cur_slot->f6 = ((arg2 - arg1) << 7) / arg0;
    }
}

void pad_rumble_reset_all(void) {
    extern S_10 *g_pad_rumble_small_cur_slot;
    extern S_10 *g_pad_rumble_large_cur_slot;
    extern S_10 g_pad_rumble_small_queue[];
    extern S_10 g_pad_rumble_large_queue[];

    S_10 *var_a0;
    S_10 *var_v1;
    u32 var_a1;

    var_a1 = 0;
    var_a0 = g_pad_rumble_large_queue;
    var_v1 = g_pad_rumble_small_queue;
    do {
        var_v1->unk0 = 0;
        var_a0->unk0 = 0;
        var_a0 += 1;
        var_a1 += 1;
        var_v1 += 1;
    } while (var_a1 < 0x21U);
    g_pad_rumble_small_cur_slot = g_pad_rumble_small_queue;
    g_pad_rumble_large_cur_slot = g_pad_rumble_large_queue;
    g_n64_sched_rumble_duty[1] = 0;
    g_n64_sched_rumble_duty[0] = 0;
}

u8 pad_rumble_step_queue(S52e58 *arg0) {
    u8 max_val = 0;
    u32 i;

    for (i = 0; i < 32; i++, arg0++) {
        if (arg0->f00 != 0) {
            if (arg0->f02 != 0) {
                arg0->f02--;
            } else {
                arg0->f04--;
                if (arg0->f04 == 0) {
                    arg0->f00 = 0;
                }
                if (arg0->f06 != 0) {
                    arg0->f08 += arg0->f06;
                    arg0->f01 = arg0->f08 >> 7;
                }
                if (max_val < arg0->f01) {
                    max_val = arg0->f01;
                }
            }
        }
    }
    return max_val;
}

u8 *pad_rumble_alloc_slot(u8 *arg0) {
    u32 i;

    for (i = 0; i < 0x20U; i++) {
        if (*arg0 == 0) {
            break;
        }
        arg0 += 0xA;
    }
    return arg0;
}

u32 pad_rumble_count_active(u8 *arg0) {
    u32 var_a1;
    u32 var_v1;
    u8 *var_a0;

    var_a0 = arg0;
    var_a1 = 0;
    var_v1 = 0;
    do {
        if (*var_a0 != 0) {
            var_a1 += 1;
        }
        var_v1 += 1;
        var_a0 += 0xA;
    } while (var_v1 < 0x20U);
    return var_a1;
}
