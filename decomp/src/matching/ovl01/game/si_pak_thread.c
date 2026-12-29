/* Merged Pure-C TU: ovl01/game/ovl01_mod_227 (13 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s32 f0;
    s32 f4;
    u32 f8;
    u32 fC;
    s32 f10;
    void *f14;
} S_sub;
typedef struct {
    s32 f0;
    S_sub *f4;
} S_arg0;
typedef struct {
    u8 raw[0x68];
} S_68;
typedef struct {
    s32 f0;
    u32 f4;
} Sub87c60;
typedef struct {
    s32 f0;
    Sub87c60 *f4;
} Arg87c60;
typedef struct {
    s32 f0;
    u32 *f4;
    u32 f8[16];
    u8 f48[16][0x20];
    s32 f248;
} S87e30;
typedef struct {
    u8 pad[0x68];
} PfsEntry;
typedef struct {
    s32 f00;
    u32 *f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
    u16 f1C;
    u8 f1E[4];
    u8 f22[0x12];
    s32 f34;
    s32 f38;
} Arg87f24;
typedef struct {
    s32 type;
    s32 arg;
} Msg_880d0;
typedef struct { s32 f0, f4, f8, fc, f10, f14; } S_a060;
typedef struct { s32 f0; S_a060 *f4; } S_a040;
typedef struct { s32 f0; void *f4; s32 f8; } S_a0c0;
typedef struct { s32 f0; S_a0c0 *f4; } S_a040_u11;
typedef struct {
    s32 a;
    s32 b;
} S_80088334;

extern s32 g_sipak_req_mq;
extern s32 g_sipak_si_event_mq;
extern s32 g_sipak_cont_pattern;
extern s32 g_sipak_cont_status;
extern s32 g_sipak_rumble_timer;
extern s32 g_sipak_last_msg_type;
extern s32 g_sipak_req_msg_buf;
extern s32 g_sipak_si_event_msg_buf;
extern S_a060 g_sipak_rumble_req_params[];
extern s32 g_sipak_motor_probe_result;
extern S_a0c0 g_sipak_motor_probe_params[];

extern s32 osYieldThread();
extern s32 osContStartReadData();
extern s32 osMotorInit();
extern void osMotorStart(S_68 *, s32, u32);
extern s32 osPfsInitPak();
extern u32 osPfsFileState(void *, s32, void *);
extern u32 osPfsAllocateFile(PfsEntry *, u16, s32, void *, void *, s32, void *);
extern u32 osPfsReadWriteFile(PfsEntry *, s32, u8, s32, s32, s32);
extern u32 osPfsFindFile(PfsEntry *, u16, s32, void *, void *, void *);
extern void osCreateMesgQueue(void *, void *, s32);
extern void osSetEventMesg(s32, void *, s32);

void sipak_send_request_msg(s32 arg0) {
    extern s32 osSendMesg();

    osSendMesg(&g_sipak_req_mq, arg0, 0);
    osYieldThread();
}

void sipak_handle_read_controllers(void *arg0) {
    extern s32 osRecvMesg();
    extern s32 osSendMesg();

    osContStartReadData(&g_sipak_si_event_mq);
    osRecvMesg(&g_sipak_si_event_mq, 0, 1);
    osSendMesg((*(s32 *)((s8 *)(arg0) + (4))), (*(s32 *)(arg0)), 0);
}

void sipak_handle_motor_init(void *arg0) {
    extern s32 osContInit();
    extern s32 osSendMesg();
    extern s32 g_sipak_pfs_handles;
    extern u8 g_sipak_port_pak_types[];

    s32 temp_a0;
    s32 temp_a2;

    osContInit(&g_sipak_si_event_mq, &g_sipak_cont_pattern, &g_sipak_cont_status);
    temp_a2 = (*(s32 *)(arg0));
    *(*(s32 **)((s8 *)(arg0) + (4))) = osMotorInit(&g_sipak_si_event_mq, (s32 *)((unsigned char *)&g_sipak_pfs_handles + (temp_a2 * 0x68)), temp_a2);
    if (*(*(s32 **)((s8 *)(arg0) + (4))) == 0) {
        g_sipak_port_pak_types[*(s32 *)(arg0)] = 2;
    } else {
        g_sipak_port_pak_types[*(s32 *)(arg0)] = 0;
    }
    temp_a0 = (*(s32 *)((s8 *)(arg0) + (8)));
    if (temp_a0 != 0) {
        osSendMesg(temp_a0, 0, 0);
    }
}

void sipak_handle_rumble_step(S_arg0 *arg0) {
    extern void osMotorStop(S_68 *, s32, u32);
    extern void osSendMesg(void *, s32, s32);
    extern void osSetTimer(void *, u64, u64, void *, void *);
    extern S_68 g_sipak_pfs_handles[];
    extern u8 g_sipak_port_pak_types[];

    S_sub *s = arg0->f4;
    s32 idx = s->f0;
    u32 delay;
    s32 z;

    if (g_sipak_port_pak_types[idx] == 3) {
        if (s->f10 & 1) {
            if (s->fC >= 151U || s->f10 == 1) {
                delay = s->fC;
                osMotorStop(&g_sipak_pfs_handles[idx], idx, delay);
            } else {
                delay = 0;
            }
        } else {
            if (s->f8 >= 151U) {
                delay = s->f8;
                osMotorStart(&g_sipak_pfs_handles[idx], idx, delay);
            } else {
                delay = 0;
            }
        }
        if (--s->f10 == 0) {
            g_sipak_port_pak_types[s->f0] = 2;
            if (s->f14 != NULL) {
                z = 0; if (((u32)s << 1) & 1U) { z = (s32)s; } if (((u32)arg0 << 1) & 1U) { osSendMesg(s->f14, 1, z); return; } osSendMesg(s->f14, z, z);
            }
        } else {
            if (delay != 0) {
                osSetTimer(&g_sipak_rumble_timer, delay, 0, &g_sipak_req_mq, arg0);
            } else {
                sipak_handle_rumble_step(arg0);
            }
        }
        if (((u32)arg0 << 1) & 1U) {
            osSendMesg(arg0, delay, 0);
        }
    }
}

void sipak_handle_rumble_start(Arg87c60 *arg0) {
    extern void osSetTimer(void *, void *, u64, u64, void *, void *);
    extern u8 g_sipak_port_pak_types[];

    Sub87c60 *sub = arg0->f4;
    u8 *p = &g_sipak_port_pak_types[sub->f0];

    if (*p == 2) {
        u32 v;
        *p = 3;
        arg0->f0 = 8;
        v = sub->f4;
        if (v >= 0x65U) {
            osSetTimer(&g_sipak_rumble_timer, arg0, v, 0, &g_sipak_req_mq, arg0);
            return;
        }
        sipak_handle_rumble_step(arg0);
    }
}

void sipak_handle_motor_stop(s32 arg0) {
    extern s32 osContInit();
    extern s32 osMotorStop();
    extern s32 g_sipak_pfs_handles;

    void *temp_s0;

    osContInit(&g_sipak_si_event_mq, &g_sipak_cont_pattern, &g_sipak_cont_status);
    temp_s0 = (s32 *)((unsigned char *)&g_sipak_pfs_handles + (arg0 * 0x68));
    if (osMotorInit(&g_sipak_si_event_mq, temp_s0, arg0) == 0) {
        osMotorStop(temp_s0);
        osMotorStop(temp_s0);
        osMotorStop(temp_s0);
    }
}

void sipak_handle_pfs_init(void *arg0) {
    extern s32 osSendMesg();
    extern s32 g_sipak_pfs_handles;
    extern s32 g_sipak_port_pak_types;

    s32 temp_a2;

    temp_a2 = (*(s32 *)(arg0));
    *(*(s32 **)((s8 *)(arg0) + (4))) = osPfsInitPak(&g_sipak_si_event_mq, (s32 *)((unsigned char *)&g_sipak_pfs_handles + (temp_a2 * 0x68)), temp_a2);
    if (*(*(s32 **)((s8 *)(arg0) + (4))) == 0) {
        *((u8 *)((unsigned char *)&g_sipak_port_pak_types + (*(s32 *)(arg0)))) = 1;
    } else {
        *((u8 *)((unsigned char *)&g_sipak_port_pak_types + (*(s32 *)(arg0)))) = 0;
    }
    osSendMesg((*(s32 *)((s8 *)(arg0) + (8))), 0, 0);
}

void sipak_handle_pfs_list_files(S87e30 *arg0) {
    extern void osSendMesg(s32, s32, s32);
    extern u8 g_sipak_pfs_handles[][0x68];
    extern u8 g_sipak_port_pak_types[];

    s32 i;
    u32 ret;

    if (g_sipak_port_pak_types[arg0->f0] != 1) {
        *arg0->f4 = 0xFFFF;
        return;
    }
    *arg0->f4 = 0;
    for (i = 0; i < 16; i++) {
        ret = osPfsFileState(g_sipak_pfs_handles[arg0->f0], i, arg0->f48[i]);
        arg0->f8[i] = ret;
        if (ret < 5U) {
            if (ret != 0) {
                *arg0->f4 = ret;
            }
        }
    }
    osSendMesg(arg0->f248, 0, 0);
}

void sipak_handle_pfs_rw_file(Arg87f24 *arg0) {
    extern void osSendMesg(s32, s32, s32);
    extern PfsEntry g_sipak_pfs_handles[];

    *arg0->f04 = osPfsFindFile(&g_sipak_pfs_handles[arg0->f00], arg0->f1C, arg0->f18, arg0->f22, arg0->f1E, &arg0->f10);
    switch (*arg0->f04) {
    case 1:
    case 2:
    case 3:
    case 4:
        osSendMesg(arg0->f38, 0, 0);
        return;
    case 5:
        if (arg0->f0C == 0) {
            osSendMesg(arg0->f38, 0, 0);
            return;
        }
        *arg0->f04 = osPfsAllocateFile(&g_sipak_pfs_handles[arg0->f00], arg0->f1C, arg0->f18, arg0->f22, arg0->f1E, arg0->f14, &arg0->f10);
        switch (*arg0->f04) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
        case 8:
        case 9:
            osSendMesg(arg0->f38, 0, 0);
            return;
        }
        break;
    }
    *arg0->f04 = osPfsReadWriteFile(&g_sipak_pfs_handles[arg0->f00], arg0->f10, *((u8 *)arg0 + 0xF), arg0->f08, arg0->f14, arg0->f34);
    osSendMesg(arg0->f38, 0, 0);
}

void sipak_thread_main(void) {
    extern void osContInit(void *, void *, void *);
    extern void osRecvMesg(void *, void *, s32);

    Msg_880d0 *msg;

    osCreateMesgQueue(&g_sipak_si_event_mq, &g_sipak_si_event_msg_buf, 4);
    osSetEventMesg(5, &g_sipak_si_event_mq, 1);
    osCreateMesgQueue(&g_sipak_req_mq, &g_sipak_req_msg_buf, 0x28);
    osContInit(&g_sipak_si_event_mq, &g_sipak_cont_pattern, &g_sipak_cont_status);

    while (1) {
        g_sipak_last_msg_type = 1000;
        osRecvMesg(&g_sipak_req_mq, &msg, 1);
        g_sipak_last_msg_type = msg->type;
        switch (msg->type) {
        case 1:
            sipak_handle_read_controllers(msg->arg);
            break;
        case 2:
            sipak_handle_motor_init(msg->arg);
            break;
        case 4:
            sipak_handle_motor_stop(msg->arg);
            break;
        case 3:
            sipak_handle_rumble_start(msg);
            break;
        case 8:
            sipak_handle_rumble_step(msg);
            break;
        case 5:
            sipak_handle_pfs_init(msg->arg);
            break;
        case 6:
            sipak_handle_pfs_list_files(msg->arg);
            break;
        case 7:
            sipak_handle_pfs_rw_file(msg->arg);
            break;
        }
    }
}

void sipak_request_rumble_pattern(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern u8 g_sipak_port_pak_types[];
    extern S_a040 g_sipak_port_req_msgs[];

    if (g_sipak_port_pak_types[arg0] == 2) {
        g_sipak_rumble_req_params[arg0].f0 = arg0;
        g_sipak_rumble_req_params[arg0].f14 = 0;
        g_sipak_rumble_req_params[arg0].f4 = arg1;
        g_sipak_rumble_req_params[arg0].f8 = arg2;
        g_sipak_rumble_req_params[arg0].fc = arg3;
        g_sipak_rumble_req_params[arg0].f10 = arg4;
        g_sipak_port_req_msgs[arg0].f0 = 3;
        g_sipak_port_req_msgs[arg0].f4 = &g_sipak_rumble_req_params[arg0];
        sipak_send_request_msg(&g_sipak_port_req_msgs[arg0]);
    }
}

void sipak_request_motor_probe(s32 arg0) {
    extern S_a040_u11 g_sipak_port_req_msgs[];

    g_sipak_motor_probe_params[arg0].f4 = &g_sipak_motor_probe_result;
    g_sipak_motor_probe_params[arg0].f0 = arg0;
    g_sipak_motor_probe_params[arg0].f8 = 0;
    g_sipak_port_req_msgs[arg0].f0 = 2;
    g_sipak_port_req_msgs[arg0].f4 = &g_sipak_motor_probe_params[arg0];
    sipak_send_request_msg(&g_sipak_port_req_msgs[arg0]);
}

void sipak_request_motor_stop(s32 arg0) {
    extern S_80088334 g_sipak_port_req_msgs[];

    g_sipak_port_req_msgs[arg0].a = 4;
    g_sipak_port_req_msgs[arg0].b = arg0;
    sipak_send_request_msg(&g_sipak_port_req_msgs[arg0]);
}
