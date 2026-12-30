/* game/sys/n64_task_sched.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"

#define N64_SCHED_U32_MAX           0xFFFFFFFFU
#define N64_SCHED_TIME_NUM          64ULL
#define N64_SCHED_TIME_DENOM        3000ULL
#define N64_DPC_CLR_COUNTERS        960
#define N64_SCHED_TASK_YIELDING     5
#define N64_SCHED_TASK_NONE         0xA
#define N64_SCHED_PRIO_LOW          0x14
#define N64_SCHED_PRIO_WORKER_LOW   0x15
#define N64_SCHED_PRIO_HIGH         0x1E
#define N64_SCHED_PRIO_WORKER_HIGH  0x1F
#define N64_SCHED_PRIO_MAIN         0x28
#define N64_SCHED_PRIO_SIPAK        0x32
#define N64_SCHED_PRIO_VIMGR        0xFE
#define N64_SCHED_MQ_DEPTH          0x14
#define N64_SCHED_STAT_FLAG_10      0x10
#define N64_SCHED_STAT_BUSY_A       0x20
#define N64_SCHED_STAT_BUSY_MASK    0x60
#define N64_SCHED_STAT_WATCHDOG     0x80
#define N64_SCHED_STAT_DEFER_SWAP   0x100
#define N64_VI_FEAT_MASK_NO_DITHER  0xF7
#define N64_VI_DIVOT_ON             0x10
#define N64_VI_DIVOT_OFF            0x20
#define N64_VI_DITHER_FILTER_ON     0x40
#define N64_VI_DITHER_FILTER_OFF    0x80
#define N64_THREAD_FLAG_FPU         0x400
#define N64_RUMBLE_PERIOD_CYCLES    0xBEBC2
#define N64_RUMBLE_PERIOD_CYCLES_U  0xBEBC2U
#define N64_RUMBLE_DUTY_MAX         127
#define N64_SCHED_MSG_SI_UNUSED     0xA
#define N64_OS_EVENT_PRENMI         0xE
#define N64_VI_REG_MOD              65535
#define N64_VI_BASE_WIDTH           640
#define N64_VI_BASE_HEIGHT          480
#define N64_VI_MODE_TBL_HIRES_OFS   16
#define N64_VI_MODE_TBL_TV_OFS      32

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
    u8 state;
    u64 t_start;
    u64 t_end;
    u64 t_sum;
    u64 t_min;
    u64 t_max;
    u32 count;
} TimerSlot;
typedef struct {
    u8 raw[0x40];
} Task64;
typedef struct {
    u32 d[20];
} SchedViModeBlock;
typedef struct {
    RE2_PTR_CELL(void) next;
    s32 priority;
    RE2_PTR_CELL(void) queue;
    RE2_PTR_CELL(void) tlnext;
    u16 state;
    u16 flags;
    s32 id;
    s32 fp;
    RE2_PTR_CELL(void) thprof;
    u64 gpr[29];
    u64 lo;
    u64 hi;
    u32 sr;
    u32 pc;
    u32 cause;
    u32 badvaddr;
    u32 rcp;
    u32 fpcsr;
} OSThread;
typedef struct {
    u32 f_0;
    RE2_PTR_CELL(void) f_4;
} Pair8;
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

typedef void (*N64SchedAudioStepCb)(void);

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
extern TimerSlot g_n64_sched_prof_slots[16][3];
extern u32 g_n64_sched_prof_sample_limit;
extern RE2_PTR_CELL(void) g_n64_sched_custom_sp_task;
extern Task64 g_n64_sched_rsp_tasks[];
extern u8 g_n64_sched_task_states[8];
extern RE2_PTR_CELL(void) g_n64_sched_audio_sp_task;
extern OSThread g_n64_sched_game_thread;
extern RE2_FPTR_CELL(N64SchedAudioStepCb) g_n64_sched_audio_step_cb;
extern volatile s32 g_n64_sched_retrace_count;
extern volatile s32 g_n64_sched_frame_submit_cnt;
extern OSViMode g_n64_sched_vi_mode_pending;

typedef u64 OSTime;
extern OSTime osGetTime(void);
extern void osDpSetStatus(s32);
extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);
extern void osSpTaskLoad(void *);
extern void osSpTaskStartGo(void *);
extern void osWritebackDCacheAll(void);
extern void osSetThreadPri(void *, s32);
extern void osStopThread(void *);
extern void osViSetSpecialFeatures(u32);
extern void osViSetMode(void *);
extern void osViSwapBuffer(void *);
extern void osContGetReadData(void *);
extern void osDpGetCounters(void *);
extern s32 osSetTimer(void *, OSTime, OSTime, void *, s32);
extern s32 osSpTaskYielded(void *);
extern s32 osStopTimer(void *);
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
extern void osSetEventMesg(u32, void *, s32);
extern void osCreateViManager(s32);
extern s32 osRecvMesg(void *, volatile void *, s32);
extern s32 osSendMesg(void *, s32, s32);
extern void osCreateMesgQueue(void *, void *, s32);
extern void osCreateThread(void *, s32, void (*)(void), s32, void *, s32);
extern void osStartThread(void *);
void n64_sched_prof_mark(s32 task_id, s32 stage_id, s32 op);

void *n64_sched_get_prof_slot(s32 task_id, s32 stage_id) {
    return &g_n64_sched_prof_slots[task_id][stage_id];
}

s32 n64_sched_u32_diff_wrap(u32 start_time, u32 end_time) {
    if (start_time < end_time) {
        return end_time - start_time;
    }
    return (N64_SCHED_U32_MAX - start_time) + end_time + 1;
}

void n64_sched_set_prof_limit(s32 sample_limit) {
    g_n64_sched_prof_sample_limit = sample_limit;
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

void n64_sched_prof_mark(s32 task_id, s32 stage_id, s32 op) {
    u64 dt;

    if (stage_id == 3) {
        n64_sched_prof_mark(task_id, 1, op);
        n64_sched_prof_mark(task_id, 2, op);
    }

    switch (op) {
        case N64_PROF_OP_RESET:
            g_n64_sched_prof_slots[task_id][stage_id].state = 1;
            break;
        case N64_PROF_OP_START:
            if (g_n64_sched_prof_slots[task_id][stage_id].state == 1) {
                g_n64_sched_prof_slots[task_id][stage_id].state = 2;
            }
            g_n64_sched_prof_slots[task_id][stage_id].t_start = (osGetTime() * N64_SCHED_TIME_NUM) / N64_SCHED_TIME_DENOM;
            break;
        case N64_PROF_OP_END:
            g_n64_sched_prof_slots[task_id][stage_id].t_end = (osGetTime() * N64_SCHED_TIME_NUM) / N64_SCHED_TIME_DENOM;
            dt = (s64)n64_sched_u32_diff_wrap((u32)g_n64_sched_prof_slots[task_id][stage_id].t_start, (u32)g_n64_sched_prof_slots[task_id][stage_id].t_end);
            if (g_n64_sched_prof_slots[task_id][stage_id].state == 2) {
                g_n64_sched_prof_slots[task_id][stage_id].t_sum = dt;
                g_n64_sched_prof_slots[task_id][stage_id].count = 1;
                g_n64_sched_prof_slots[task_id][stage_id].t_min = dt;
                g_n64_sched_prof_slots[task_id][stage_id].t_max = dt;
                g_n64_sched_prof_slots[task_id][stage_id].state = 0;
            } else if (g_n64_sched_prof_slots[task_id][stage_id].count < g_n64_sched_prof_sample_limit) {
                g_n64_sched_prof_slots[task_id][stage_id].t_sum += dt;
                if (g_n64_sched_prof_slots[task_id][stage_id].t_max < dt) {
                    g_n64_sched_prof_slots[task_id][stage_id].t_max = dt;
                }
                if (dt < g_n64_sched_prof_slots[task_id][stage_id].t_min) {
                    g_n64_sched_prof_slots[task_id][stage_id].t_min = dt;
                }
                g_n64_sched_prof_slots[task_id][stage_id].count++;
            }
            break;
    }
}

void n64_sched_dispatch_rsp_task(void) {
    s32 mask = os_disable_interrupts();

    if (g_n64_sched_active_sp_task_id == 5) {
        os_enable_interrupts(mask);
        return;
    }
    {
        u8 s3;
        u8 a0 = N64_SCHED_TASK_NONE;
        if (g_n64_sched_task_states[4] == 4) {
            a0 = 4;
        }
        if (g_n64_sched_custom_task_state == 4) {
            s3 = N64_SCHED_TASK_CUSTOM;
        } else if (g_n64_sched_task_states[3] == 4) {
            s3 = 3;
        } else if (g_n64_sched_task_states[0] == 4) {
            s3 = 0;
        } else if (g_n64_sched_task_states[1] == 4) {
            s3 = 1;
        } else if (g_n64_sched_task_states[2] == 4) {
            s3 = 2;
        } else {
            s3 = N64_SCHED_TASK_NONE;
        }
        if (g_n64_sched_task_states[g_n64_sched_active_dp_task_id] == 4) {
            s3 = g_n64_sched_active_dp_task_id;
        }
        if (g_n64_sched_active_sp_task_id != N64_SCHED_TASK_NONE) {
            os_enable_interrupts(mask);
            return;
        }
        {
            s32 id = s3;
            if (id == N64_SCHED_TASK_CUSTOM) {
                osSpTaskLoad(RE2_PTR_GET(g_n64_sched_custom_sp_task, void));
                osSpTaskStartGo(RE2_PTR_GET(g_n64_sched_custom_sp_task, void));
                g_n64_sched_custom_task_state = 6;
                g_n64_sched_active_sp_task_id = id;
            } else if (a0 != N64_SCHED_TASK_NONE) {
                g_n64_sched_task_states[4] = 6;
                g_n64_sched_active_sp_task_id = 4;
                osWritebackDCacheAll();
                osSpTaskLoad(RE2_PTR_GET(g_n64_sched_audio_sp_task, void));
                osSpTaskStartGo(RE2_PTR_GET(g_n64_sched_audio_sp_task, void));
                n64_sched_prof_mark(a0, 1, 1);
            } else if (s3 != N64_SCHED_TASK_NONE && (g_n64_sched_active_dp_task_id == N64_SCHED_TASK_NONE || s3 == g_n64_sched_active_dp_task_id)) {
                Task64 *t;
                g_n64_sched_task_states[id] = 6;
                g_n64_sched_active_sp_task_id = id;
                osWritebackDCacheAll();
                t = &g_n64_sched_rsp_tasks[id];
                osSpTaskLoad(t);
                osSpTaskStartGo(t);
                n64_sched_prof_mark(id, 3, 1);
                g_n64_sched_active_dp_task_id = s3;
                osDpSetStatus(N64_DPC_CLR_COUNTERS);
            }
        }
    }
    os_enable_interrupts(mask);
}

void n64_sched_update_thread_prios(void) {
    if (k_n64_sched_audio_thread_enabled == 0) {
        osStopThread(&g_n64_sched_audio_thread);
    } else {
        osStartThread(&g_n64_sched_audio_thread);
    }
    if (k_n64_sched_audio_high_prio_flag != 0) {
        osSetThreadPri(&g_n64_sched_audio_thread, N64_SCHED_PRIO_HIGH);
        osSetThreadPri(&g_n64_sched_game_thread, N64_SCHED_PRIO_LOW);
        osSetThreadPri(&g_n64_sched_worker_thread_0, N64_SCHED_PRIO_WORKER_LOW);
        osSetThreadPri(&g_n64_sched_worker_thread_1, N64_SCHED_PRIO_WORKER_LOW);
    } else if (g_n64sched_status_flags & 8) {
        osSetThreadPri(&g_n64_sched_audio_thread, N64_SCHED_PRIO_HIGH);
        osSetThreadPri(&g_n64_sched_game_thread, N64_SCHED_PRIO_LOW);
        osSetThreadPri(&g_n64_sched_worker_thread_0, N64_SCHED_PRIO_WORKER_LOW);
        osSetThreadPri(&g_n64_sched_worker_thread_1, N64_SCHED_PRIO_WORKER_LOW);
    } else {
        osSetThreadPri(&g_n64_sched_game_thread, N64_SCHED_PRIO_HIGH);
        osSetThreadPri(&g_n64_sched_worker_thread_0, N64_SCHED_PRIO_WORKER_HIGH);
        osSetThreadPri(&g_n64_sched_worker_thread_1, N64_SCHED_PRIO_WORKER_HIGH);
        osSetThreadPri(&g_n64_sched_audio_thread, N64_SCHED_PRIO_LOW);
    }
}

void n64_sched_set_audio_cb(s32 audio_cb) {
    RE2_FPTR_SET(g_n64_sched_audio_step_cb, N64SchedAudioStepCb, (N64SchedAudioStepCb)RE2_PTR(void, audio_cb));
}

void n64_sched_clear_audio_cb(void) {
    RE2_FPTR_SET(g_n64_sched_audio_step_cb, N64SchedAudioStepCb, NULL);
}

void n64_sched_submit_audio_task(s32 sp_task) {
    RE2_PTR_SET(g_n64_sched_audio_sp_task, void, RE2_PTR(void, sp_task));
    g_n64_sched_audio_task_submitted = 1;
}

void n64_sched_wait_audio_done(void) {
    s32 done_msg;

    osRecvMesg(&g_n64sched_audio_done_mq, &done_msg, 1);
}

void n64_sched_set_vi_swap_enable(s32 enable) {
    g_n64_sched_vi_swap_enabled = enable;
}

void n64_sched_run_audio_step(void) {
    osRecvMesg(&g_n64_sched_audio_tick_mq, 0, 1);
    if (g_n64_sched_task_states[4] == 0) {
        g_n64_sched_audio_task_submitted = 0;
        n64_sched_prof_mark(4, 0, 1);
        g_n64_sched_audio_step_state = 4;
        g_n64_sched_task_states[4] = 1;
        if (RE2_FPTR_GET(g_n64_sched_audio_step_cb, N64SchedAudioStepCb) != NULL) {
            RE2_FPTR_GET(g_n64_sched_audio_step_cb, N64SchedAudioStepCb)();
        }
        g_n64_sched_task_states[4] = 4;
        if (g_n64_sched_audio_task_submitted == 0) {
            g_n64_sched_task_states[4] = 8;
        }
        g_n64_sched_audio_step_state = N64_SCHED_TASK_NONE;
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

s32 n64_sched_wait_retrace(s32 wait_frames) {
    s32 retrace_msg;
    s32 target_frames;

    if (wait_frames == 1) {
        return 0;
    }
    if (wait_frames < 0) {
        return g_n64_sched_retrace_count;
    }
    target_frames = wait_frames;
    if (target_frames == 0) {
        target_frames = 1;
        g_n64_sched_last_retrace_wait = g_n64_sched_retrace_count;
    }
    do {
        osRecvMesg(&g_n64sched_retrace_mq, &retrace_msg, 1);
    } while (retrace_msg < (target_frames + g_n64_sched_last_retrace_wait));
    g_n64_sched_last_retrace_wait = g_n64_sched_retrace_count;
}

void n64_sched_wait_fb_swap(void) {
    osRecvMesg(&g_n64sched_fb_swap_mq, 0, 1);
}

void n64_sched_wait_gfx_task0(void) {
    while (1) {
        if (g_n64_sched_gfx_task0_done_cnt == g_n64_sched_frame_submit_cnt) {
            break;
        }
        osRecvMesg(&g_n64sched_gfx_task0_done_mq, &g_n64_sched_gfx_task0_done_cnt, 1);
    }
}

s32 n64_sched_wait_gfx_task1(s32 skip_wait) {
    if (skip_wait != 0) {
        return 0;
    }
    if (g_n64_sched_gfx_task1_done_cnt != g_n64_sched_frame_submit_cnt) {
        while (g_n64_sched_gfx_task1_done_cnt != g_n64_sched_frame_submit_cnt) {
            osRecvMesg(&g_n64sched_gfx_task1_done_mq, &g_n64_sched_gfx_task1_done_cnt, 1);
        }
    }
    return 1;
}

void n64_sched_wait_gfx_task2(s32 frame_offset) {
    while (1) {
        if (g_n64_sched_gfx_task2_done_cnt == g_n64_sched_frame_submit_cnt + frame_offset) {
            return;
        }
        osRecvMesg(&g_n64sched_gfx_task2_done_mq, &g_n64_sched_gfx_task2_done_cnt, 1);
    }
}

void n64_sched_wait_gfx_task3(s32 frame_offset) {
    while (1) {
        if (g_n64_sched_gfx_task3_done_cnt == g_n64_sched_frame_submit_cnt + frame_offset) {
            return;
        }
        osRecvMesg(&g_n64sched_gfx_task3_done_mq, &g_n64_sched_gfx_task3_done_cnt, 1);
    }
}

void n64_sched_reset_state(void) {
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
    g_n64sched_status_flags &= ~N64_SCHED_STAT_FLAG_10;
    g_n64sched_status_flags &= ~N64_SCHED_STAT_BUSY_A;
    g_n64_sched_vi_feature_flags &= N64_VI_FEAT_MASK_NO_DITHER;
}

void n64_sched_apply_vi_features(void) {
    s32 gamma_feat;
    s32 gamma_dither_feat;
    s32 divot_feat;
    s32 dither_filter_feat;

    gamma_feat = 2;
    if (g_n64_sched_vi_feature_flags & 1) {
        gamma_feat = 1;
    }
    osViSetSpecialFeatures(gamma_feat);
    gamma_dither_feat = 8;
    if (g_n64_sched_vi_feature_flags & 2) {
        gamma_dither_feat = 4;
    }
    osViSetSpecialFeatures(gamma_dither_feat);
    divot_feat = N64_VI_DIVOT_OFF;
    if (g_n64_sched_vi_feature_flags & 4) {
        divot_feat = N64_VI_DIVOT_ON;
    }
    osViSetSpecialFeatures(divot_feat);
    dither_filter_feat = N64_VI_DITHER_FILTER_OFF;
    if (g_n64_sched_vi_feature_flags & 8) {
        dither_filter_feat = N64_VI_DITHER_FILTER_ON;
    }
    osViSetSpecialFeatures(dither_filter_feat);
}

s32 n64_sched_is_busy(void) {
    return (g_n64sched_status_flags & N64_SCHED_STAT_BUSY_MASK) != 0;
}

void n64_sched_idle_spin_loop(void) {
    for (;;) {
    }
}

void n64_sched_commit_vi_and_swap(void *fb_addr) {
    g_n64_sched_vi_mode_active = *(SchedViModeBlock *)&g_n64_sched_vi_mode_pending;
    osViSetMode(&g_n64_sched_vi_mode_active);
    n64_sched_apply_vi_features();
    if (g_n64_sched_vi_swap_enabled != 0) {
        osViSwapBuffer(fb_addr);
    }
}

void n64_sched_request_fb_swap(void *fb_addr) {
    s32 saved_mask;

    saved_mask = os_disable_interrupts();
    if (g_n64_sched_task_states[1] == 2) {
        if (~g_n64sched_status_flags & N64_SCHED_STAT_WATCHDOG) {
            g_n64_sched_task_states[1] = 3;
        } else {
            g_n64sched_status_flags |= N64_SCHED_STAT_DEFER_SWAP;
        }
        n64_sched_commit_vi_and_swap(fb_addr);
    }
    os_enable_interrupts(saved_mask);
}

void n64_sched_signal_fb_swap(void) {
    s32 saved_mask;

    saved_mask = os_disable_interrupts();
    if (g_n64_sched_task_states[1] != 3) {
        if (g_n64sched_status_flags & N64_SCHED_STAT_DEFER_SWAP) {
            g_n64_sched_task_states[1] = 3;
            g_n64sched_status_flags &= ~N64_SCHED_STAT_DEFER_SWAP;
        }
        os_enable_interrupts(saved_mask);
        return;
    }
    os_enable_interrupts(saved_mask);
    osSendMesg(&g_n64sched_fb_swap_mq, 0, 0);
}

void n64_sched_submit_custom_task(void *sp_task, s32 defer_until_audio) {
    RE2_PTR_SET(g_n64_sched_custom_sp_task, void, sp_task);
    if (defer_until_audio != 0) {
        g_n64_sched_custom_task_state = 5;
        return;
    }
    g_n64_sched_custom_task_state = 4;
}

void n64_sched_set_audio_pause(s32 paused) {
    s32 remaining_ticks;

    g_n64_sched_audio_paused = paused;
    if ((paused == 0) && (g_n64_sched_audio_deferred_ticks != 0)) {
        do {
            osSendMesg(&g_n64_sched_audio_tick_mq, 0, 0);
            remaining_ticks = g_n64_sched_audio_deferred_ticks - 1;
            g_n64_sched_audio_deferred_ticks = remaining_ticks;
        } while (remaining_ticks != 0);
    }
}

void n64_sched_main_thread_entry(void) {
    u32 msg;
    s32 saved;

    n64_sched_reset_state();
    romheap_init_audio_pool();
    gfx_task_system_init(&g_n64_sched_rsp_tasks[0], &g_n64_sched_rsp_tasks[1], &g_n64_sched_rsp_tasks[2], &g_n64_sched_rsp_tasks[3]);
    osViSetEvent(&g_n64sched_event_mq, 3, 1);
    osRecvMesg(&g_n64sched_event_mq, &msg, 1);
    osSendMesg(&g_n64sched_event_mq, 0, 0);
    osCreateMesgQueue(&g_n64sched_fb_swap_mq, &g_n64sched_fb_swap_msg_buf, 1);
    osCreateMesgQueue(&g_n64sched_retrace_mq, &g_n64sched_retrace_msg_buf, 1);
    osCreateMesgQueue(&g_n64sched_gfx_task0_done_mq, &g_n64sched_gfx_task0_msg_buf, 1);
    osCreateMesgQueue(&g_n64sched_gfx_task1_done_mq, &g_n64sched_gfx_task1_msg_buf, 1);
    osCreateMesgQueue(&g_n64sched_gfx_task3_done_mq, &g_n64sched_gfx_task3_msg_buf, 1);
    osCreateMesgQueue(&g_n64sched_gfx_task2_done_mq, &g_n64sched_gfx_task2_msg_buf, 1);
    g_n64_sched_game_thread.fpcsr |= N64_THREAD_FLAG_FPU;
    osCreateThread(&g_n64_sched_game_thread, 2, boot_intro_main_entry, 0, &g_boot_intro_thread_stack, N64_SCHED_PRIO_HIGH);
    osStartThread(&g_n64_sched_game_thread);
    osSetTimer(&g_n64sched_retrace_watchdog_timer, (s64)k_n64_sched_timer15_cycles, 0, &g_n64sched_event_mq, N64_SCHED_MSG_WATCHDOG);
    g_n64sched_status_flags &= ~N64_SCHED_STAT_WATCHDOG;
    osCreateMesgQueue(&g_n64_sched_audio_tick_mq, &g_n64sched_audio_kick_msg_buf, N64_SCHED_MQ_DEPTH);
    osCreateMesgQueue(&g_n64sched_audio_done_mq, &g_n64sched_audio_done_msg_buf, N64_SCHED_MQ_DEPTH);
    osCreateThread(&g_n64_sched_audio_thread, 3, n64_sched_audio_thread_entry, 0, &g_sched_audio_thread_stack, N64_SCHED_PRIO_LOW);
    if (k_n64_sched_audio_thread_enabled != 0) {
        osStartThread(&g_n64_sched_audio_thread);
    }
    osCreateThread(&g_n64_sched_worker_thread_0, 4, n64_sched_idle_spin_loop, 0, &g_sched_worker0_thread_stack, N64_SCHED_PRIO_WORKER_HIGH);
    osCreateThread(&g_n64_sched_worker_thread_1, 5, n64_sched_idle_spin_loop, 0, &g_sched_worker1_thread_stack, N64_SCHED_PRIO_WORKER_HIGH);
    osCreateThread(&g_n64_sched_sipak_thread, 8, sipak_thread_main, 0, &g_sipak_thread_stack, N64_SCHED_PRIO_SIPAK);
    osStartThread(&g_n64_sched_sipak_thread);
    g_n64_sched_sipak_poll_req.f_0 = 1;
    RE2_PTR_SET(g_n64_sched_sipak_poll_req.f_4, void, &g_n64_sched_sipak_poll_reply);
    g_n64_sched_sipak_poll_reply.f_0 = 4;
    RE2_PTR_SET(g_n64_sched_sipak_poll_reply.f_4, void, &g_n64sched_event_mq);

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
            g_n64sched_status_flags |= N64_SCHED_STAT_WATCHDOG;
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
            if (g_n64_sched_active_sp_task_id == N64_SCHED_TASK_YIELDING) {
                if (osSpTaskYielded(&g_n64_sched_rsp_tasks[g_n64_sched_yielded_sp_task_id]) == 0) {
                    u8 v = g_n64_sched_yielded_sp_task_id;
                    g_n64_sched_active_sp_task_id = v;
                    g_n64_sched_task_states[v] = 6;
                }
                g_n64_sched_yielded_sp_task_id = N64_SCHED_TASK_NONE;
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
            g_n64_sched_active_sp_task_id = N64_SCHED_TASK_NONE;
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
                    g_n64_sched_yielded_sp_task_id = N64_SCHED_TASK_NONE;
                }
                g_n64_sched_task_states[0] = 8;
                while (osRecvMesg(&g_n64sched_gfx_task0_done_mq, 0, 0) != -1) {
                }
                osSendMesg(&g_n64sched_gfx_task0_done_mq, g_n64_sched_frame_submit_cnt, 0);
                main_present_active_fb();
                break;
            case N64_SCHED_TASK_GFX_1:
                if (g_n64_sched_yielded_sp_task_id == 1) {
                    g_n64_sched_yielded_sp_task_id = N64_SCHED_TASK_NONE;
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
                    g_n64_sched_yielded_sp_task_id = N64_SCHED_TASK_NONE;
                }
                g_n64_sched_task_states[2] = 8;
                while (osRecvMesg(&g_n64sched_gfx_task2_done_mq, 0, 0) != -1) {
                }
                osSendMesg(&g_n64sched_gfx_task2_done_mq, g_n64_sched_frame_submit_cnt, 0);
                break;
            case N64_SCHED_TASK_GFX_3:
                if (g_n64_sched_yielded_sp_task_id == 3) {
                    g_n64_sched_yielded_sp_task_id = N64_SCHED_TASK_NONE;
                }
                g_n64_sched_task_states[3] = 8;
                while (osRecvMesg(&g_n64sched_gfx_task3_done_mq, 0, 0) != -1) {
                }
                osSendMesg(&g_n64sched_gfx_task3_done_mq, g_n64_sched_frame_submit_cnt, 0);
                break;
            }
            g_n64_sched_active_dp_task_id = N64_SCHED_TASK_NONE;
            n64_sched_dispatch_rsp_task();
            n64_sched_update_thread_prios();
            os_enable_interrupts(saved);
            break;
        case N64_SCHED_MSG_RETRACE: {
            u32 val;
            saved = os_disable_interrupts();
            g_n64_sched_retrace_count++;
            val = (s32)(g_n64_sched_rumble_duty[g_n64_sched_rumble_chan_toggle] * N64_RUMBLE_PERIOD_CYCLES) / N64_RUMBLE_DUTY_MAX;
            if (val > N64_RUMBLE_PERIOD_CYCLES_U) {
                val = N64_RUMBLE_PERIOD_CYCLES;
            }
            sipak_request_rumble_pattern(0, 0, val, N64_RUMBLE_PERIOD_CYCLES - val, 2);
            g_n64_sched_rumble_chan_toggle ^= 1;
            osStopTimer(&g_n64sched_retrace_watchdog_timer);
            osSetTimer(&g_n64sched_retrace_watchdog_timer, (s64)k_n64_sched_timer15_cycles, 0, &g_n64sched_event_mq, N64_SCHED_MSG_WATCHDOG);
            g_n64sched_status_flags &= ~N64_SCHED_STAT_WATCHDOG;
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
    osCreateViManager(N64_SCHED_PRIO_VIMGR);
    osCreateMesgQueue(&g_n64sched_event_mq, &g_n64sched_event_msg_buf, N64_SCHED_MQ_DEPTH);
    osSetEventMesg(4, &g_n64sched_event_mq, N64_SCHED_MSG_SP_DONE);
    osSetEventMesg(9, &g_n64sched_event_mq, N64_SCHED_MSG_DP_DONE);
    osSetEventMesg(6, &g_n64sched_event_mq, N64_SCHED_MSG_SI_UNUSED);
    osSetEventMesg(N64_OS_EVENT_PRENMI, &g_n64sched_event_mq, N64_SCHED_MSG_PRENMI);
    osCreateThread(&g_n64_sched_main_thread, 1, &n64_sched_main_thread_entry, 0, &g_sched_main_thread_stack, N64_SCHED_PRIO_MAIN);
    osStartThread(&g_n64_sched_main_thread);
}

void n64_sched_noop_stub(void) {

}

void n64_sched_vi_adjust_hstart(OSViMode *vi_mode, s32 delta_x) {
    u32 v = vi_mode->comRegs.hStart;

    vi_mode->comRegs.hStart = ((((s32)(v >> 16) + delta_x) % N64_VI_REG_MOD) << 16) | (((s32)(v & HALFWORD_MASK) + delta_x) % N64_VI_REG_MOD);
}

void n64_sched_vi_adjust_vstart(OSViMode *vi_mode, s32 delta_y) {
    u32 tmp;

    tmp = vi_mode->fldRegs[0].vStart;
    vi_mode->fldRegs[0].vStart = ((((s32)(tmp >> 16) + delta_y) % N64_VI_REG_MOD) << 16) | (((s32)(tmp & HALFWORD_MASK) + delta_y) % N64_VI_REG_MOD);
    tmp = vi_mode->fldRegs[1].vStart;
    vi_mode->fldRegs[1].vStart = ((((s32)(tmp >> 16) + delta_y) % N64_VI_REG_MOD) << 16) | (((s32)(tmp & HALFWORD_MASK) + delta_y) % N64_VI_REG_MOD);
}

void n64_sched_vi_shift_screen(s32 vi_mode, s32 delta_x, s32 delta_y) {
    if (delta_x != 0) {
        n64_sched_vi_adjust_hstart(RE2_PTR(OSViMode, vi_mode), delta_x);
    }
    if (delta_y != 0) {
        n64_sched_vi_adjust_vstart(RE2_PTR(OSViMode, vi_mode), delta_y);
    }
}

void n64_sched_vi_configure_mode(s32 width, s32 height, s32 crop_left, s32 crop_right, s32 crop_top, s32 crop_bottom, s32 h_start_min, s32 h_start_max, s32 v_start_min, s32 v_start_max, s32 color_mode, s32 aa_mode) {
    OSViMode mode;
    s32 off;
    u8 *tbl;
    u32 h0, h1, v0, v1;
    s32 yScale;

    g_n64_sched_vi_crop_left = crop_left;
    g_n64_sched_vi_crop_right = crop_right;
    g_n64_sched_vi_width = (width - crop_left) - crop_right;
    g_n64_sched_vi_crop_top = crop_top;
    g_n64_sched_vi_crop_bottom = crop_bottom;
    g_n64_sched_vi_height = (height - crop_top) - crop_bottom;

    tbl = k_n64_sched_vi_mode_ids;
    off = aa_mode * 4 + color_mode * 8;
    if (height > RE2_SCREEN_HEIGHT) {
        off += N64_VI_MODE_TBL_HIRES_OFS;
    }
    {
        s32 off2 = (g_os_tv_type != 2) ? (off + N64_VI_MODE_TBL_TV_OFS) : off;
        s32 idx = *(s32 *)(tbl + off2);
        mode = k_vi_mode_table[idx];
    }

    mode.comRegs.width = g_n64_sched_vi_width;
    mode.fldRegs[0].origin = g_n64_sched_vi_width * 2 - 8;
    if (height > RE2_SCREEN_HEIGHT) {
        mode.fldRegs[1].origin = g_n64_sched_vi_width * 4 - 8;
    } else {
        mode.fldRegs[1].origin = g_n64_sched_vi_width * 2 - 8;
    }

    h0 = (u32)(g_n64_sched_vi_crop_left * N64_VI_BASE_WIDTH) / (u32)width;
    h1 = (u32)(g_n64_sched_vi_crop_right * N64_VI_BASE_WIDTH) / (u32)width;
    v0 = (u32)(g_n64_sched_vi_crop_top * N64_VI_BASE_HEIGHT) / (u32)height;
    v1 = (u32)(g_n64_sched_vi_crop_bottom * N64_VI_BASE_HEIGHT) / (u32)height;

    mode.comRegs.xScale = (width << 10) / N64_VI_BASE_WIDTH;
    yScale = (height << 10) / RE2_SCREEN_HEIGHT;
    mode.fldRegs[0].yScale = yScale;
    mode.fldRegs[1].yScale = yScale;
    mode.comRegs.hStart = ((h_start_min + h0) << 16) | (h_start_max - h1);
    mode.fldRegs[0].vStart = ((v_start_min + v0) << 16) | (v_start_max - v1);
    v0 += 2;
    v1 -= 2;
    mode.fldRegs[1].vStart = ((v_start_min + v0) << 16) | (v_start_max - v1);

    g_n64_sched_vi_mode_pending = mode;
}
