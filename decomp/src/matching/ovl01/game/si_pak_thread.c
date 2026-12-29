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

extern s32 D_8013a230;
extern s32 D_8013a2f0;
extern s32 D_80129e90;
extern s32 D_8013a340;
extern s32 D_8013a320;
extern s32 D_8012a038;
extern s32 D_8013a250;
extern s32 D_8013a310;
extern S_a060 D_8012a060[];
extern s32 D_8012a03c;
extern S_a0c0 D_8012a0c0[];

extern s32 func_80011390();
extern s32 func_800066f0();
extern s32 func_800082d0();
extern void func_80008110(S_68 *, s32, u32);
extern s32 func_8000ac00();
extern u32 func_8000a6c0(void *, s32, void *);
extern u32 func_80009640(PfsEntry *, u16, s32, void *, void *, s32, void *);
extern u32 func_8000b7c0(PfsEntry *, s32, u8, s32, s32, s32);
extern u32 func_8000bbf0(PfsEntry *, u16, s32, void *, void *, void *);
extern void func_80006d30(void *, void *, s32);
extern void func_8000cc90(s32, void *, s32);

void sipak_send_request_msg(s32 arg0) {
    extern s32 func_8000cb60();

    func_8000cb60(&D_8013a230, arg0, 0);
    func_80011390();
}

void sipak_handle_read_controllers(void *arg0) {
    extern s32 func_8000c9e0();
    extern s32 func_8000cb60();

    func_800066f0(&D_8013a2f0);
    func_8000c9e0(&D_8013a2f0, 0, 1);
    func_8000cb60((*(s32 *)((s8 *)(arg0) + (4))), (*(s32 *)(arg0)), 0);
}

void sipak_handle_motor_init(void *arg0) {
    extern s32 func_800068d0();
    extern s32 func_8000cb60();
    extern s32 D_80129e94;
    extern u8 D_8012a034[];

    s32 temp_a0;
    s32 temp_a2;

    func_800068d0(&D_8013a2f0, &D_80129e90, &D_8013a340);
    temp_a2 = (*(s32 *)(arg0));
    *(*(s32 **)((s8 *)(arg0) + (4))) = func_800082d0(&D_8013a2f0, (s32 *)((unsigned char *)&D_80129e94 + (temp_a2 * 0x68)), temp_a2);
    if (*(*(s32 **)((s8 *)(arg0) + (4))) == 0) {
        D_8012a034[*(s32 *)(arg0)] = 2;
    } else {
        D_8012a034[*(s32 *)(arg0)] = 0;
    }
    temp_a0 = (*(s32 *)((s8 *)(arg0) + (8)));
    if (temp_a0 != 0) {
        func_8000cb60(temp_a0, 0, 0);
    }
}

void sipak_handle_rumble_step(S_arg0 *arg0) {
    extern void func_80007f50(S_68 *, s32, u32);
    extern void func_8000cb60(void *, s32, s32);
    extern void func_8000cec0(void *, u64, u64, void *, void *);
    extern S_68 D_80129e94[];
    extern u8 D_8012a034[];

    S_sub *s = arg0->f4;
    s32 idx = s->f0;
    u32 delay;
    s32 z;

    if (D_8012a034[idx] == 3) {
        if (s->f10 & 1) {
            if (s->fC >= 151U || s->f10 == 1) {
                delay = s->fC;
                func_80007f50(&D_80129e94[idx], idx, delay);
            } else {
                delay = 0;
            }
        } else {
            if (s->f8 >= 151U) {
                delay = s->f8;
                func_80008110(&D_80129e94[idx], idx, delay);
            } else {
                delay = 0;
            }
        }
        if (--s->f10 == 0) {
            D_8012a034[s->f0] = 2;
            if (s->f14 != NULL) {
                z = 0; if (((u32)s << 1) & 1U) { z = (s32)s; } if (((u32)arg0 << 1) & 1U) { func_8000cb60(s->f14, 1, z); return; } func_8000cb60(s->f14, z, z);
            }
        } else {
            if (delay != 0) {
                func_8000cec0(&D_8013a320, delay, 0, &D_8013a230, arg0);
            } else {
                sipak_handle_rumble_step(arg0);
            }
        }
        if (((u32)arg0 << 1) & 1U) {
            func_8000cb60(arg0, delay, 0);
        }
    }
}

void sipak_handle_rumble_start(Arg87c60 *arg0) {
    extern void func_8000cec0(void *, void *, u64, u64, void *, void *);
    extern u8 D_8012a034[];

    Sub87c60 *sub = arg0->f4;
    u8 *p = &D_8012a034[sub->f0];

    if (*p == 2) {
        u32 v;
        *p = 3;
        arg0->f0 = 8;
        v = sub->f4;
        if (v >= 0x65U) {
            func_8000cec0(&D_8013a320, arg0, v, 0, &D_8013a230, arg0);
            return;
        }
        sipak_handle_rumble_step(arg0);
    }
}

void sipak_handle_motor_stop(s32 arg0) {
    extern s32 func_800068d0();
    extern s32 func_80007f50();
    extern s32 D_80129e94;

    void *temp_s0;

    func_800068d0(&D_8013a2f0, &D_80129e90, &D_8013a340);
    temp_s0 = (s32 *)((unsigned char *)&D_80129e94 + (arg0 * 0x68));
    if (func_800082d0(&D_8013a2f0, temp_s0, arg0) == 0) {
        func_80007f50(temp_s0);
        func_80007f50(temp_s0);
        func_80007f50(temp_s0);
    }
}

void sipak_handle_pfs_init(void *arg0) {
    extern s32 func_8000cb60();
    extern s32 D_80129e94;
    extern s32 D_8012a034;

    s32 temp_a2;

    temp_a2 = (*(s32 *)(arg0));
    *(*(s32 **)((s8 *)(arg0) + (4))) = func_8000ac00(&D_8013a2f0, (s32 *)((unsigned char *)&D_80129e94 + (temp_a2 * 0x68)), temp_a2);
    if (*(*(s32 **)((s8 *)(arg0) + (4))) == 0) {
        *((u8 *)((unsigned char *)&D_8012a034 + (*(s32 *)(arg0)))) = 1;
    } else {
        *((u8 *)((unsigned char *)&D_8012a034 + (*(s32 *)(arg0)))) = 0;
    }
    func_8000cb60((*(s32 *)((s8 *)(arg0) + (8))), 0, 0);
}

void sipak_handle_pfs_list_files(S87e30 *arg0) {
    extern void func_8000cb60(s32, s32, s32);
    extern u8 D_80129e94[][0x68];
    extern u8 D_8012a034[];

    s32 i;
    u32 ret;

    if (D_8012a034[arg0->f0] != 1) {
        *arg0->f4 = 0xFFFF;
        return;
    }
    *arg0->f4 = 0;
    for (i = 0; i < 16; i++) {
        ret = func_8000a6c0(D_80129e94[arg0->f0], i, arg0->f48[i]);
        arg0->f8[i] = ret;
        if (ret < 5U) {
            if (ret != 0) {
                *arg0->f4 = ret;
            }
        }
    }
    func_8000cb60(arg0->f248, 0, 0);
}

void sipak_handle_pfs_rw_file(Arg87f24 *arg0) {
    extern void func_8000cb60(s32, s32, s32);
    extern PfsEntry D_80129e94[];

    *arg0->f04 = func_8000bbf0(&D_80129e94[arg0->f00], arg0->f1C, arg0->f18, arg0->f22, arg0->f1E, &arg0->f10);
    switch (*arg0->f04) {
    case 1:
    case 2:
    case 3:
    case 4:
        func_8000cb60(arg0->f38, 0, 0);
        return;
    case 5:
        if (arg0->f0C == 0) {
            func_8000cb60(arg0->f38, 0, 0);
            return;
        }
        *arg0->f04 = func_80009640(&D_80129e94[arg0->f00], arg0->f1C, arg0->f18, arg0->f22, arg0->f1E, arg0->f14, &arg0->f10);
        switch (*arg0->f04) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
        case 8:
        case 9:
            func_8000cb60(arg0->f38, 0, 0);
            return;
        }
        break;
    }
    *arg0->f04 = func_8000b7c0(&D_80129e94[arg0->f00], arg0->f10, *((u8 *)arg0 + 0xF), arg0->f08, arg0->f14, arg0->f34);
    func_8000cb60(arg0->f38, 0, 0);
}

void sipak_thread_main(void) {
    extern void func_800068d0(void *, void *, void *);
    extern void func_8000c9e0(void *, void *, s32);

    Msg_880d0 *msg;

    func_80006d30(&D_8013a2f0, &D_8013a310, 4);
    func_8000cc90(5, &D_8013a2f0, 1);
    func_80006d30(&D_8013a230, &D_8013a250, 0x28);
    func_800068d0(&D_8013a2f0, &D_80129e90, &D_8013a340);

    while (1) {
        D_8012a038 = 1000;
        func_8000c9e0(&D_8013a230, &msg, 1);
        D_8012a038 = msg->type;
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
    extern u8 D_8012a034[];
    extern S_a040 D_8012a040[];

    if (D_8012a034[arg0] == 2) {
        D_8012a060[arg0].f0 = arg0;
        D_8012a060[arg0].f14 = 0;
        D_8012a060[arg0].f4 = arg1;
        D_8012a060[arg0].f8 = arg2;
        D_8012a060[arg0].fc = arg3;
        D_8012a060[arg0].f10 = arg4;
        D_8012a040[arg0].f0 = 3;
        D_8012a040[arg0].f4 = &D_8012a060[arg0];
        sipak_send_request_msg(&D_8012a040[arg0]);
    }
}

void sipak_request_motor_probe(s32 arg0) {
    extern S_a040_u11 D_8012a040[];

    D_8012a0c0[arg0].f4 = &D_8012a03c;
    D_8012a0c0[arg0].f0 = arg0;
    D_8012a0c0[arg0].f8 = 0;
    D_8012a040[arg0].f0 = 2;
    D_8012a040[arg0].f4 = &D_8012a0c0[arg0];
    sipak_send_request_msg(&D_8012a040[arg0]);
}

void sipak_request_motor_stop(s32 arg0) {
    extern S_80088334 D_8012a040[];

    D_8012a040[arg0].a = 4;
    D_8012a040[arg0].b = arg0;
    sipak_send_request_msg(&D_8012a040[arg0]);
}
