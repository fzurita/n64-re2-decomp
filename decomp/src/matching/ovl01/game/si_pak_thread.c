/* ovl01/game/si_pak_thread.c (13 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef enum SiPfsErrCode {
    SIPAK_PFS_ERR_NOPACK = 1,
    SIPAK_PFS_ERR_NEW_PACK = 2,
    SIPAK_PFS_ERR_INCONSISTENT = 3,
    SIPAK_PFS_ERR_CONTRFAIL = 4,
    SIPAK_PFS_ERR_INVALID = 5,
    SIPAK_PFS_ERR_DATA_FULL = 7,
    SIPAK_PFS_ERR_DIR_FULL = 8,
    SIPAK_PFS_ERR_EXIST = 9
} SiPfsErrCode;

typedef enum SiPakMsgType {
    SIPAK_MSG_READ_CONTROLLERS = 1,
    SIPAK_MSG_MOTOR_INIT = 2,
    SIPAK_MSG_RUMBLE_START = 3,
    SIPAK_MSG_MOTOR_STOP = 4,
    SIPAK_MSG_PFS_INIT = 5,
    SIPAK_MSG_PFS_LIST_FILES = 6,
    SIPAK_MSG_PFS_RW_FILE = 7,
    SIPAK_MSG_RUMBLE_STEP = 8
} SiPakMsgType;

typedef struct {
    s32 port;
    s32 init_delay;
    u32 on_time;
    u32 off_time;
    s32 remaining_steps;
    void *reply_mq;
} SiRumbleStepParam;
typedef struct {
    s32 type;
    SiRumbleStepParam *param;
} SiRumbleStepMsg;
typedef struct {
    u8 raw[0x68];
} SiPfsHandleBuf;
typedef struct {
    s32 port;
    u32 init_delay;
} SiRumbleStartParam;
typedef struct {
    s32 type;
    SiRumbleStartParam *param;
} SiRumbleStartMsg;
typedef struct {
    s32 port;
    u32 *result_ptr;
    u32 file_errors[16];
    u8 file_states[16][0x20];
    s32 reply_mq;
} SiPfsListParam;
typedef struct {
    s32 reply_msg;
    s32 reply_mq;
} SiReadContParam;
typedef struct {
    s32 port;
    s32 *result_ptr;
    s32 reply_mq;
} SiPfsInitParam;
typedef struct {
    s32 port;
    u32 *result_ptr;
    s32 offset;
    union {
        s32 word;
        struct {
            u8 pad[3];
            u8 flag;
        } bytes;
    } mode;
    s32 file_no;
    s32 nbytes;
    s32 game_code;
    u16 company_code;
    u8 ext_name[4];
    u8 game_name[0x12];
    s32 data_buf;
    s32 reply_mq;
} SiPfsRwParam;
typedef struct {
    s32 type;
    s32 arg;
} SiPakThreadMsg;
typedef struct { s32 port, init_delay, on_time, off_time, step_count, reply_mq; } SiRumbleReqParam;
typedef struct { s32 port; s32 *result_ptr; s32 reply_mq; } SiMotorProbeParam;
typedef struct {
    s32 type;
    union {
        SiRumbleReqParam *rumble;
        SiMotorProbeParam *probe;
        s32 port;
    } arg;
} SiPortReqMsg;

extern s32 g_sipak_req_mq;
extern s32 g_sipak_si_event_mq;
extern s32 g_sipak_cont_pattern;
extern s32 g_sipak_cont_status;
extern s32 g_sipak_rumble_timer;
extern s32 g_sipak_last_msg_type;
extern s32 g_sipak_req_msg_buf;
extern s32 g_sipak_si_event_msg_buf;
extern SiPfsHandleBuf g_sipak_pfs_handles[];
extern u8 g_sipak_port_pak_types[];
extern SiPortReqMsg g_sipak_port_req_msgs[];
extern SiRumbleReqParam g_sipak_rumble_req_params[];
extern s32 g_sipak_motor_probe_result;
extern SiMotorProbeParam g_sipak_motor_probe_params[];

extern s32 osYieldThread();
extern s32 osContInit(void *, void *, void *);
extern s32 osContStartReadData();
extern s32 osMotorInit();
extern void osMotorStart(SiPfsHandleBuf *, s32, u32);
extern s32 osMotorStop();
extern s32 osPfsInitPak();
extern u32 osPfsFileState(void *, s32, void *);
extern u32 osPfsAllocateFile(SiPfsHandleBuf *, u16, s32, void *, void *, s32, void *);
extern u32 osPfsReadWriteFile(SiPfsHandleBuf *, s32, u8, s32, s32, s32);
extern u32 osPfsFindFile(SiPfsHandleBuf *, u16, s32, void *, void *, void *);
extern void osCreateMesgQueue(void *, void *, s32);
extern void osSetEventMesg(s32, void *, s32);
extern s32 osSendMesg();
extern s32 osRecvMesg(void *, void *, s32);
extern s32 osSetTimer();

void sipak_send_request_msg(s32 arg0) {
    osSendMesg(&g_sipak_req_mq, arg0, 0);
    osYieldThread();
}

void sipak_handle_read_controllers(SiReadContParam *arg0) {
    osContStartReadData(&g_sipak_si_event_mq);
    osRecvMesg(&g_sipak_si_event_mq, 0, 1);
    osSendMesg(arg0->reply_mq, arg0->reply_msg, 0);
}

void sipak_handle_motor_init(SiMotorProbeParam *arg0) {
    s32 temp_a0;
    s32 temp_a2;

    osContInit(&g_sipak_si_event_mq, &g_sipak_cont_pattern, &g_sipak_cont_status);
    temp_a2 = arg0->port;
    *arg0->result_ptr = osMotorInit(&g_sipak_si_event_mq, &g_sipak_pfs_handles[temp_a2], temp_a2);
    if (*arg0->result_ptr == 0) {
        g_sipak_port_pak_types[arg0->port] = 2;
    } else {
        g_sipak_port_pak_types[arg0->port] = 0;
    }
    temp_a0 = arg0->reply_mq;
    if (temp_a0 != 0) {
        osSendMesg(temp_a0, 0, 0);
    }
}

void sipak_handle_rumble_step(SiRumbleStepMsg *arg0) {
    SiRumbleStepParam *s = arg0->param;
    s32 idx = s->port;
    u32 delay;
    s32 z;

    if (g_sipak_port_pak_types[idx] == 3) {
        if (s->remaining_steps & 1) {
            if (s->off_time >= 151U || s->remaining_steps == 1) {
                delay = s->off_time;
                osMotorStop(&g_sipak_pfs_handles[idx], idx, delay);
            } else {
                delay = 0;
            }
        } else {
            if (s->on_time >= 151U) {
                delay = s->on_time;
                osMotorStart(&g_sipak_pfs_handles[idx], idx, delay);
            } else {
                delay = 0;
            }
        }
        if (--s->remaining_steps == 0) {
            g_sipak_port_pak_types[s->port] = 2;
            if (s->reply_mq != NULL) {
                z = 0; if (((u32)s << 1) & 1U) { z = (s32)s; } if (((u32)arg0 << 1) & 1U) { osSendMesg(s->reply_mq, 1, z); return; } osSendMesg(s->reply_mq, z, z);
            }
        } else {
            if (delay != 0) {
                osSetTimer(&g_sipak_rumble_timer, (u64)delay, (u64)0, &g_sipak_req_mq, arg0);
            } else {
                sipak_handle_rumble_step(arg0);
            }
        }
        if (((u32)arg0 << 1) & 1U) {
            osSendMesg(arg0, delay, 0);
        }
    }
}

void sipak_handle_rumble_start(SiRumbleStartMsg *arg0) {
    SiRumbleStartParam *sub = arg0->param;
    u8 *p = &g_sipak_port_pak_types[sub->port];

    if (*p == 2) {
        u32 v;
        *p = 3;
        arg0->type = 8;
        v = sub->init_delay;
        if (v >= 0x65U) {
            osSetTimer(&g_sipak_rumble_timer, arg0, (u64)v, (u64)0, &g_sipak_req_mq, arg0);
            return;
        }
        sipak_handle_rumble_step((SiRumbleStepMsg *)arg0);
    }
}

void sipak_handle_motor_stop(s32 arg0) {
    void *temp_s0;

    osContInit(&g_sipak_si_event_mq, &g_sipak_cont_pattern, &g_sipak_cont_status);
    temp_s0 = &g_sipak_pfs_handles[arg0];
    if (osMotorInit(&g_sipak_si_event_mq, temp_s0, arg0) == 0) {
        osMotorStop(temp_s0);
        osMotorStop(temp_s0);
        osMotorStop(temp_s0);
    }
}

void sipak_handle_pfs_init(SiPfsInitParam *arg0) {
    s32 temp_a2;

    temp_a2 = arg0->port;
    *arg0->result_ptr = osPfsInitPak(&g_sipak_si_event_mq, &g_sipak_pfs_handles[temp_a2], temp_a2);
    if (*arg0->result_ptr == 0) {
        g_sipak_port_pak_types[arg0->port] = 1;
    } else {
        g_sipak_port_pak_types[arg0->port] = 0;
    }
    osSendMesg(arg0->reply_mq, 0, 0);
}

void sipak_handle_pfs_list_files(SiPfsListParam *arg0) {
    s32 i;
    u32 ret;

    if (g_sipak_port_pak_types[arg0->port] != 1) {
        *arg0->result_ptr = 0xFFFF;
        return;
    }
    *arg0->result_ptr = 0;
    for (i = 0; i < 16; i++) {
        ret = osPfsFileState(&g_sipak_pfs_handles[arg0->port], i, arg0->file_states[i]);
        arg0->file_errors[i] = ret;
        if (ret < 5U) {
            if (ret != 0) {
                *arg0->result_ptr = ret;
            }
        }
    }
    osSendMesg(arg0->reply_mq, 0, 0);
}

void sipak_handle_pfs_rw_file(SiPfsRwParam *arg0) {
    *arg0->result_ptr = osPfsFindFile(&g_sipak_pfs_handles[arg0->port], arg0->company_code, arg0->game_code, arg0->game_name, arg0->ext_name, &arg0->file_no);
    switch (*arg0->result_ptr) {
    case SIPAK_PFS_ERR_NOPACK:
    case SIPAK_PFS_ERR_NEW_PACK:
    case SIPAK_PFS_ERR_INCONSISTENT:
    case SIPAK_PFS_ERR_CONTRFAIL:
        osSendMesg(arg0->reply_mq, 0, 0);
        return;
    case SIPAK_PFS_ERR_INVALID:
        if (arg0->mode.word == 0) {
            osSendMesg(arg0->reply_mq, 0, 0);
            return;
        }
        *arg0->result_ptr = osPfsAllocateFile(&g_sipak_pfs_handles[arg0->port], arg0->company_code, arg0->game_code, arg0->game_name, arg0->ext_name, arg0->nbytes, &arg0->file_no);
        switch (*arg0->result_ptr) {
        case SIPAK_PFS_ERR_NOPACK:
        case SIPAK_PFS_ERR_NEW_PACK:
        case SIPAK_PFS_ERR_INCONSISTENT:
        case SIPAK_PFS_ERR_CONTRFAIL:
        case SIPAK_PFS_ERR_INVALID:
        case SIPAK_PFS_ERR_DATA_FULL:
        case SIPAK_PFS_ERR_DIR_FULL:
        case SIPAK_PFS_ERR_EXIST:
            osSendMesg(arg0->reply_mq, 0, 0);
            return;
        }
        break;
    }
    *arg0->result_ptr = osPfsReadWriteFile(&g_sipak_pfs_handles[arg0->port], arg0->file_no, arg0->mode.bytes.flag, arg0->offset, arg0->nbytes, arg0->data_buf);
    osSendMesg(arg0->reply_mq, 0, 0);
}

void sipak_thread_main(void) {
    SiPakThreadMsg *msg;

    osCreateMesgQueue(&g_sipak_si_event_mq, &g_sipak_si_event_msg_buf, 4);
    osSetEventMesg(5, &g_sipak_si_event_mq, 1);
    osCreateMesgQueue(&g_sipak_req_mq, &g_sipak_req_msg_buf, 0x28);
    osContInit(&g_sipak_si_event_mq, &g_sipak_cont_pattern, &g_sipak_cont_status);

    while (1) {
        g_sipak_last_msg_type = 1000;
        osRecvMesg(&g_sipak_req_mq, &msg, 1);
        g_sipak_last_msg_type = msg->type;
        switch (msg->type) {
        case SIPAK_MSG_READ_CONTROLLERS:
            sipak_handle_read_controllers((SiReadContParam *)msg->arg);
            break;
        case SIPAK_MSG_MOTOR_INIT:
            sipak_handle_motor_init((SiMotorProbeParam *)msg->arg);
            break;
        case SIPAK_MSG_MOTOR_STOP:
            sipak_handle_motor_stop(msg->arg);
            break;
        case SIPAK_MSG_RUMBLE_START:
            sipak_handle_rumble_start((SiRumbleStartMsg *)msg);
            break;
        case SIPAK_MSG_RUMBLE_STEP:
            sipak_handle_rumble_step((SiRumbleStepMsg *)msg);
            break;
        case SIPAK_MSG_PFS_INIT:
            sipak_handle_pfs_init((SiPfsInitParam *)msg->arg);
            break;
        case SIPAK_MSG_PFS_LIST_FILES:
            sipak_handle_pfs_list_files((SiPfsListParam *)msg->arg);
            break;
        case SIPAK_MSG_PFS_RW_FILE:
            sipak_handle_pfs_rw_file((SiPfsRwParam *)msg->arg);
            break;
        }
    }
}

void sipak_request_rumble_pattern(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (g_sipak_port_pak_types[arg0] == 2) {
        g_sipak_rumble_req_params[arg0].port = arg0;
        g_sipak_rumble_req_params[arg0].reply_mq = 0;
        g_sipak_rumble_req_params[arg0].init_delay = arg1;
        g_sipak_rumble_req_params[arg0].on_time = arg2;
        g_sipak_rumble_req_params[arg0].off_time = arg3;
        g_sipak_rumble_req_params[arg0].step_count = arg4;
        g_sipak_port_req_msgs[arg0].type = 3;
        g_sipak_port_req_msgs[arg0].arg.rumble = &g_sipak_rumble_req_params[arg0];
        sipak_send_request_msg((s32)&g_sipak_port_req_msgs[arg0]);
    }
}

void sipak_request_motor_probe(s32 arg0) {
    g_sipak_motor_probe_params[arg0].result_ptr = &g_sipak_motor_probe_result;
    g_sipak_motor_probe_params[arg0].port = arg0;
    g_sipak_motor_probe_params[arg0].reply_mq = 0;
    g_sipak_port_req_msgs[arg0].type = 2;
    g_sipak_port_req_msgs[arg0].arg.probe = &g_sipak_motor_probe_params[arg0];
    sipak_send_request_msg((s32)&g_sipak_port_req_msgs[arg0]);
}

void sipak_request_motor_stop(s32 arg0) {
    g_sipak_port_req_msgs[arg0].type = 4;
    g_sipak_port_req_msgs[arg0].arg.port = arg0;
    sipak_send_request_msg((s32)&g_sipak_port_req_msgs[arg0]);
}
