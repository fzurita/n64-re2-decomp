/* Merged Pure-C TU: ovl01/game/ovl01_mod_084 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef enum N64SchedProfOp {
    N64_PROF_OP_RESET = 0,
    N64_PROF_OP_START = 1,
    N64_PROF_OP_END   = 2
} N64SchedProfOp;

typedef enum N64SchedEventMsg {
    N64_SCHED_MSG_POLL_SI        = 0,
    N64_SCHED_MSG_SP_DONE        = 1,
    N64_SCHED_MSG_DP_DONE        = 2,
    N64_SCHED_MSG_RETRACE        = 3,
    N64_SCHED_MSG_SI_DONE        = 4,
    N64_SCHED_MSG_GFX_DEADLINE   = 5,
    N64_SCHED_MSG_AUDIO_DEADLINE = 6,
    N64_SCHED_MSG_PRENMI         = 8,
    N64_SCHED_MSG_WATCHDOG       = 15
} N64SchedEventMsg;

typedef enum N64SchedTaskId {
    N64_SCHED_TASK_GFX_0  = 0,
    N64_SCHED_TASK_GFX_1  = 1,
    N64_SCHED_TASK_GFX_2  = 2,
    N64_SCHED_TASK_GFX_3  = 3,
    N64_SCHED_TASK_AUDIO  = 4,
    N64_SCHED_TASK_CUSTOM = 11
} N64SchedTaskId;

typedef struct {
    u8 pad[0x38];
} SchedProfSlot;
typedef struct {
    u8 state;
    u8 pad[7];
    u64 t_start;
    u64 t_end;
    u64 t_sum;
    u64 t_min;
    u64 t_max;
    u32 count;
    u32 pad34;
} TimerSlot;
typedef struct {
    u8 raw[0x40];
} Task64;
typedef struct {
    u8 pad[4];
    u8 audio_state;
} SchedTaskStateRow;
typedef struct {
    u32 d[20];
} SchedViModeBlock;
typedef struct {
    u8 pad[0x12C];
    u32 f_12C;
} OSThread;
typedef struct {
    u32 f_0;
    void *f_4;
} Pair8;
typedef struct {
    u8 pad[0x1C];
    u32 h_start;
} ViModeHStart;
typedef struct {
    u8 pad0[0x30];
    u32 fld0_v_start;
    u8 pad34[0x10];
    u32 fld1_v_start;
} ViModeVStart;
typedef struct {
    u32 ctrl;
    u32 width;
    u32 burst;
    u32 vSync;
    u32 hSync;
    u32 leap;
    u32 hStart;
    u32 xScale;
    u32 vCurrent;
} OSViCommonRegs;
typedef struct {
    u32 origin;
    u32 yScale;
    u32 vStart;
    u32 vBurst;
    u32 vIntr;
} OSViFieldRegs;
typedef struct {
    u8 type;
    OSViCommonRegs comRegs;
    OSViFieldRegs fldRegs[2];
} OSViMode;

extern u8 g_n64_sched_custom_task_state;
extern u8 g_n64_sched_active_dp_task_id;
extern u8 g_n64_sched_active_sp_task_id;
extern s32 k_n64_sched_audio_thread_enabled;
extern s32 k_n64_sched_audio_high_prio_flag;
extern s32 g_n64_sched_audio_thread;
extern s32 g_n64_sched_worker_thread_0;
extern s32 g_n64_sched_worker_thread_1;
extern s32 g_n64sched_status_flags;
extern volatile s32 g_n64_sched_audio_task_submitted;
extern s32 g_n64sched_audio_done_mq;
extern s32 g_n64_sched_vi_swap_enabled;
extern u8 g_n64_sched_audio_step_state;
extern s32 g_n64_sched_audio_tick_mq;
extern volatile s32 g_n64_sched_last_retrace_wait;
extern s32 g_n64sched_retrace_mq;
extern s32 g_n64sched_fb_swap_mq;
extern volatile s32 g_n64_sched_gfx_task0_done_cnt;
extern s32 g_n64sched_gfx_task0_done_mq;
extern volatile s32 g_n64_sched_gfx_task1_done_cnt;
extern s32 g_n64sched_gfx_task1_done_mq;
extern s32 g_n64_sched_gfx_task2_done_cnt;
extern s32 g_n64sched_gfx_task2_done_mq;
extern volatile s32 g_n64_sched_gfx_task3_done_cnt;
extern s32 g_n64sched_gfx_task3_done_mq;
extern u8 g_n64_sched_vi_feature_flags;
extern SchedViModeBlock g_n64_sched_vi_mode_active;
extern s32 g_n64_sched_audio_paused;
extern s32 g_n64_sched_audio_deferred_ticks;
extern s32 osTvType;
extern s32 k_vi_mode_ntsc_lan1;
extern s32 k_vi_mode_mpal_lan1;
extern s32 g_boot_intro_thread_stack;
extern s32 g_sched_audio_thread_stack;
extern s32 g_sched_worker0_thread_stack;
extern s32 g_sched_worker1_thread_stack;
extern s32 g_sipak_thread_stack;
extern u8 g_n64_sched_yielded_sp_task_id;
extern u8 g_n64_sched_rumble_chan_toggle;
extern s32 k_n64_sched_timer5_cycles;
extern s32 k_n64_sched_timer6_cycles;
extern s32 k_n64_sched_timer15_cycles;
extern s32 k_n64_sched_timer6_enabled;
extern s32 k_n64_sched_timer5_enabled;
extern s32 g_n64_sched_dp_counters;
extern u8 g_n64_sched_rumble_duty[];
extern volatile s32 g_n64_sched_si_poll_pending;
extern s32 g_n64_sched_main_thread;
extern s32 g_n64_sched_sipak_thread;
extern s32 g_n64_sched_cont_pad_data;
extern Pair8 g_n64_sched_sipak_poll_req;
extern Pair8 g_n64_sched_sipak_poll_reply;
extern s32 g_fmvplay_display_mode;
extern s32 g_n64sched_gfx_deadline_timer;
extern s32 g_n64sched_audio_deadline_timer;
extern s32 g_n64sched_retrace_watchdog_timer;
extern s32 g_n64sched_event_mq;
extern s32 g_n64sched_fb_swap_msg_buf;
extern s32 g_n64sched_retrace_msg_buf;
extern s32 g_n64sched_gfx_task0_msg_buf;
extern s32 g_n64sched_gfx_task1_msg_buf;
extern s32 g_n64sched_gfx_task2_msg_buf;
extern s32 g_n64sched_audio_kick_msg_buf;
extern s32 g_n64sched_audio_done_msg_buf;
extern s32 g_n64sched_gfx_task3_msg_buf;
extern s32 g_sched_main_thread_stack;
extern s32 g_n64sched_event_msg_buf;
extern s32 g_os_tv_type;
extern OSViMode k_vi_mode_table[];
extern u8 k_n64_sched_vi_mode_ids[];
extern s32 g_n64_sched_vi_width;
extern s32 g_n64_sched_vi_height;
extern s32 g_n64_sched_vi_crop_left;
extern s32 g_n64_sched_vi_crop_top;
extern s32 g_n64_sched_vi_crop_right;
extern s32 g_n64_sched_vi_crop_bottom;

extern u64 osGetTime(void);
extern void osDpSetStatus(s32);
extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);
extern void osSpTaskLoad(void *);
extern void osSpTaskStartGo(void *);
extern void osWritebackDCacheAll(void);
extern void osSetThreadPri(void *, s32);
extern void osStopThread(void *);
extern s32 osViSetSpecialFeatures();
extern void osViSetMode(void *);
extern void osViSwapBuffer(s32);
extern void osContGetReadData(void *);
extern void osDpGetCounters(void *);
extern void osSetTimer(void *, s64, s64, void *, s32);
extern s32 osSpTaskYielded(void *);
extern void osStopTimer(void *);
extern void osViBlack(s32);
extern void osViSetEvent(void *, s32, s32);
extern void osViSetXScale(f32);
extern void osViSetYScale(f32);
extern void gfx_task_system_init(void *, void *, void *, void *);
extern void main_present_active_fb(void);
extern void main_present_fb_if_ready(void);
extern void boot_intro_main_entry(void);
extern void sipak_send_request_msg(void *);
extern void sipak_thread_main(void);
extern void sipak_request_rumble_pattern(s32, s32, s32, s32, s32);
extern void sipak_request_motor_stop(s32);
extern void romheap_init_audio_pool(void);
extern void fmvplay_step_vblank_pipeline(void);
extern void fmvplay_rsp_done_callback(void);
extern void sndSetActive(void);
extern s32 osSetEventMesg();
extern s32 osCreateViManager();
void n64_sched_prof_mark(s32 arg0, s32 arg1, s32 arg2);

void *n64_sched_get_prof_slot(s32 arg0, s32 arg1) {
    extern SchedProfSlot g_n64_sched_prof_slots[][3];

    return &g_n64_sched_prof_slots[arg0][arg1];
}

s32 n64_sched_u32_diff_wrap(u32 arg0, u32 arg1) {
    if (arg0 < arg1) {
        return arg1 - arg0;
    }
    return (0xFFFFFFFFU - arg0) + arg1 + 1;
}

void n64_sched_set_prof_limit(s32 arg0) {
    extern s32 g_n64_sched_prof_sample_limit;

    g_n64_sched_prof_sample_limit = arg0;
}

void n64_sched_reset_all_prof(void) {
    s32 i = 0;
    s32 j;

    while (1) {
        if (i >= 5) {
            break;
        }
        j = 0;
        do {
            n64_sched_prof_mark(i, j, 0);
            j++;
        } while (j < 3);
        i++;
    }
}

void n64_sched_prof_mark(s32 arg0, s32 arg1, s32 arg2) {
    extern TimerSlot g_n64_sched_prof_slots[16][3];
    extern u32 g_n64_sched_prof_sample_limit;

    u64 dt;

    if (arg1 == 3) {
        n64_sched_prof_mark(arg0, 1, arg2);
        n64_sched_prof_mark(arg0, 2, arg2);
    }

    switch (arg2) {
        case N64_PROF_OP_RESET:
            g_n64_sched_prof_slots[arg0][arg1].state = 1;
            break;
        case N64_PROF_OP_START:
            if (g_n64_sched_prof_slots[arg0][arg1].state == 1) {
                g_n64_sched_prof_slots[arg0][arg1].state = 2;
            }
            g_n64_sched_prof_slots[arg0][arg1].t_start = (osGetTime() * 64ULL) / 3000ULL;
            break;
        case N64_PROF_OP_END:
            g_n64_sched_prof_slots[arg0][arg1].t_end = (osGetTime() * 64ULL) / 3000ULL;
            dt = (s64)n64_sched_u32_diff_wrap((u32)g_n64_sched_prof_slots[arg0][arg1].t_start, (u32)g_n64_sched_prof_slots[arg0][arg1].t_end);
            if (g_n64_sched_prof_slots[arg0][arg1].state == 2) {
                g_n64_sched_prof_slots[arg0][arg1].t_sum = dt;
                g_n64_sched_prof_slots[arg0][arg1].count = 1;
                g_n64_sched_prof_slots[arg0][arg1].t_min = dt;
                g_n64_sched_prof_slots[arg0][arg1].t_max = dt;
                g_n64_sched_prof_slots[arg0][arg1].state = 0;
            } else if (g_n64_sched_prof_slots[arg0][arg1].count < g_n64_sched_prof_sample_limit) {
                g_n64_sched_prof_slots[arg0][arg1].t_sum += dt;
                if (g_n64_sched_prof_slots[arg0][arg1].t_max < dt) {
                    g_n64_sched_prof_slots[arg0][arg1].t_max = dt;
                }
                if (dt < g_n64_sched_prof_slots[arg0][arg1].t_min) {
                    g_n64_sched_prof_slots[arg0][arg1].t_min = dt;
                }
                g_n64_sched_prof_slots[arg0][arg1].count++;
            }
            break;
    }
}

void n64_sched_dispatch_rsp_task(void) {
    extern void *g_n64_sched_custom_sp_task;
    extern Task64 g_n64_sched_rsp_tasks[];

    extern u8 g_n64_sched_task_states[5];
    extern void *g_n64_sched_audio_sp_task;

    s32 mask = os_disable_interrupts();

    if (g_n64_sched_active_sp_task_id == 5) {
        os_enable_interrupts(mask);
        return;
    }
    {
        u8 s3;
        u8 a0 = 10;
        if (g_n64_sched_task_states[4] == 4) {
            a0 = 4;
        }
        if (g_n64_sched_custom_task_state == 4) {
            s3 = 11;
        } else if (g_n64_sched_task_states[3] == 4) {
            s3 = 3;
        } else if (g_n64_sched_task_states[0] == 4) {
            s3 = 0;
        } else if (g_n64_sched_task_states[1] == 4) {
            s3 = 1;
        } else if (g_n64_sched_task_states[2] == 4) {
            s3 = 2;
        } else {
            s3 = 10;
        }
        if (g_n64_sched_task_states[g_n64_sched_active_dp_task_id] == 4) {
            s3 = g_n64_sched_active_dp_task_id;
        }
        if (g_n64_sched_active_sp_task_id != 10) {
            os_enable_interrupts(mask);
            return;
        }
        {
            s32 id = s3;
            if (id == 11) {
                osSpTaskLoad(g_n64_sched_custom_sp_task);
                osSpTaskStartGo(g_n64_sched_custom_sp_task);
                g_n64_sched_custom_task_state = 6;
                g_n64_sched_active_sp_task_id = id;
            } else if (a0 != 10) {
                g_n64_sched_task_states[4] = 6;
                g_n64_sched_active_sp_task_id = 4;
                osWritebackDCacheAll();
                osSpTaskLoad(g_n64_sched_audio_sp_task);
                osSpTaskStartGo(g_n64_sched_audio_sp_task);
                n64_sched_prof_mark(a0, 1, 1);
            } else if (s3 != 10 && (g_n64_sched_active_dp_task_id == 10 || s3 == g_n64_sched_active_dp_task_id)) {
                Task64 *t;
                g_n64_sched_task_states[id] = 6;
                g_n64_sched_active_sp_task_id = id;
                osWritebackDCacheAll();
                t = &g_n64_sched_rsp_tasks[id];
                osSpTaskLoad(t);
                osSpTaskStartGo(t);
                n64_sched_prof_mark(id, 3, 1);
                g_n64_sched_active_dp_task_id = s3;
                osDpSetStatus(960);
            }
        }
    }
    os_enable_interrupts(mask);
}

void n64_sched_update_thread_prios(void) {
    extern s32 g_n64_sched_game_thread;
    extern void osStartThread(void *);

    if (k_n64_sched_audio_thread_enabled == 0) {
        osStopThread(&g_n64_sched_audio_thread);
    } else {
        osStartThread(&g_n64_sched_audio_thread);
    }
    if (k_n64_sched_audio_high_prio_flag != 0) {
        osSetThreadPri(&g_n64_sched_audio_thread, 0x1E);
        osSetThreadPri(&g_n64_sched_game_thread, 0x14);
        osSetThreadPri(&g_n64_sched_worker_thread_0, 0x15);
        osSetThreadPri(&g_n64_sched_worker_thread_1, 0x15);
    } else if (g_n64sched_status_flags & 8) {
        osSetThreadPri(&g_n64_sched_audio_thread, 0x1E);
        osSetThreadPri(&g_n64_sched_game_thread, 0x14);
        osSetThreadPri(&g_n64_sched_worker_thread_0, 0x15);
        osSetThreadPri(&g_n64_sched_worker_thread_1, 0x15);
    } else {
        osSetThreadPri(&g_n64_sched_game_thread, 0x1E);
        osSetThreadPri(&g_n64_sched_worker_thread_0, 0x1F);
        osSetThreadPri(&g_n64_sched_worker_thread_1, 0x1F);
        osSetThreadPri(&g_n64_sched_audio_thread, 0x14);
    }
}

void n64_sched_set_audio_cb(s32 arg0) {
    extern s32 g_n64_sched_audio_step_cb;

    g_n64_sched_audio_step_cb = arg0;
}

void n64_sched_clear_audio_cb(void) {
    extern s32 g_n64_sched_audio_step_cb;

    g_n64_sched_audio_step_cb = 0;
}

void n64_sched_submit_audio_task(s32 arg0) {
    extern s32 g_n64_sched_audio_sp_task;

    g_n64_sched_audio_sp_task = arg0;
    g_n64_sched_audio_task_submitted = 1;
}

void n64_sched_wait_audio_done(void) {
    extern s32 osRecvMesg();

    s32 sp10;

    osRecvMesg(&g_n64sched_audio_done_mq, &sp10, 1);
}

void n64_sched_set_vi_swap_enable(s32 arg0) {
    g_n64_sched_vi_swap_enabled = arg0;
}

void n64_sched_run_audio_step(void) {
    extern void osRecvMesg(void *, s32, s32);
    extern void (*g_n64_sched_audio_step_cb)(void);
    extern SchedTaskStateRow g_n64_sched_task_states;

    osRecvMesg(&g_n64_sched_audio_tick_mq, 0, 1);
    if (g_n64_sched_task_states.audio_state == 0) {
        g_n64_sched_audio_task_submitted = 0;
        n64_sched_prof_mark(4, 0, 1);
        g_n64_sched_audio_step_state = 4;
        g_n64_sched_task_states.audio_state = 1;
        if (g_n64_sched_audio_step_cb != NULL) {
            g_n64_sched_audio_step_cb();
        }
        g_n64_sched_task_states.audio_state = 4;
        if (g_n64_sched_audio_task_submitted == 0) {
            g_n64_sched_task_states.audio_state = 8;
        }
        g_n64_sched_audio_step_state = 0xA;
        n64_sched_dispatch_rsp_task();
        n64_sched_update_thread_prios();
        n64_sched_prof_mark(4, 0, 2);
    }
}

void n64_sched_audio_thread_entry(void) {
    do {
        n64_sched_run_audio_step();
    } while (1);
}

s32 n64_sched_wait_retrace(s32 arg0) {
    extern volatile s32 g_n64_sched_retrace_count;

    extern s32 osRecvMesg(void *, s32 *, s32);

    s32 sp10;
    s32 var_s0;

    if (arg0 == 1) {
        return 0;
    }
    if (arg0 < 0) {
        return g_n64_sched_retrace_count;
    }
    var_s0 = arg0;
    if (var_s0 == 0) {
        var_s0 = 1;
        g_n64_sched_last_retrace_wait = g_n64_sched_retrace_count;
    }
    do {
        osRecvMesg(&g_n64sched_retrace_mq, &sp10, 1);
    } while (sp10 < (var_s0 + g_n64_sched_last_retrace_wait));
    g_n64_sched_last_retrace_wait = g_n64_sched_retrace_count;
}

void n64_sched_wait_fb_swap(void) {
    extern s32 osRecvMesg();

    osRecvMesg(&g_n64sched_fb_swap_mq, 0, 1);
}

void n64_sched_wait_gfx_task0(void) {
    extern volatile s32 g_n64_sched_frame_submit_cnt;

    extern s32 osRecvMesg();

    while (1) {
        if (g_n64_sched_gfx_task0_done_cnt == g_n64_sched_frame_submit_cnt) {
            break;
        }
        osRecvMesg(&g_n64sched_gfx_task0_done_mq, &g_n64_sched_gfx_task0_done_cnt, 1);
    }
}

s32 n64_sched_wait_gfx_task1(s32 arg0) {
    extern volatile s32 g_n64_sched_frame_submit_cnt;

    extern s32 osRecvMesg();

    if (arg0 != 0) {
        return 0;
    }
    if (g_n64_sched_gfx_task1_done_cnt != g_n64_sched_frame_submit_cnt) {
        while (g_n64_sched_gfx_task1_done_cnt != g_n64_sched_frame_submit_cnt) {
            osRecvMesg(&g_n64sched_gfx_task1_done_mq, &g_n64_sched_gfx_task1_done_cnt, 1);
        }
    }
    return 1;
}

void n64_sched_wait_gfx_task2(s32 arg0) {
    extern s32 osRecvMesg(void *, s32 *, s32);
    extern s32 g_n64_sched_frame_submit_cnt;

    while (1) {
        if (g_n64_sched_gfx_task2_done_cnt == g_n64_sched_frame_submit_cnt + arg0) {
            return;
        }
        osRecvMesg(&g_n64sched_gfx_task2_done_mq, &g_n64_sched_gfx_task2_done_cnt, 1);
    }
}

void n64_sched_wait_gfx_task3(s32 arg0) {
    extern volatile s32 g_n64_sched_frame_submit_cnt;
    extern void osRecvMesg(void *, volatile void *, s32);

    while (1) {
        if (g_n64_sched_gfx_task3_done_cnt == g_n64_sched_frame_submit_cnt + arg0) {
            return;
        }
        osRecvMesg(&g_n64sched_gfx_task3_done_mq, &g_n64_sched_gfx_task3_done_cnt, 1);
    }
}

void n64_sched_reset_state(void) {
    extern u8 g_n64_sched_task_states[8];
    extern s32 g_n64_sched_retrace_count;

    g_n64_sched_task_states[0] = 8;
    g_n64_sched_task_states[1] = 8;
    g_n64_sched_task_states[2] = 8;
    g_n64_sched_task_states[3] = 8;
    g_n64_sched_task_states[6] = 8;
    g_n64_sched_task_states[4] = 0;
    g_n64_sched_task_states[5] = 0;
    g_n64_sched_retrace_count = 0;
    g_n64sched_status_flags |= 1;
    g_n64sched_status_flags &= ~2;
    g_n64sched_status_flags &= ~0x10;
    g_n64sched_status_flags &= ~0x20;
    g_n64_sched_vi_feature_flags &= 0xF7;
}

void n64_sched_apply_vi_features(void) {
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a0_4;

    var_a0 = 2;
    if (g_n64_sched_vi_feature_flags & 1) {
        var_a0 = 1;
    }
    osViSetSpecialFeatures(var_a0);
    var_a0_2 = 8;
    if (g_n64_sched_vi_feature_flags & 2) {
        var_a0_2 = 4;
    }
    osViSetSpecialFeatures(var_a0_2);
    var_a0_3 = 0x20;
    if (g_n64_sched_vi_feature_flags & 4) {
        var_a0_3 = 0x10;
    }
    osViSetSpecialFeatures(var_a0_3);
    var_a0_4 = 0x80;
    if (g_n64_sched_vi_feature_flags & 8) {
        var_a0_4 = 0x40;
    }
    osViSetSpecialFeatures(var_a0_4);
}

s32 n64_sched_is_busy(void) {
    return (g_n64sched_status_flags & 0x60) != 0;
}

void n64_sched_idle_spin_loop(void) {
    for (;;) {
    }
}

void n64_sched_commit_vi_and_swap(s32 arg0) {
    extern SchedViModeBlock g_n64_sched_vi_mode_pending;

    g_n64_sched_vi_mode_active = g_n64_sched_vi_mode_pending;
    osViSetMode(&g_n64_sched_vi_mode_active);
    n64_sched_apply_vi_features();
    if (g_n64_sched_vi_swap_enabled != 0) {
        osViSwapBuffer(arg0);
    }
}

void n64_sched_request_fb_swap(s32 arg0) {
    extern u8 g_n64_sched_task_states[8];

    s32 temp_s0;

    temp_s0 = os_disable_interrupts();
    if (g_n64_sched_task_states[1] == 2) {
        if (~g_n64sched_status_flags & 0x80) {
            g_n64_sched_task_states[1] = 3;
        } else {
            g_n64sched_status_flags |= 0x100;
        }
        n64_sched_commit_vi_and_swap(arg0);
    }
    os_enable_interrupts(temp_s0);
}

void n64_sched_signal_fb_swap(void) {
    extern u8 g_n64_sched_task_states[8];

    extern s32 osSendMesg(void *, s32, s32);

    s32 temp_a0;

    temp_a0 = os_disable_interrupts();
    if (g_n64_sched_task_states[1] != 3) {
        if (g_n64sched_status_flags & 0x100) {
            g_n64_sched_task_states[1] = 3;
            g_n64sched_status_flags &= ~0x100;
        }
        os_enable_interrupts(temp_a0);
        return;
    }
    os_enable_interrupts(temp_a0);
    osSendMesg(&g_n64sched_fb_swap_mq, 0, 0);
}

void n64_sched_submit_custom_task(s32 arg0, s32 arg1) {
    extern s32 g_n64_sched_custom_sp_task;

    g_n64_sched_custom_sp_task = arg0;
    if (arg1 != 0) {
        g_n64_sched_custom_task_state = 5;
        return;
    }
    g_n64_sched_custom_task_state = 4;
}

void n64_sched_set_audio_pause(s32 arg0) {
    extern s32 osSendMesg();

    s32 temp_v0;

    g_n64_sched_audio_paused = arg0;
    if ((arg0 == 0) && (g_n64_sched_audio_deferred_ticks != 0)) {
        do {
            osSendMesg(&g_n64_sched_audio_tick_mq, 0, 0);
            temp_v0 = g_n64_sched_audio_deferred_ticks - 1;
            g_n64_sched_audio_deferred_ticks = temp_v0;
        } while (temp_v0 != 0);
    }
}

void n64_sched_main_thread_entry(void) {
    extern s32 g_n64_sched_frame_submit_cnt;
    extern u8 g_n64_sched_rsp_tasks[][0x40];
    extern u8 g_n64_sched_task_states[];
    extern s32 g_n64_sched_retrace_count;
    extern OSThread g_n64_sched_game_thread;
    extern s32 osRecvMesg(void *, void *, s32);
    extern void osSendMesg(void *, s32, s32);

    extern void osCreateMesgQueue(void *, void *, s32);
    extern void osCreateThread(void *, s32, void (*)(void), s32, void *, s32);
    extern void osStartThread(void *);

    u32 msg;
    s32 saved;

    n64_sched_reset_state();
    romheap_init_audio_pool();
    gfx_task_system_init(g_n64_sched_rsp_tasks[0], g_n64_sched_rsp_tasks[1], g_n64_sched_rsp_tasks[2], g_n64_sched_rsp_tasks[3]);
    osViSetEvent(&g_n64sched_event_mq, 3, 1);
    osRecvMesg(&g_n64sched_event_mq, &msg, 1);
    osSendMesg(&g_n64sched_event_mq, 0, 0);
    osCreateMesgQueue(&g_n64sched_fb_swap_mq, &g_n64sched_fb_swap_msg_buf, 1);
    osCreateMesgQueue(&g_n64sched_retrace_mq, &g_n64sched_retrace_msg_buf, 1);
    osCreateMesgQueue(&g_n64sched_gfx_task0_done_mq, &g_n64sched_gfx_task0_msg_buf, 1);
    osCreateMesgQueue(&g_n64sched_gfx_task1_done_mq, &g_n64sched_gfx_task1_msg_buf, 1);
    osCreateMesgQueue(&g_n64sched_gfx_task3_done_mq, &g_n64sched_gfx_task3_msg_buf, 1);
    osCreateMesgQueue(&g_n64sched_gfx_task2_done_mq, &g_n64sched_gfx_task2_msg_buf, 1);
    g_n64_sched_game_thread.f_12C |= 0x400;
    osCreateThread(&g_n64_sched_game_thread, 2, boot_intro_main_entry, 0, &g_boot_intro_thread_stack, 0x1E);
    osStartThread(&g_n64_sched_game_thread);
    osSetTimer(&g_n64sched_retrace_watchdog_timer, (s64)k_n64_sched_timer15_cycles, 0, &g_n64sched_event_mq, 0xF);
    g_n64sched_status_flags &= ~0x80;
    osCreateMesgQueue(&g_n64_sched_audio_tick_mq, &g_n64sched_audio_kick_msg_buf, 0x14);
    osCreateMesgQueue(&g_n64sched_audio_done_mq, &g_n64sched_audio_done_msg_buf, 0x14);
    osCreateThread(&g_n64_sched_audio_thread, 3, n64_sched_audio_thread_entry, 0, &g_sched_audio_thread_stack, 0x14);
    if (k_n64_sched_audio_thread_enabled != 0) {
        osStartThread(&g_n64_sched_audio_thread);
    }
    osCreateThread(&g_n64_sched_worker_thread_0, 4, n64_sched_idle_spin_loop, 0, &g_sched_worker0_thread_stack, 0x1F);
    osCreateThread(&g_n64_sched_worker_thread_1, 5, n64_sched_idle_spin_loop, 0, &g_sched_worker1_thread_stack, 0x1F);
    osCreateThread(&g_n64_sched_sipak_thread, 8, sipak_thread_main, 0, &g_sipak_thread_stack, 0x32);
    osStartThread(&g_n64_sched_sipak_thread);
    g_n64_sched_sipak_poll_req.f_0 = 1;
    g_n64_sched_sipak_poll_req.f_4 = &g_n64_sched_sipak_poll_reply;
    g_n64_sched_sipak_poll_reply.f_0 = 4;
    g_n64_sched_sipak_poll_reply.f_4 = &g_n64sched_event_mq;

    while (1) {
        osRecvMesg(&g_n64sched_event_mq, &msg, 1);
        switch (msg) {
        case N64_SCHED_MSG_POLL_SI:
            saved = os_disable_interrupts();
            sipak_send_request_msg(&g_n64_sched_sipak_poll_req);
            os_enable_interrupts(saved);
            break;
        case N64_SCHED_MSG_WATCHDOG:
            g_n64_sched_si_poll_pending = 1;
            saved = os_disable_interrupts();
            g_n64sched_status_flags |= 0x80;
            os_enable_interrupts(saved);
            break;
        case N64_SCHED_MSG_GFX_DEADLINE:
            saved = os_disable_interrupts();
            g_n64sched_status_flags |= 1;
            n64_sched_dispatch_rsp_task();
            n64_sched_update_thread_prios();
            os_enable_interrupts(saved);
            break;
        case N64_SCHED_MSG_AUDIO_DEADLINE:
            saved = os_disable_interrupts();
            g_n64sched_status_flags |= 8;
            n64_sched_dispatch_rsp_task();
            n64_sched_update_thread_prios();
            os_enable_interrupts(saved);
            break;
        case N64_SCHED_MSG_SP_DONE:
            saved = os_disable_interrupts();
            if (g_n64_sched_active_sp_task_id == 5) {
                if (osSpTaskYielded(g_n64_sched_rsp_tasks[g_n64_sched_yielded_sp_task_id]) == 0) {
                    u8 v = g_n64_sched_yielded_sp_task_id;
                    g_n64_sched_active_sp_task_id = v;
                    g_n64_sched_task_states[v] = 6;
                }
                g_n64_sched_yielded_sp_task_id = 0xA;
            }
            n64_sched_prof_mark(g_n64_sched_active_sp_task_id, 1, 2);
            switch (g_n64_sched_active_sp_task_id) {
            case N64_SCHED_TASK_GFX_0:
                g_n64_sched_task_states[0] = 7;
                break;
            case N64_SCHED_TASK_GFX_1:
                g_n64_sched_task_states[1] = 7;
                break;
            case N64_SCHED_TASK_GFX_2:
                g_n64_sched_task_states[2] = 7;
                break;
            case N64_SCHED_TASK_GFX_3:
                g_n64_sched_task_states[3] = 7;
                g_n64sched_status_flags |= 4;
                break;
            case N64_SCHED_TASK_CUSTOM:
                g_n64_sched_custom_task_state = 8;
                fmvplay_rsp_done_callback();
                break;
            case N64_SCHED_TASK_AUDIO:
                if (g_n64_sched_custom_task_state == 5) {
                    g_n64_sched_custom_task_state = 4;
                }
                osSendMesg(&g_n64sched_audio_done_mq, 1, 0);
                g_n64sched_status_flags &= ~4;
                if (~g_n64sched_status_flags & 2) {
                    g_n64_sched_task_states[4] = 8;
                } else {
                    g_n64_sched_task_states[4] = 0;
                    g_n64sched_status_flags &= ~2;
                }
                break;
            }
            g_n64_sched_active_sp_task_id = 0xA;
            n64_sched_dispatch_rsp_task();
            n64_sched_update_thread_prios();
            os_enable_interrupts(saved);
            break;
        case N64_SCHED_MSG_DP_DONE:
            saved = os_disable_interrupts();
            n64_sched_prof_mark(g_n64_sched_active_dp_task_id, 2, 2);
            switch (g_n64_sched_active_dp_task_id) {
            case N64_SCHED_TASK_GFX_0:
                if (g_n64_sched_yielded_sp_task_id == 0) {
                    g_n64_sched_yielded_sp_task_id = 0xA;
                }
                g_n64_sched_task_states[0] = 8;
                while (osRecvMesg(&g_n64sched_gfx_task0_done_mq, 0, 0) != -1) {
                }
                osSendMesg(&g_n64sched_gfx_task0_done_mq, g_n64_sched_frame_submit_cnt, 0);
                main_present_active_fb();
                break;
            case N64_SCHED_TASK_GFX_1:
                if (g_n64_sched_yielded_sp_task_id == 1) {
                    g_n64_sched_yielded_sp_task_id = 0xA;
                }
                g_n64_sched_task_states[1] = 2;
                while (osRecvMesg(&g_n64sched_gfx_task1_done_mq, 0, 0) != -1) {
                }
                osSendMesg(&g_n64sched_gfx_task1_done_mq, g_n64_sched_frame_submit_cnt, 0);
                main_present_active_fb();
                break;
            case N64_SCHED_TASK_GFX_2:
                osDpGetCounters(&g_n64_sched_dp_counters);
                if (g_n64_sched_yielded_sp_task_id == 2) {
                    g_n64_sched_yielded_sp_task_id = 0xA;
                }
                g_n64_sched_task_states[2] = 8;
                while (osRecvMesg(&g_n64sched_gfx_task2_done_mq, 0, 0) != -1) {
                }
                osSendMesg(&g_n64sched_gfx_task2_done_mq, g_n64_sched_frame_submit_cnt, 0);
                break;
            case N64_SCHED_TASK_GFX_3:
                if (g_n64_sched_yielded_sp_task_id == 3) {
                    g_n64_sched_yielded_sp_task_id = 0xA;
                }
                g_n64_sched_task_states[3] = 8;
                while (osRecvMesg(&g_n64sched_gfx_task3_done_mq, 0, 0) != -1) {
                }
                osSendMesg(&g_n64sched_gfx_task3_done_mq, g_n64_sched_frame_submit_cnt, 0);
                break;
            }
            g_n64_sched_active_dp_task_id = 0xA;
            n64_sched_dispatch_rsp_task();
            n64_sched_update_thread_prios();
            os_enable_interrupts(saved);
            break;
        case N64_SCHED_MSG_RETRACE: {
            u32 val;
            saved = os_disable_interrupts();
            g_n64_sched_retrace_count++;
            val = (s32)(g_n64_sched_rumble_duty[g_n64_sched_rumble_chan_toggle] * 0xBEBC2) / 127;
            if (val > 0xBEBC2U) {
                val = 0xBEBC2;
            }
            sipak_request_rumble_pattern(0, 0, val, 0xBEBC2 - val, 2);
            g_n64_sched_rumble_chan_toggle ^= 1;
            osStopTimer(&g_n64sched_retrace_watchdog_timer);
            osSetTimer(&g_n64sched_retrace_watchdog_timer, (s64)k_n64_sched_timer15_cycles, 0, &g_n64sched_event_mq, 0xF);
            g_n64sched_status_flags &= ~0x80;
            if (g_n64_sched_retrace_count & 1) {
                if (k_n64_sched_timer6_enabled != 0) {
                    osStopTimer(&g_n64sched_audio_deadline_timer);
                    osSetTimer(&g_n64sched_audio_deadline_timer, (s64)k_n64_sched_timer6_cycles, 0, &g_n64sched_event_mq, 6);
                    g_n64sched_status_flags &= ~8;
                } else {
                    g_n64sched_status_flags |= 8;
                }
                if (k_n64_sched_timer5_enabled != 0) {
                    osStopTimer(&g_n64sched_gfx_deadline_timer);
                    osSetTimer(&g_n64sched_gfx_deadline_timer, (s64)k_n64_sched_timer5_cycles, 0, &g_n64sched_event_mq, 5);
                    g_n64sched_status_flags &= ~1;
                } else {
                    g_n64sched_status_flags |= 1;
                }
                if (g_n64_sched_task_states[4] == 8) {
                    g_n64_sched_task_states[4] = 0;
                } else {
                    g_n64sched_status_flags |= 2;
                }
                if (g_n64_sched_audio_paused == 0) {
                    osSendMesg(&g_n64_sched_audio_tick_mq, 0, 0);
                } else {
                    g_n64_sched_audio_deferred_ticks++;
                }
            }
            osSendMesg(&g_n64sched_event_mq, 0, 0);
            if ((u32)g_fmvplay_display_mode >= 2U) {
                if (g_fmvplay_display_mode == 3) {
                    fmvplay_step_vblank_pipeline();
                    n64_sched_dispatch_rsp_task();
                    n64_sched_update_thread_prios();
                }
            } else {
                n64_sched_dispatch_rsp_task();
                n64_sched_update_thread_prios();
                while (osRecvMesg(&g_n64sched_retrace_mq, 0, 0) != -1) {
                }
                osSendMesg(&g_n64sched_retrace_mq, g_n64_sched_retrace_count, 0);
                os_enable_interrupts(saved);
                n64_sched_signal_fb_swap();
                main_present_fb_if_ready();
            }
            break;
        }
        case N64_SCHED_MSG_SI_DONE:
            osContGetReadData(&g_n64_sched_cont_pad_data);
            break;
        case N64_SCHED_MSG_PRENMI:
            saved = os_disable_interrupts();
            osViSetYScale(1.0f);
            osViSetXScale(1.0f);
            osViSetMode((osTvType == 2) ? &k_vi_mode_mpal_lan1 : &k_vi_mode_ntsc_lan1);
            osViBlack(1);
            osStopThread(&g_n64_sched_game_thread);
            osStopThread(&g_n64_sched_worker_thread_0);
            osStopThread(&g_n64_sched_worker_thread_1);
            osStopThread(&g_n64_sched_audio_thread);
            sndSetActive();
            os_enable_interrupts(saved);
            sipak_request_motor_stop(0);
            osStopThread(&g_n64_sched_main_thread);
            break;
        }
    }
}

void n64_sched_init_and_start(void) {
    extern s32 osCreateMesgQueue();
    extern s32 osCreateThread();
    extern s32 osStartThread();

    osCreateViManager(0xFE);
    osCreateMesgQueue(&g_n64sched_event_mq, &g_n64sched_event_msg_buf, 0x14);
    osSetEventMesg(4, &g_n64sched_event_mq, 1);
    osSetEventMesg(9, &g_n64sched_event_mq, 2);
    osSetEventMesg(6, &g_n64sched_event_mq, 0xA);
    osSetEventMesg(0xE, &g_n64sched_event_mq, 8);
    osCreateThread(&g_n64_sched_main_thread, 1, &n64_sched_main_thread_entry, 0, &g_sched_main_thread_stack, 0x28);
    osStartThread(&g_n64_sched_main_thread);
}

void n64_sched_noop_stub(void) {

}

void n64_sched_vi_adjust_hstart(ViModeHStart *arg0, s32 arg1) {
    u32 v = arg0->h_start;

    arg0->h_start = ((((s32)(v >> 16) + arg1) % 65535) << 16) | (((s32)(v & 0xFFFF) + arg1) % 65535);
}

void n64_sched_vi_adjust_vstart(ViModeVStart *arg0, s32 arg1) {
    u32 tmp;

    tmp = arg0->fld0_v_start;
    arg0->fld0_v_start = ((((s32)(tmp >> 16) + arg1) % 65535) << 16) | (((s32)(tmp & 0xFFFF) + arg1) % 65535);
    tmp = arg0->fld1_v_start;
    arg0->fld1_v_start = ((((s32)(tmp >> 16) + arg1) % 65535) << 16) | (((s32)(tmp & 0xFFFF) + arg1) % 65535);
}

void n64_sched_vi_shift_screen(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 != 0) {
        n64_sched_vi_adjust_hstart(arg0, arg1);
    }
    if (arg2 != 0) {
        n64_sched_vi_adjust_vstart(arg0, arg2);
    }
}

void n64_sched_vi_configure_mode(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11) {
    extern OSViMode g_n64_sched_vi_mode_pending;

    OSViMode mode;
    s32 off;
    u8 *tbl;
    u32 h0, h1, v0, v1;
    s32 yScale;

    g_n64_sched_vi_crop_left = arg2;
    g_n64_sched_vi_crop_right = arg3;
    g_n64_sched_vi_width = (arg0 - arg2) - arg3;
    g_n64_sched_vi_crop_top = arg4;
    g_n64_sched_vi_crop_bottom = arg5;
    g_n64_sched_vi_height = (arg1 - arg4) - arg5;

    tbl = k_n64_sched_vi_mode_ids;
    off = arg11 * 4 + arg10 * 8;
    if (arg1 > 240) {
        off += 16;
    }
    {
        s32 off2 = (g_os_tv_type != 2) ? (off + 32) : off;
        s32 idx = *(s32 *)(tbl + off2);
        mode = k_vi_mode_table[idx];
    }

    mode.comRegs.width = g_n64_sched_vi_width;
    mode.fldRegs[0].origin = g_n64_sched_vi_width * 2 - 8;
    if (arg1 > 240) {
        mode.fldRegs[1].origin = g_n64_sched_vi_width * 4 - 8;
    } else {
        mode.fldRegs[1].origin = g_n64_sched_vi_width * 2 - 8;
    }

    h0 = (u32)(g_n64_sched_vi_crop_left * 640) / (u32)arg0;
    h1 = (u32)(g_n64_sched_vi_crop_right * 640) / (u32)arg0;
    v0 = (u32)(g_n64_sched_vi_crop_top * 480) / (u32)arg1;
    v1 = (u32)(g_n64_sched_vi_crop_bottom * 480) / (u32)arg1;

    mode.comRegs.xScale = (arg0 << 10) / 640;
    yScale = (arg1 << 10) / 240;
    mode.fldRegs[0].yScale = yScale;
    mode.fldRegs[1].yScale = yScale;
    mode.comRegs.hStart = ((arg6 + h0) << 16) | (arg7 - h1);
    mode.fldRegs[0].vStart = ((arg8 + v0) << 16) | (arg9 - v1);
    v0 += 2;
    v1 -= 2;
    mode.fldRegs[1].vStart = ((arg8 + v0) << 16) | (arg9 - v1);

    g_n64_sched_vi_mode_pending = mode;
}
