/* Merged Pure-C TU: ovl04/ovl04_mod_04 (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s32 f00;
    void *f04;
} Req;
typedef struct {
    s32 f00;
    volatile s32 *f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
    s16 f1C;
    u8 f1E[4];
    u8 f22[0x10];
    u8 pad32[2];
    void *f34;
    void *f38;
} Param;
typedef struct {
    u8 data[0x824];
} Slot;
typedef struct {
    s32 file_size;
    u32 company_code;
    u16 game_code;
    u8 ext_name[4];
    u8 game_name[16];
    u8 pad1E[2];
} OSPfsState;
typedef struct {
    u8 pad0[8];
    s32 err[16];
    OSPfsState states[16];
} PfsMgr;
typedef struct {
    u8 name[16];
    u8 ext[4];
    u8 pad[2];
} PfsEntry;
typedef struct {
    PfsEntry entries[15];
    u8 count;
    u8 pad14B[1];
    s32 total_size;
    s32 sizes[16];
} PfsList;

extern u8 *ovl04_D_80180770;
extern volatile s32 ovl04_D_80180ad8;
extern Req ovl04_D_80180adc;
extern Param ovl04_D_80180d3c;
extern s32 ovl04_D_80181f94;
extern Slot ovl04_D_80181fec[];
extern PfsMgr ovl04_D_80180af0;

extern void func_8000c9e0(void *, s32, s32);
extern void func_8000cb60(void *, s32, s32);
extern void func_8000de9c(void *, void *, s32);
extern void re2_strncpy(void *, void *, s32);
extern void sipak_send_request_msg(Req *);
extern void saveui_clear_events_noop(void);
extern s32 saveui_wait_pak_result(void);
extern s32 saveui_req_probe_device(s32);
extern s32 saveui_req_read_dir();
extern s32 saveui_format_pak_stub();

s32 saveui_read_save_file(void *arg0, u8 *arg1, u16 arg2, s32 arg3, s32 arg4, s32 arg5) {
    ovl04_D_80180adc.f00 = 7;
    ovl04_D_80180adc.f04 = &ovl04_D_80180d3c;
    ovl04_D_80180d3c.f00 = *ovl04_D_80180770;
    ovl04_D_80180d3c.f1C = arg2;
    ovl04_D_80180d3c.f04 = &ovl04_D_80180ad8;
    ovl04_D_80180d3c.f14 = arg4;
    ovl04_D_80180d3c.f18 = arg3;
    re2_strncpy(ovl04_D_80180d3c.f22, arg1, 0x10);
    re2_strncpy(ovl04_D_80180d3c.f1E, arg1 + 0x10, 4);
    ovl04_D_80180d3c.f0C = 0;
    ovl04_D_80180d3c.f08 = arg5;
    ovl04_D_80180d3c.f34 = arg0;
    ovl04_D_80180d3c.f38 = &ovl04_D_80181f94;
    if (*ovl04_D_80180770 == 0) {
        s32 idx = (arg1[0x12] - 0x1A) * 10 + (arg1[0x13] - 0x1A);
        u8 *base_p = ovl04_D_80181fec;
        func_8000de9c(arg0, (void *)((idx * 0x824 + arg5) + (s32)base_p), ovl04_D_80180d3c.f14);
        func_8000cb60(ovl04_D_80180d3c.f38, 0, 0);
        ovl04_D_80180ad8 = 0;
        return ovl04_D_80180ad8;
    }
    sipak_send_request_msg(&ovl04_D_80180adc);
    func_8000c9e0(&ovl04_D_80181f94, 0, 1);
    return ovl04_D_80180ad8;
}

void saveui_filter_dir_entries(s32 arg0, PfsList *arg1, u16 arg2, u32 arg3) {
    s32 i;

    arg1->count = 0;
    arg1->total_size = 0;
    for (i = 0; i < 16; i++) {
        if (ovl04_D_80180af0.err[i] == 0 &&
            ovl04_D_80180af0.states[i].game_code == arg2 &&
            ovl04_D_80180af0.states[i].company_code == arg3) {
            re2_strncpy(arg1->entries[arg1->count].name, ovl04_D_80180af0.states[i].game_name, 16);
            re2_strncpy(arg1->entries[arg1->count].ext, ovl04_D_80180af0.states[i].ext_name, 4);
            arg1->entries[arg1->count].pad[0] = 0;
            arg1->entries[arg1->count].pad[1] = 0;
            arg1->sizes[arg1->count] = ovl04_D_80180af0.states[i].file_size;
            arg1->total_size += ovl04_D_80180af0.states[i].file_size;
            arg1->count++;
        }
    }
}

s32 saveui_check_device_ready(s32 arg0) {
    s32 i = 8;
    s32 prev = 0xFF;
    s32 cur;

    saveui_clear_events_noop();
    do {
        if (saveui_req_probe_device(arg0 << 4) != 0) {
            cur = saveui_wait_pak_result();
            if (cur == 3) {
                return 3;
            }
            if ((cur & 1) == 0 && cur == prev) {
                return cur;
            }
            prev = cur;
        }
        i--;
    } while (i != 0);
    return cur;
}

s32 saveui_read_device_dir(s32 arg0) {
    s32 cnt = 3;
    s32 res;

    saveui_clear_events_noop();
    do {
        if (saveui_req_read_dir(arg0 * 16) != 0) {
            res = saveui_wait_pak_result();
            if (res == 0) {
                return 0;
            }
        }
    } while (--cnt != 0);
    return res;
}

s32 saveui_format_device(s32 arg0) {
    char buf[] = "bu00:";
    buf[2] += arg0;
    return saveui_format_pak_stub(buf) ^ 1;
}
