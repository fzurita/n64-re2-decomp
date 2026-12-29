/* Merged Pure-C TU: ovl01/game/ovl01_mod_084 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad[0x38];
} Elem38;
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
    u8 f04;
} S80112968;
typedef struct {
    u32 d[20];
} S6bebc80;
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
    u32 f1c;
} S6cc58;
typedef struct {
    u8 pad0[0x30];
    u32 f30;
    u8 pad34[0x10];
    u32 f44;
} S_arg0;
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

extern u8 D_8011277c;
extern u8 D_8011277d;
extern u8 D_8011277e;
extern s32 D_801127c8;
extern s32 D_801127cc;
extern s32 D_80112da0;
extern s32 D_80112f50;
extern s32 D_80113100;
extern s32 D_80139e60;
extern volatile s32 D_801137d4;
extern s32 D_80139fd0;
extern s32 D_801127b8;
extern u8 D_80112781;
extern s32 D_80112a24;
extern volatile s32 D_801127dc;
extern s32 D_80139f50;
extern s32 D_80139f30;
extern volatile s32 D_801127e4;
extern s32 D_80139f70;
extern volatile s32 D_801127e8;
extern s32 D_80139f90;
extern s32 D_801127ec;
extern s32 D_80139fb0;
extern volatile s32 D_801127f0;
extern s32 D_8013a100;
extern u8 D_801127f4;
extern S6bebc80 D_80112978;
extern s32 D_80112784;
extern s32 D_80112788;
extern s32 osTvType;
extern s32 D_80012b90;
extern s32 D_80013450;
extern s32 D_800bfca0;
extern s32 D_800c04a0;
extern s32 D_800c24a0;
extern s32 D_800c34a0;
extern s32 D_800c3ea0;
extern u8 D_8011277f;
extern u8 D_801127a8;
extern s32 D_801127ac;
extern s32 D_801127b0;
extern s32 D_801127b4;
extern s32 D_801127d0;
extern s32 D_801127d4;
extern s32 D_80112858;
extern u8 D_80112974[];
extern volatile s32 D_80112a18;
extern s32 D_80112a40;
extern s32 D_801132b0;
extern s32 D_80113460;
extern Pair8 D_80113478;
extern Pair8 D_80113480;
extern s32 D_801344c0;
extern s32 D_80139e70;
extern s32 D_80139e90;
extern s32 D_80139ef0;
extern s32 D_80139f10;
extern s32 D_8013a040;
extern s32 D_8013a044;
extern s32 D_8013a048;
extern s32 D_8013a04c;
extern s32 D_8013a050;
extern s32 D_8013a060;
extern s32 D_8013a0b0;
extern s32 D_8013a118;
extern s32 D_800bdca0;
extern s32 D_80139ff0;
extern s32 D_80000300;
extern OSViMode D_80012af0[];
extern u8 D_80112800[];
extern s32 D_801137d8;
extern s32 D_801137dc;
extern s32 D_801137e0;
extern s32 D_801137e4;
extern s32 D_801137e8;
extern s32 D_801137ec;

extern u64 osGetTime(void);
extern void func_80006f50(s32);
extern s32 func_800072e0(void);
extern void func_80007300(s32);
extern void func_8000d460(void *);
extern void func_8000d66c(void *);
extern void func_8000f020(void);
extern void func_8000cdf0(void *, s32);
extern void func_8000dcb0(void *);
extern s32 func_8000e9d0();
extern void func_8000e980(void *);
extern void func_8000ec60(s32);
extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);
extern void func_80006778(void *);
extern void func_80006f00(void *);
extern void func_8000cec0(void *, s64, s64, void *, s32);
extern s32 func_8000db20(void *);
extern void func_8000dd70(void *);
extern void func_8000e350(s32);
extern void func_8000e920(void *, s32, s32);
extern void func_8000eb40(f32);
extern void func_8000ec10(f32);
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
extern void func_800b2010(void);
extern s32 func_8000cc90();
extern s32 func_8000e4c0();
void n64_sched_prof_mark(s32 arg0, s32 arg1, s32 arg2);

void *n64_sched_get_prof_slot(s32 arg0, s32 arg1) {
    extern Elem38 D_80113488[][3];

    return &D_80113488[arg0][arg1];
}

s32 n64_sched_u32_diff_wrap(u32 arg0, u32 arg1) {
    if (arg0 < arg1) {
        return arg1 - arg0;
    }
    return (0xFFFFFFFFU - arg0) + arg1 + 1;
}

void n64_sched_set_prof_limit(s32 arg0) {
    extern s32 D_801137d0;

    D_801137d0 = arg0;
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
    extern TimerSlot D_80113488[16][3];
    extern u32 D_801137d0;

    u64 dt;

    if (arg1 == 3) {
        n64_sched_prof_mark(arg0, 1, arg2);
        n64_sched_prof_mark(arg0, 2, arg2);
    }

    switch (arg2) {
        case 0:
            D_80113488[arg0][arg1].state = 1;
            break;
        case 1:
            if (D_80113488[arg0][arg1].state == 1) {
                D_80113488[arg0][arg1].state = 2;
            }
            D_80113488[arg0][arg1].t_start = (osGetTime() * 64ULL) / 3000ULL;
            break;
        case 2:
            D_80113488[arg0][arg1].t_end = (osGetTime() * 64ULL) / 3000ULL;
            dt = (s64)n64_sched_u32_diff_wrap((u32)D_80113488[arg0][arg1].t_start, (u32)D_80113488[arg0][arg1].t_end);
            if (D_80113488[arg0][arg1].state == 2) {
                D_80113488[arg0][arg1].t_sum = dt;
                D_80113488[arg0][arg1].count = 1;
                D_80113488[arg0][arg1].t_min = dt;
                D_80113488[arg0][arg1].t_max = dt;
                D_80113488[arg0][arg1].state = 0;
            } else if (D_80113488[arg0][arg1].count < D_801137d0) {
                D_80113488[arg0][arg1].t_sum += dt;
                if (D_80113488[arg0][arg1].t_max < dt) {
                    D_80113488[arg0][arg1].t_max = dt;
                }
                if (dt < D_80113488[arg0][arg1].t_min) {
                    D_80113488[arg0][arg1].t_min = dt;
                }
                D_80113488[arg0][arg1].count++;
            }
            break;
    }
}

void n64_sched_dispatch_rsp_task(void) {
    extern void *D_80112778;
    extern Task64 D_80112868[];

    extern u8 D_80112968[5];
    extern void *D_80112a20;

    s32 mask = func_800072e0();

    if (D_8011277e == 5) {
        func_80007300(mask);
        return;
    }
    {
        u8 s3;
        u8 a0 = 10;
        if (D_80112968[4] == 4) {
            a0 = 4;
        }
        if (D_8011277c == 4) {
            s3 = 11;
        } else if (D_80112968[3] == 4) {
            s3 = 3;
        } else if (D_80112968[0] == 4) {
            s3 = 0;
        } else if (D_80112968[1] == 4) {
            s3 = 1;
        } else if (D_80112968[2] == 4) {
            s3 = 2;
        } else {
            s3 = 10;
        }
        if (D_80112968[D_8011277d] == 4) {
            s3 = D_8011277d;
        }
        if (D_8011277e != 10) {
            func_80007300(mask);
            return;
        }
        {
            s32 id = s3;
            if (id == 11) {
                func_8000d460(D_80112778);
                func_8000d66c(D_80112778);
                D_8011277c = 6;
                D_8011277e = id;
            } else if (a0 != 10) {
                D_80112968[4] = 6;
                D_8011277e = 4;
                func_8000f020();
                func_8000d460(D_80112a20);
                func_8000d66c(D_80112a20);
                n64_sched_prof_mark(a0, 1, 1);
            } else if (s3 != 10 && (D_8011277d == 10 || s3 == D_8011277d)) {
                Task64 *t;
                D_80112968[id] = 6;
                D_8011277e = id;
                func_8000f020();
                t = &D_80112868[id];
                func_8000d460(t);
                func_8000d66c(t);
                n64_sched_prof_mark(id, 3, 1);
                D_8011277d = s3;
                func_80006f50(960);
            }
        }
    }
    func_80007300(mask);
}

void n64_sched_update_thread_prios(void) {
    extern s32 D_80112bf0;
    extern void func_8000db90(void *);

    if (D_801127c8 == 0) {
        func_8000dcb0(&D_80112da0);
    } else {
        func_8000db90(&D_80112da0);
    }
    if (D_801127cc != 0) {
        func_8000cdf0(&D_80112da0, 0x1E);
        func_8000cdf0(&D_80112bf0, 0x14);
        func_8000cdf0(&D_80112f50, 0x15);
        func_8000cdf0(&D_80113100, 0x15);
    } else if (D_80139e60 & 8) {
        func_8000cdf0(&D_80112da0, 0x1E);
        func_8000cdf0(&D_80112bf0, 0x14);
        func_8000cdf0(&D_80112f50, 0x15);
        func_8000cdf0(&D_80113100, 0x15);
    } else {
        func_8000cdf0(&D_80112bf0, 0x1E);
        func_8000cdf0(&D_80112f50, 0x1F);
        func_8000cdf0(&D_80113100, 0x1F);
        func_8000cdf0(&D_80112da0, 0x14);
    }
}

void n64_sched_set_audio_cb(s32 arg0) {
    extern s32 D_801127d8;

    D_801127d8 = arg0;
}

void n64_sched_clear_audio_cb(void) {
    extern s32 D_801127d8;

    D_801127d8 = 0;
}

void n64_sched_submit_audio_task(s32 arg0) {
    extern s32 D_80112a20;

    D_80112a20 = arg0;
    D_801137d4 = 1;
}

void n64_sched_wait_audio_done(void) {
    extern s32 func_8000c9e0();

    s32 sp10;

    func_8000c9e0(&D_80139fd0, &sp10, 1);
}

void n64_sched_set_vi_swap_enable(s32 arg0) {
    D_801127b8 = arg0;
}

void n64_sched_run_audio_step(void) {
    extern void func_8000c9e0(void *, s32, s32);
    extern void (*D_801127d8)(void);
    extern S80112968 D_80112968;

    func_8000c9e0(&D_80112a24, 0, 1);
    if (D_80112968.f04 == 0) {
        D_801137d4 = 0;
        n64_sched_prof_mark(4, 0, 1);
        D_80112781 = 4;
        D_80112968.f04 = 1;
        if (D_801127d8 != NULL) {
            D_801127d8();
        }
        D_80112968.f04 = 4;
        if (D_801137d4 == 0) {
            D_80112968.f04 = 8;
        }
        D_80112781 = 0xA;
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
    extern volatile s32 D_80112a1c;

    extern s32 func_8000c9e0(void *, s32 *, s32);

    s32 sp10;
    s32 var_s0;

    if (arg0 == 1) {
        return 0;
    }
    if (arg0 < 0) {
        return D_80112a1c;
    }
    var_s0 = arg0;
    if (var_s0 == 0) {
        var_s0 = 1;
        D_801127dc = D_80112a1c;
    }
    do {
        func_8000c9e0(&D_80139f50, &sp10, 1);
    } while (sp10 < (var_s0 + D_801127dc));
    D_801127dc = D_80112a1c;
}

void n64_sched_wait_fb_swap(void) {
    extern s32 func_8000c9e0();

    func_8000c9e0(&D_80139f30, 0, 1);
}

void n64_sched_wait_gfx_task0(void) {
    extern volatile s32 D_801127e0;

    extern s32 func_8000c9e0();

    while (1) {
        if (D_801127e4 == D_801127e0) {
            break;
        }
        func_8000c9e0(&D_80139f70, &D_801127e4, 1);
    }
}

s32 n64_sched_wait_gfx_task1(s32 arg0) {
    extern volatile s32 D_801127e0;

    extern s32 func_8000c9e0();

    if (arg0 != 0) {
        return 0;
    }
    if (D_801127e8 != D_801127e0) {
        while (D_801127e8 != D_801127e0) {
            func_8000c9e0(&D_80139f90, &D_801127e8, 1);
        }
    }
    return 1;
}

void n64_sched_wait_gfx_task2(s32 arg0) {
    extern s32 func_8000c9e0(void *, s32 *, s32);
    extern s32 D_801127e0;

    while (1) {
        if (D_801127ec == D_801127e0 + arg0) {
            return;
        }
        func_8000c9e0(&D_80139fb0, &D_801127ec, 1);
    }
}

void n64_sched_wait_gfx_task3(s32 arg0) {
    extern volatile s32 D_801127e0;
    extern void func_8000c9e0(void *, volatile void *, s32);

    while (1) {
        if (D_801127f0 == D_801127e0 + arg0) {
            return;
        }
        func_8000c9e0(&D_8013a100, &D_801127f0, 1);
    }
}

void n64_sched_reset_state(void) {
    extern u8 D_80112968[8];
    extern s32 D_80112a1c;

    D_80112968[0] = 8;
    D_80112968[1] = 8;
    D_80112968[2] = 8;
    D_80112968[3] = 8;
    D_80112968[6] = 8;
    D_80112968[4] = 0;
    D_80112968[5] = 0;
    D_80112a1c = 0;
    D_80139e60 |= 1;
    D_80139e60 &= ~2;
    D_80139e60 &= ~0x10;
    D_80139e60 &= ~0x20;
    D_801127f4 &= 0xF7;
}

void n64_sched_apply_vi_features(void) {
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a0_4;

    var_a0 = 2;
    if (D_801127f4 & 1) {
        var_a0 = 1;
    }
    func_8000e9d0(var_a0);
    var_a0_2 = 8;
    if (D_801127f4 & 2) {
        var_a0_2 = 4;
    }
    func_8000e9d0(var_a0_2);
    var_a0_3 = 0x20;
    if (D_801127f4 & 4) {
        var_a0_3 = 0x10;
    }
    func_8000e9d0(var_a0_3);
    var_a0_4 = 0x80;
    if (D_801127f4 & 8) {
        var_a0_4 = 0x40;
    }
    func_8000e9d0(var_a0_4);
}

s32 n64_sched_is_busy(void) {
    return (D_80139e60 & 0x60) != 0;
}

void n64_sched_idle_spin_loop(void) {
    for (;;) {
    }
}

void n64_sched_commit_vi_and_swap(s32 arg0) {
    extern S6bebc80 D_801129c8;

    D_80112978 = D_801129c8;
    func_8000e980(&D_80112978);
    n64_sched_apply_vi_features();
    if (D_801127b8 != 0) {
        func_8000ec60(arg0);
    }
}

void n64_sched_request_fb_swap(s32 arg0) {
    extern u8 D_80112968[8];

    s32 temp_s0;

    temp_s0 = os_disable_interrupts();
    if (D_80112968[1] == 2) {
        if (~D_80139e60 & 0x80) {
            D_80112968[1] = 3;
        } else {
            D_80139e60 |= 0x100;
        }
        n64_sched_commit_vi_and_swap(arg0);
    }
    os_enable_interrupts(temp_s0);
}

void n64_sched_signal_fb_swap(void) {
    extern u8 D_80112968[8];

    extern s32 func_8000cb60(void *, s32, s32);

    s32 temp_a0;

    temp_a0 = os_disable_interrupts();
    if (D_80112968[1] != 3) {
        if (D_80139e60 & 0x100) {
            D_80112968[1] = 3;
            D_80139e60 &= ~0x100;
        }
        os_enable_interrupts(temp_a0);
        return;
    }
    os_enable_interrupts(temp_a0);
    func_8000cb60(&D_80139f30, 0, 0);
}

void n64_sched_submit_custom_task(s32 arg0, s32 arg1) {
    extern s32 D_80112778;

    D_80112778 = arg0;
    if (arg1 != 0) {
        D_8011277c = 5;
        return;
    }
    D_8011277c = 4;
}

void n64_sched_set_audio_pause(s32 arg0) {
    extern s32 func_8000cb60();

    s32 temp_v0;

    D_80112784 = arg0;
    if ((arg0 == 0) && (D_80112788 != 0)) {
        do {
            func_8000cb60(&D_80112a24, 0, 0);
            temp_v0 = D_80112788 - 1;
            D_80112788 = temp_v0;
        } while (temp_v0 != 0);
    }
}

void n64_sched_main_thread_entry(void) {
    extern s32 D_801127e0;
    extern u8 D_80112868[][0x40];
    extern u8 D_80112968[];
    extern s32 D_80112a1c;
    extern OSThread D_80112bf0;
    extern s32 func_8000c9e0(void *, void *, s32);
    extern void func_8000cb60(void *, s32, s32);

    extern void func_80006d30(void *, void *, s32);
    extern void func_80006d60(void *, s32, void (*)(void), s32, void *, s32);
    extern void func_8000db90(void *);

    u32 msg;
    s32 saved;

    n64_sched_reset_state();
    romheap_init_audio_pool();
    gfx_task_system_init(D_80112868[0], D_80112868[1], D_80112868[2], D_80112868[3]);
    func_8000e920(&D_80139f10, 3, 1);
    func_8000c9e0(&D_80139f10, &msg, 1);
    func_8000cb60(&D_80139f10, 0, 0);
    func_80006d30(&D_80139f30, &D_8013a040, 1);
    func_80006d30(&D_80139f50, &D_8013a044, 1);
    func_80006d30(&D_80139f70, &D_8013a048, 1);
    func_80006d30(&D_80139f90, &D_8013a04c, 1);
    func_80006d30(&D_8013a100, &D_8013a118, 1);
    func_80006d30(&D_80139fb0, &D_8013a050, 1);
    D_80112bf0.f_12C |= 0x400;
    func_80006d60(&D_80112bf0, 2, boot_intro_main_entry, 0, &D_800bfca0, 0x1E);
    func_8000db90(&D_80112bf0);
    func_8000cec0(&D_80139ef0, (s64)D_801127b4, 0, &D_80139f10, 0xF);
    D_80139e60 &= ~0x80;
    func_80006d30(&D_80112a24, &D_8013a060, 0x14);
    func_80006d30(&D_80139fd0, &D_8013a0b0, 0x14);
    func_80006d60(&D_80112da0, 3, n64_sched_audio_thread_entry, 0, &D_800c04a0, 0x14);
    if (D_801127c8 != 0) {
        func_8000db90(&D_80112da0);
    }
    func_80006d60(&D_80112f50, 4, n64_sched_idle_spin_loop, 0, &D_800c24a0, 0x1F);
    func_80006d60(&D_80113100, 5, n64_sched_idle_spin_loop, 0, &D_800c34a0, 0x1F);
    func_80006d60(&D_801132b0, 8, sipak_thread_main, 0, &D_800c3ea0, 0x32);
    func_8000db90(&D_801132b0);
    D_80113478.f_0 = 1;
    D_80113478.f_4 = &D_80113480;
    D_80113480.f_0 = 4;
    D_80113480.f_4 = &D_80139f10;

    while (1) {
        func_8000c9e0(&D_80139f10, &msg, 1);
        switch (msg) {
        case 0:
            saved = os_disable_interrupts();
            sipak_send_request_msg(&D_80113478);
            os_enable_interrupts(saved);
            break;
        case 15:
            D_80112a18 = 1;
            saved = os_disable_interrupts();
            D_80139e60 |= 0x80;
            os_enable_interrupts(saved);
            break;
        case 5:
            saved = os_disable_interrupts();
            D_80139e60 |= 1;
            n64_sched_dispatch_rsp_task();
            n64_sched_update_thread_prios();
            os_enable_interrupts(saved);
            break;
        case 6:
            saved = os_disable_interrupts();
            D_80139e60 |= 8;
            n64_sched_dispatch_rsp_task();
            n64_sched_update_thread_prios();
            os_enable_interrupts(saved);
            break;
        case 1:
            saved = os_disable_interrupts();
            if (D_8011277e == 5) {
                if (func_8000db20(D_80112868[D_8011277f]) == 0) {
                    u8 v = D_8011277f;
                    D_8011277e = v;
                    D_80112968[v] = 6;
                }
                D_8011277f = 0xA;
            }
            n64_sched_prof_mark(D_8011277e, 1, 2);
            switch (D_8011277e) {
            case 0:
                D_80112968[0] = 7;
                break;
            case 1:
                D_80112968[1] = 7;
                break;
            case 2:
                D_80112968[2] = 7;
                break;
            case 3:
                D_80112968[3] = 7;
                D_80139e60 |= 4;
                break;
            case 11:
                D_8011277c = 8;
                fmvplay_rsp_done_callback();
                break;
            case 4:
                if (D_8011277c == 5) {
                    D_8011277c = 4;
                }
                func_8000cb60(&D_80139fd0, 1, 0);
                D_80139e60 &= ~4;
                if (~D_80139e60 & 2) {
                    D_80112968[4] = 8;
                } else {
                    D_80112968[4] = 0;
                    D_80139e60 &= ~2;
                }
                break;
            }
            D_8011277e = 0xA;
            n64_sched_dispatch_rsp_task();
            n64_sched_update_thread_prios();
            os_enable_interrupts(saved);
            break;
        case 2:
            saved = os_disable_interrupts();
            n64_sched_prof_mark(D_8011277d, 2, 2);
            switch (D_8011277d) {
            case 0:
                if (D_8011277f == 0) {
                    D_8011277f = 0xA;
                }
                D_80112968[0] = 8;
                while (func_8000c9e0(&D_80139f70, 0, 0) != -1) {
                }
                func_8000cb60(&D_80139f70, D_801127e0, 0);
                main_present_active_fb();
                break;
            case 1:
                if (D_8011277f == 1) {
                    D_8011277f = 0xA;
                }
                D_80112968[1] = 2;
                while (func_8000c9e0(&D_80139f90, 0, 0) != -1) {
                }
                func_8000cb60(&D_80139f90, D_801127e0, 0);
                main_present_active_fb();
                break;
            case 2:
                func_80006f00(&D_80112858);
                if (D_8011277f == 2) {
                    D_8011277f = 0xA;
                }
                D_80112968[2] = 8;
                while (func_8000c9e0(&D_80139fb0, 0, 0) != -1) {
                }
                func_8000cb60(&D_80139fb0, D_801127e0, 0);
                break;
            case 3:
                if (D_8011277f == 3) {
                    D_8011277f = 0xA;
                }
                D_80112968[3] = 8;
                while (func_8000c9e0(&D_8013a100, 0, 0) != -1) {
                }
                func_8000cb60(&D_8013a100, D_801127e0, 0);
                break;
            }
            D_8011277d = 0xA;
            n64_sched_dispatch_rsp_task();
            n64_sched_update_thread_prios();
            os_enable_interrupts(saved);
            break;
        case 3: {
            u32 val;
            saved = os_disable_interrupts();
            D_80112a1c++;
            val = (s32)(D_80112974[D_801127a8] * 0xBEBC2) / 127;
            if (val > 0xBEBC2U) {
                val = 0xBEBC2;
            }
            sipak_request_rumble_pattern(0, 0, val, 0xBEBC2 - val, 2);
            D_801127a8 ^= 1;
            func_8000dd70(&D_80139ef0);
            func_8000cec0(&D_80139ef0, (s64)D_801127b4, 0, &D_80139f10, 0xF);
            D_80139e60 &= ~0x80;
            if (D_80112a1c & 1) {
                if (D_801127d0 != 0) {
                    func_8000dd70(&D_80139e90);
                    func_8000cec0(&D_80139e90, (s64)D_801127b0, 0, &D_80139f10, 6);
                    D_80139e60 &= ~8;
                } else {
                    D_80139e60 |= 8;
                }
                if (D_801127d4 != 0) {
                    func_8000dd70(&D_80139e70);
                    func_8000cec0(&D_80139e70, (s64)D_801127ac, 0, &D_80139f10, 5);
                    D_80139e60 &= ~1;
                } else {
                    D_80139e60 |= 1;
                }
                if (D_80112968[4] == 8) {
                    D_80112968[4] = 0;
                } else {
                    D_80139e60 |= 2;
                }
                if (D_80112784 == 0) {
                    func_8000cb60(&D_80112a24, 0, 0);
                } else {
                    D_80112788++;
                }
            }
            func_8000cb60(&D_80139f10, 0, 0);
            if ((u32)D_801344c0 >= 2U) {
                if (D_801344c0 == 3) {
                    fmvplay_step_vblank_pipeline();
                    n64_sched_dispatch_rsp_task();
                    n64_sched_update_thread_prios();
                }
            } else {
                n64_sched_dispatch_rsp_task();
                n64_sched_update_thread_prios();
                while (func_8000c9e0(&D_80139f50, 0, 0) != -1) {
                }
                func_8000cb60(&D_80139f50, D_80112a1c, 0);
                os_enable_interrupts(saved);
                n64_sched_signal_fb_swap();
                main_present_fb_if_ready();
            }
            break;
        }
        case 4:
            func_80006778(&D_80113460);
            break;
        case 8:
            saved = os_disable_interrupts();
            func_8000ec10(1.0f);
            func_8000eb40(1.0f);
            func_8000e980((osTvType == 2) ? &D_80013450 : &D_80012b90);
            func_8000e350(1);
            func_8000dcb0(&D_80112bf0);
            func_8000dcb0(&D_80112f50);
            func_8000dcb0(&D_80113100);
            func_8000dcb0(&D_80112da0);
            func_800b2010();
            os_enable_interrupts(saved);
            sipak_request_motor_stop(0);
            func_8000dcb0(&D_80112a40);
            break;
        }
    }
}

void n64_sched_init_and_start(void) {
    extern s32 func_80006d30();
    extern s32 func_80006d60();
    extern s32 func_8000db90();

    func_8000e4c0(0xFE);
    func_80006d30(&D_80139f10, &D_80139ff0, 0x14);
    func_8000cc90(4, &D_80139f10, 1);
    func_8000cc90(9, &D_80139f10, 2);
    func_8000cc90(6, &D_80139f10, 0xA);
    func_8000cc90(0xE, &D_80139f10, 8);
    func_80006d60(&D_80112a40, 1, &n64_sched_main_thread_entry, 0, &D_800bdca0, 0x28);
    func_8000db90(&D_80112a40);
}

void n64_sched_noop_stub(void) {

}

void n64_sched_vi_adjust_hstart(S6cc58 *arg0, s32 arg1) {
    u32 v = arg0->f1c;

    arg0->f1c = ((((s32)(v >> 16) + arg1) % 65535) << 16) | (((s32)(v & 0xFFFF) + arg1) % 65535);
}

void n64_sched_vi_adjust_vstart(S_arg0 *arg0, s32 arg1) {
    u32 tmp;

    tmp = arg0->f30;
    arg0->f30 = ((((s32)(tmp >> 16) + arg1) % 65535) << 16) | (((s32)(tmp & 0xFFFF) + arg1) % 65535);
    tmp = arg0->f44;
    arg0->f44 = ((((s32)(tmp >> 16) + arg1) % 65535) << 16) | (((s32)(tmp & 0xFFFF) + arg1) % 65535);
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
    extern OSViMode D_801129c8;

    OSViMode mode;
    s32 off;
    u8 *tbl;
    u32 h0, h1, v0, v1;
    s32 yScale;

    D_801137e0 = arg2;
    D_801137e8 = arg3;
    D_801137d8 = (arg0 - arg2) - arg3;
    D_801137e4 = arg4;
    D_801137ec = arg5;
    D_801137dc = (arg1 - arg4) - arg5;

    tbl = D_80112800;
    off = arg11 * 4 + arg10 * 8;
    if (arg1 > 240) {
        off += 16;
    }
    {
        s32 off2 = (D_80000300 != 2) ? (off + 32) : off;
        s32 idx = *(s32 *)(tbl + off2);
        mode = D_80012af0[idx];
    }

    mode.comRegs.width = D_801137d8;
    mode.fldRegs[0].origin = D_801137d8 * 2 - 8;
    if (arg1 > 240) {
        mode.fldRegs[1].origin = D_801137d8 * 4 - 8;
    } else {
        mode.fldRegs[1].origin = D_801137d8 * 2 - 8;
    }

    h0 = (u32)(D_801137e0 * 640) / (u32)arg0;
    h1 = (u32)(D_801137e8 * 640) / (u32)arg0;
    v0 = (u32)(D_801137e4 * 480) / (u32)arg1;
    v1 = (u32)(D_801137ec * 480) / (u32)arg1;

    mode.comRegs.xScale = (arg0 << 10) / 640;
    yScale = (arg1 << 10) / 240;
    mode.fldRegs[0].yScale = yScale;
    mode.fldRegs[1].yScale = yScale;
    mode.comRegs.hStart = ((arg6 + h0) << 16) | (arg7 - h1);
    mode.fldRegs[0].vStart = ((arg8 + v0) << 16) | (arg9 - v1);
    v0 += 2;
    v1 -= 2;
    mode.fldRegs[1].vStart = ((arg8 + v0) << 16) | (arg9 - v1);

    D_801129c8 = mode;
}
