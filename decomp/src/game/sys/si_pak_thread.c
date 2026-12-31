/* game/sys/si_pak_thread.c (13 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"

typedef enum SiPakType {
    SIPAK_TYPE_NONE = 0,
    SIPAK_TYPE_PFS = 1,
    SIPAK_TYPE_RUMBLE_IDLE = 2,
    SIPAK_TYPE_RUMBLE_ACTIVE = 3
} SiPakType;

#define SIPAK_RUMBLE_MIN_STEP_TICKS  151U
#define SIPAK_RUMBLE_MIN_DELAY_TICKS 0x65U
#define SIPAK_PFS_MAX_FILES          16
#define SIPAK_SI_EVENT_QUEUE_LEN     4
#define SIPAK_OS_EVENT_SI            5
#define SIPAK_REQ_QUEUE_LEN          0x28
#define SIPAK_MSG_IDLE               1000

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
    RE2_PTR_CELL(void) reply_mq;
} SiRumbleStepParam;
typedef struct {
    s32 type;
    RE2_PTR_CELL(SiRumbleStepParam) param;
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
    RE2_PTR_CELL(SiRumbleStartParam) param;
} SiRumbleStartMsg;
typedef struct {
    s32 port;
    RE2_PTR_CELL(u32) result_ptr;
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
    RE2_PTR_CELL(s32) result_ptr;
    s32 reply_mq;
} SiPfsInitParam;
typedef struct {
    s32 port;
    RE2_PTR_CELL(u32) result_ptr;
    s32 offset;
    union {
        s32 word;
        struct {
            RE2_BE_QUAD(u8 pad0, u8 pad1, u8 pad2, u8 flag);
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
typedef struct { s32 port; RE2_PTR_CELL(s32) result_ptr; s32 reply_mq; } SiMotorProbeParam;
typedef struct {
    s32 type;
    union {
        RE2_PTR_CELL(SiRumbleReqParam) rumble;
        RE2_PTR_CELL(SiMotorProbeParam) probe;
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

typedef u64 OSTime;
typedef void *OSMesg;

extern void osYieldThread(void);
extern s32 osContInit(void *, void *, void *);
extern s32 osContStartReadData(void *);
extern s32 osMotorInit(void *, SiPfsHandleBuf *, s32);
extern s32 osMotorStart(SiPfsHandleBuf *);
extern s32 osMotorStop(SiPfsHandleBuf *);
extern s32 osPfsInitPak(void *, SiPfsHandleBuf *, s32);
extern u32 osPfsFileState(void *, s32, void *);
extern u32 osPfsAllocateFile(SiPfsHandleBuf *, u16, s32, void *, void *, s32, void *);
extern s32 osPfsReadWriteFile(SiPfsHandleBuf *, s32, u8, s32, s32, u8 *);
extern u32 osPfsFindFile(SiPfsHandleBuf *, u16, s32, void *, void *, void *);
extern void osCreateMesgQueue(void *, void *, s32);
extern void osSetEventMesg(s32, void *, s32);
extern s32 osSendMesg(void *, OSMesg, s32);
extern s32 osRecvMesg(void *, void *, s32);
extern s32 osSetTimer(void *, OSTime, OSTime, void *, OSMesg);

void sipak_send_request_msg(void *msg) {
    osSendMesg(&g_sipak_req_mq, msg, 0);
    osYieldThread();
}

void sipak_handle_read_controllers(SiReadContParam *param) {
    osContStartReadData(&g_sipak_si_event_mq);
    osRecvMesg(&g_sipak_si_event_mq, 0, 1);
    osSendMesg(RE2_PTR(void, param->reply_mq), RE2_PTR(void, param->reply_msg), 0);
}

void sipak_handle_motor_init(SiMotorProbeParam *param) {
    s32 reply_mq;
    s32 port;

    osContInit(&g_sipak_si_event_mq, &g_sipak_cont_pattern, &g_sipak_cont_status);
    port = param->port;
    *RE2_PTR_GET(param->result_ptr, s32) = osMotorInit(&g_sipak_si_event_mq, &g_sipak_pfs_handles[port], port);
    if (*RE2_PTR_GET(param->result_ptr, s32) == 0) {
        g_sipak_port_pak_types[param->port] = SIPAK_TYPE_RUMBLE_IDLE;
    } else {
        g_sipak_port_pak_types[param->port] = SIPAK_TYPE_NONE;
    }
    reply_mq = param->reply_mq;
    if (reply_mq != 0) {
        osSendMesg(RE2_PTR(void, reply_mq), NULL, 0);
    }
}

void sipak_handle_rumble_step(SiRumbleStepMsg *msg) {
    SiRumbleStepParam *s = RE2_PTR_GET(msg->param, SiRumbleStepParam);
    s32 idx = s->port;
    u32 delay;
    s32 z;

    if (g_sipak_port_pak_types[idx] == SIPAK_TYPE_RUMBLE_ACTIVE) {
        if (s->remaining_steps & 1) {
            if (s->off_time >= SIPAK_RUMBLE_MIN_STEP_TICKS || s->remaining_steps == 1) {
                delay = s->off_time;
                if ((RE2_PTR_ADDR(msg) << 1) & 1U) {
                    osSendMesg(msg, RE2_PTR(void, idx), delay);
                    return;
                }
                osMotorStop(&g_sipak_pfs_handles[idx]);
            } else {
                delay = 0;
            }
        } else {
            if (s->on_time >= SIPAK_RUMBLE_MIN_STEP_TICKS) {
                delay = s->on_time;
                if ((RE2_PTR_ADDR(msg) << 1) & 1U) {
                    osSendMesg(msg, RE2_PTR(void, idx), delay);
                    return;
                }
                osMotorStart(&g_sipak_pfs_handles[idx]);
            } else {
                delay = 0;
            }
        }
        if (--s->remaining_steps == 0) {
            g_sipak_port_pak_types[s->port] = SIPAK_TYPE_RUMBLE_IDLE;
            if (RE2_PTR_GET(s->reply_mq, void) != NULL) {
                z = 0; if ((RE2_PTR_ADDR(s) << 1) & 1U) { z = (s32)RE2_PTR_ADDR(s); } if ((RE2_PTR_ADDR(msg) << 1) & 1U) { osSendMesg(RE2_PTR_GET(s->reply_mq, void), RE2_PTR(void, 1), z); return; } osSendMesg(RE2_PTR_GET(s->reply_mq, void), RE2_PTR(void, z), z);
            }
        } else {
            if (delay != 0) {
                osSetTimer(&g_sipak_rumble_timer, (OSTime)delay, (OSTime)0, &g_sipak_req_mq, msg);
            } else {
                sipak_handle_rumble_step(msg);
            }
        }
        if ((RE2_PTR_ADDR(msg) << 1) & 1U) {
            osSendMesg(msg, RE2_PTR(void, delay), 0);
        }
    }
}

void sipak_handle_rumble_start(SiRumbleStartMsg *msg) {
    SiRumbleStartParam *sub = RE2_PTR_GET(msg->param, SiRumbleStartParam);
    u8 *p = &g_sipak_port_pak_types[sub->port];

    if (*p == SIPAK_TYPE_RUMBLE_IDLE) {
        u32 v;
        *p = SIPAK_TYPE_RUMBLE_ACTIVE;
        msg->type = SIPAK_MSG_RUMBLE_STEP;
        v = sub->init_delay;
        if (v >= SIPAK_RUMBLE_MIN_DELAY_TICKS) {
            osSetTimer(&g_sipak_rumble_timer, (OSTime)v, (OSTime)0, &g_sipak_req_mq, msg);
            return;
        }
        sipak_handle_rumble_step((SiRumbleStepMsg *)msg);
    }
}

void sipak_handle_motor_stop(s32 port) {
    void *pfs_handle;

    osContInit(&g_sipak_si_event_mq, &g_sipak_cont_pattern, &g_sipak_cont_status);
    pfs_handle = &g_sipak_pfs_handles[port];
    if (osMotorInit(&g_sipak_si_event_mq, pfs_handle, port) == 0) {
        osMotorStop(pfs_handle);
        osMotorStop(pfs_handle);
        osMotorStop(pfs_handle);
    }
}

void sipak_handle_pfs_init(SiPfsInitParam *param) {
    s32 port;

    port = param->port;
    *RE2_PTR_GET(param->result_ptr, s32) = osPfsInitPak(&g_sipak_si_event_mq, &g_sipak_pfs_handles[port], port);
    if (*RE2_PTR_GET(param->result_ptr, s32) == 0) {
        g_sipak_port_pak_types[param->port] = SIPAK_TYPE_PFS;
    } else {
        g_sipak_port_pak_types[param->port] = SIPAK_TYPE_NONE;
    }
    osSendMesg(RE2_PTR(void, param->reply_mq), NULL, 0);
}

void sipak_handle_pfs_list_files(SiPfsListParam *param) {
    s32 i;
    u32 ret;

    if (g_sipak_port_pak_types[param->port] != SIPAK_TYPE_PFS) {
        *RE2_PTR_GET(param->result_ptr, u32) = INVALID_IDX_U16;
        return;
    }
    *RE2_PTR_GET(param->result_ptr, u32) = 0;
    for (i = 0; i < SIPAK_PFS_MAX_FILES; i++) {
        ret = osPfsFileState(&g_sipak_pfs_handles[param->port], i, param->file_states[i]);
        param->file_errors[i] = ret;
        if (ret < (u32)SIPAK_PFS_ERR_INVALID) {
            if (ret != 0) {
                *RE2_PTR_GET(param->result_ptr, u32) = ret;
            }
        }
    }
    osSendMesg(RE2_PTR(void, param->reply_mq), NULL, 0);
}

void sipak_handle_pfs_rw_file(SiPfsRwParam *param) {
    *RE2_PTR_GET(param->result_ptr, u32) = osPfsFindFile(&g_sipak_pfs_handles[param->port], param->company_code, param->game_code, param->game_name, param->ext_name, &param->file_no);
    switch (*RE2_PTR_GET(param->result_ptr, u32)) {
    case SIPAK_PFS_ERR_NOPACK:
    case SIPAK_PFS_ERR_NEW_PACK:
    case SIPAK_PFS_ERR_INCONSISTENT:
    case SIPAK_PFS_ERR_CONTRFAIL:
        osSendMesg(RE2_PTR(void, param->reply_mq), NULL, 0);
        return;
    case SIPAK_PFS_ERR_INVALID:
        if (param->mode.word == 0) {
            osSendMesg(RE2_PTR(void, param->reply_mq), NULL, 0);
            return;
        }
        *RE2_PTR_GET(param->result_ptr, u32) = osPfsAllocateFile(&g_sipak_pfs_handles[param->port], param->company_code, param->game_code, param->game_name, param->ext_name, param->nbytes, &param->file_no);
        switch (*RE2_PTR_GET(param->result_ptr, u32)) {
        case SIPAK_PFS_ERR_NOPACK:
        case SIPAK_PFS_ERR_NEW_PACK:
        case SIPAK_PFS_ERR_INCONSISTENT:
        case SIPAK_PFS_ERR_CONTRFAIL:
        case SIPAK_PFS_ERR_INVALID:
        case SIPAK_PFS_ERR_DATA_FULL:
        case SIPAK_PFS_ERR_DIR_FULL:
        case SIPAK_PFS_ERR_EXIST:
            osSendMesg(RE2_PTR(void, param->reply_mq), NULL, 0);
            return;
        }
        break;
    }
    *RE2_PTR_GET(param->result_ptr, u32) = osPfsReadWriteFile(&g_sipak_pfs_handles[param->port], param->file_no, param->mode.bytes.flag, param->offset, param->nbytes, RE2_PTR(u8, param->data_buf));
    osSendMesg(RE2_PTR(void, param->reply_mq), NULL, 0);
}

void sipak_thread_main(void) {
    SiPakThreadMsg *msg;

    osCreateMesgQueue(&g_sipak_si_event_mq, &g_sipak_si_event_msg_buf, SIPAK_SI_EVENT_QUEUE_LEN);
    osSetEventMesg(SIPAK_OS_EVENT_SI, &g_sipak_si_event_mq, 1);
    osCreateMesgQueue(&g_sipak_req_mq, &g_sipak_req_msg_buf, SIPAK_REQ_QUEUE_LEN);
    osContInit(&g_sipak_si_event_mq, &g_sipak_cont_pattern, &g_sipak_cont_status);

    while (1) {
        g_sipak_last_msg_type = SIPAK_MSG_IDLE;
        osRecvMesg(&g_sipak_req_mq, &msg, 1);
        g_sipak_last_msg_type = msg->type;
        switch (msg->type) {
        case SIPAK_MSG_READ_CONTROLLERS:
            sipak_handle_read_controllers(RE2_PTR(SiReadContParam, msg->arg));
            break;
        case SIPAK_MSG_MOTOR_INIT:
            sipak_handle_motor_init(RE2_PTR(SiMotorProbeParam, msg->arg));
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
            sipak_handle_pfs_init(RE2_PTR(SiPfsInitParam, msg->arg));
            break;
        case SIPAK_MSG_PFS_LIST_FILES:
            sipak_handle_pfs_list_files(RE2_PTR(SiPfsListParam, msg->arg));
            break;
        case SIPAK_MSG_PFS_RW_FILE:
            sipak_handle_pfs_rw_file(RE2_PTR(SiPfsRwParam, msg->arg));
            break;
        }
    }
}

void sipak_request_rumble_pattern(s32 port, s32 init_delay, s32 on_time, s32 off_time, s32 step_count) {
    if (g_sipak_port_pak_types[port] == SIPAK_TYPE_RUMBLE_IDLE) {
        g_sipak_rumble_req_params[port].port = port;
        g_sipak_rumble_req_params[port].reply_mq = 0;
        g_sipak_rumble_req_params[port].init_delay = init_delay;
        g_sipak_rumble_req_params[port].on_time = on_time;
        g_sipak_rumble_req_params[port].off_time = off_time;
        g_sipak_rumble_req_params[port].step_count = step_count;
        g_sipak_port_req_msgs[port].type = SIPAK_MSG_RUMBLE_START;
        RE2_PTR_SET(g_sipak_port_req_msgs[port].arg.rumble, SiRumbleReqParam, &g_sipak_rumble_req_params[port]);
        sipak_send_request_msg(&g_sipak_port_req_msgs[port]);
    }
}

void sipak_request_motor_probe(s32 port) {
    RE2_PTR_SET(g_sipak_motor_probe_params[port].result_ptr, s32, &g_sipak_motor_probe_result);
    g_sipak_motor_probe_params[port].port = port;
    g_sipak_motor_probe_params[port].reply_mq = 0;
    g_sipak_port_req_msgs[port].type = SIPAK_MSG_MOTOR_INIT;
    RE2_PTR_SET(g_sipak_port_req_msgs[port].arg.probe, SiMotorProbeParam, &g_sipak_motor_probe_params[port]);
    sipak_send_request_msg(&g_sipak_port_req_msgs[port]);
}

void sipak_request_motor_stop(s32 port) {
    g_sipak_port_req_msgs[port].type = SIPAK_MSG_MOTOR_STOP;
    g_sipak_port_req_msgs[port].arg.port = port;
    sipak_send_request_msg(&g_sipak_port_req_msgs[port]);
}
