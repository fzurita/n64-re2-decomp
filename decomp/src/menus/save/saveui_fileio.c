/* menus/save/saveui_fileio.c (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s32 type;
    void *param;
} Req;
typedef struct {
    s32 port;
    volatile s32 *result_ptr;
    s32 offset;
    s32 mode;
    s32 file_no;
    s32 nbytes;
    s32 game_code;
    s16 company_code;
    u8 ext_name[4];
    u8 game_name[0x10];
    u8 pad32[2];
    void *data_buf;
    void *reply_mq;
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

extern u8 *g_saveui_work_ptr;
extern volatile s32 g_saveui_pak_io_result;
extern Req g_saveui_sipak_req;
extern Param g_saveui_fileio_param;
extern s32 g_saveui_reply_mesg_queue;
extern Slot g_saveui_sram_slot_bodies[];
extern PfsMgr g_saveui_pfs_dir_state;

extern void osRecvMesg(void *, s32, s32);
extern void osSendMesg(void *, s32, s32);
extern void memcpy(void *, void *, s32);
extern void re2_strncpy(void *, void *, s32);
extern void sipak_send_request_msg(Req *);
extern void saveui_clear_events_noop(void);
extern s32 saveui_wait_pak_result(void);
extern s32 saveui_req_probe_device(s32);
extern s32 saveui_req_read_dir();
extern s32 saveui_format_pak_stub();

s32 saveui_read_save_file(void *dst_buf, u8 *file_name, u16 company_code, s32 game_code, s32 nbytes, s32 offset) {
    g_saveui_sipak_req.type = 7;
    g_saveui_sipak_req.param = &g_saveui_fileio_param;
    g_saveui_fileio_param.port = *g_saveui_work_ptr;
    g_saveui_fileio_param.company_code = company_code;
    g_saveui_fileio_param.result_ptr = &g_saveui_pak_io_result;
    g_saveui_fileio_param.nbytes = nbytes;
    g_saveui_fileio_param.game_code = game_code;
    re2_strncpy(g_saveui_fileio_param.game_name, file_name, 0x10);
    re2_strncpy(g_saveui_fileio_param.ext_name, file_name + 0x10, 4);
    g_saveui_fileio_param.mode = 0;
    g_saveui_fileio_param.offset = offset;
    g_saveui_fileio_param.data_buf = dst_buf;
    g_saveui_fileio_param.reply_mq = &g_saveui_reply_mesg_queue;
    if (*g_saveui_work_ptr == 0) {
        s32 idx = (file_name[0x12] - 0x1A) * 10 + (file_name[0x13] - 0x1A);
        u8 *base_p = g_saveui_sram_slot_bodies;
        memcpy(dst_buf, (void *)((idx * 0x824 + offset) + (s32)base_p), g_saveui_fileio_param.nbytes);
        osSendMesg(g_saveui_fileio_param.reply_mq, 0, 0);
        g_saveui_pak_io_result = 0;
        return g_saveui_pak_io_result;
    }
    sipak_send_request_msg(&g_saveui_sipak_req);
    osRecvMesg(&g_saveui_reply_mesg_queue, 0, 1);
    return g_saveui_pak_io_result;
}

void saveui_filter_dir_entries(s32 unused_port, PfsList *out_list, u16 game_code, u32 company_code) {
    s32 i;

    out_list->count = 0;
    out_list->total_size = 0;
    for (i = 0; i < 16; i++) {
        if (g_saveui_pfs_dir_state.err[i] == 0 &&
            g_saveui_pfs_dir_state.states[i].game_code == game_code &&
            g_saveui_pfs_dir_state.states[i].company_code == company_code) {
            re2_strncpy(out_list->entries[out_list->count].name, g_saveui_pfs_dir_state.states[i].game_name, 16);
            re2_strncpy(out_list->entries[out_list->count].ext, g_saveui_pfs_dir_state.states[i].ext_name, 4);
            out_list->entries[out_list->count].pad[0] = 0;
            out_list->entries[out_list->count].pad[1] = 0;
            out_list->sizes[out_list->count] = g_saveui_pfs_dir_state.states[i].file_size;
            out_list->total_size += g_saveui_pfs_dir_state.states[i].file_size;
            out_list->count++;
        }
    }
}

s32 saveui_check_device_ready(s32 port) {
    s32 i = 8;
    s32 prev = 0xFF;
    s32 cur;

    saveui_clear_events_noop();
    do {
        if (saveui_req_probe_device(port << 4) != 0) {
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

s32 saveui_read_device_dir(s32 port) {
    s32 cnt = 3;
    s32 res;

    saveui_clear_events_noop();
    do {
        if (saveui_req_read_dir(port * 16) != 0) {
            res = saveui_wait_pak_result();
            if (res == 0) {
                return 0;
            }
        }
    } while (--cnt != 0);
    return res;
}

s32 saveui_format_device(s32 port) {
    char buf[] = "bu00:";
    buf[2] += port;
    return saveui_format_pak_stub(buf) ^ 1;
}
