/* menus/save/saveui_fileio.c (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"

#define SIPAK_REQ_READ_FILE            7
#define SAVEUI_GAME_NAME_LEN           0x10
#define SAVEUI_EXT_NAME_LEN            4
#define SAVEUI_FILENAME_SLOT_TENS_OFS  0x12
#define SAVEUI_FILENAME_SLOT_ONES_OFS  0x13
#define SAVEUI_FONT_DIGIT_ZERO         0x1A
#define SAVEUI_SRAM_SLOT_SIZE          0x824
#define SAVEUI_PFS_MAX_ENTRIES         16
#define SAVEUI_PROBE_MAX_RETRIES       8
#define SAVEUI_PROBE_ERR_UNFORMATTED   3
#define SAVEUI_READ_DIR_RETRIES        3
#define SAVEUI_DECIMAL_BASE            10
#define SAVEUI_PORT_CHANNEL_STRIDE     16

typedef struct {
    s32 type;
    RE2_PTR_CELL(void) param;
} Req;
typedef struct {
    s32 port;
    RE2_PTR_CELL(volatile s32) result_ptr;
    s32 offset;
    s32 mode;
    s32 file_no;
    s32 nbytes;
    s32 game_code;
    s16 company_code;
    u8 ext_name[4];
    u8 game_name[0x10];
    RE2_PTR_CELL(void) data_buf;
    RE2_PTR_CELL(void) reply_mq;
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
    s32 total_size;
    s32 sizes[16];
} PfsList;

extern RE2_PTR_CELL(u8) g_saveui_work_ptr;
extern volatile s32 g_saveui_pak_io_result;
extern Req g_saveui_sipak_req;
extern Param g_saveui_fileio_param;
extern s32 g_saveui_reply_mesg_queue;
extern Slot g_saveui_sram_slot_bodies[];
extern PfsMgr g_saveui_pfs_dir_state;

extern s32 osRecvMesg(void *, void *, s32);
extern s32 osSendMesg(void *, s32, s32);
extern void *memcpy(void *, const void *, unsigned long);
extern void *re2_strncpy(void *, void *, u32);
extern void sipak_send_request_msg(Req *);
extern void saveui_clear_events_noop(void);
extern s32 saveui_wait_pak_result(void);
extern s32 saveui_req_probe_device(s32);
extern s32 saveui_req_read_dir(s32);
extern s32 saveui_format_pak_stub(void *);

s32 saveui_read_save_file(void *dst_buf, u8 *file_name, u16 company_code, s32 game_code, s32 nbytes, s32 offset) {
    g_saveui_sipak_req.type = SIPAK_REQ_READ_FILE;
    RE2_PTR_SET(g_saveui_sipak_req.param, void, &g_saveui_fileio_param);
    g_saveui_fileio_param.port = *RE2_PTR_GET(g_saveui_work_ptr, u8);
    g_saveui_fileio_param.company_code = company_code;
    RE2_PTR_SET(g_saveui_fileio_param.result_ptr, volatile s32, &g_saveui_pak_io_result);
    g_saveui_fileio_param.nbytes = nbytes;
    g_saveui_fileio_param.game_code = game_code;
    re2_strncpy(g_saveui_fileio_param.game_name, file_name, SAVEUI_GAME_NAME_LEN);
    re2_strncpy(g_saveui_fileio_param.ext_name, file_name + SAVEUI_GAME_NAME_LEN, SAVEUI_EXT_NAME_LEN);
    g_saveui_fileio_param.mode = 0;
    g_saveui_fileio_param.offset = offset;
    RE2_PTR_SET(g_saveui_fileio_param.data_buf, void, dst_buf);
    RE2_PTR_SET(g_saveui_fileio_param.reply_mq, void, &g_saveui_reply_mesg_queue);
    if (*RE2_PTR_GET(g_saveui_work_ptr, u8) == 0) {
        s32 idx = (file_name[SAVEUI_FILENAME_SLOT_TENS_OFS] - SAVEUI_FONT_DIGIT_ZERO) * SAVEUI_DECIMAL_BASE + (file_name[SAVEUI_FILENAME_SLOT_ONES_OFS] - SAVEUI_FONT_DIGIT_ZERO);
        u8 *base_p = (u8 *)g_saveui_sram_slot_bodies;
        memcpy(dst_buf, RE2_PTR(void, (idx * SAVEUI_SRAM_SLOT_SIZE + offset) + (s32)RE2_PTR_ADDR(base_p)), g_saveui_fileio_param.nbytes);
        osSendMesg(RE2_PTR_GET(g_saveui_fileio_param.reply_mq, void), 0, 0);
        g_saveui_pak_io_result = 0;
        return g_saveui_pak_io_result;
    }
    sipak_send_request_msg(&g_saveui_sipak_req);
    osRecvMesg(&g_saveui_reply_mesg_queue, NULL, 1);
    return g_saveui_pak_io_result;
}

void saveui_filter_dir_entries(s32 unused_port, PfsList *out_list, u16 game_code, u32 company_code) {
    s32 i;

    out_list->count = 0;
    out_list->total_size = 0;
    for (i = 0; i < SAVEUI_PFS_MAX_ENTRIES; i++) {
        if (g_saveui_pfs_dir_state.err[i] == 0 &&
            g_saveui_pfs_dir_state.states[i].game_code == game_code &&
            g_saveui_pfs_dir_state.states[i].company_code == company_code) {
            re2_strncpy(out_list->entries[out_list->count].name, g_saveui_pfs_dir_state.states[i].game_name, SAVEUI_GAME_NAME_LEN);
            re2_strncpy(out_list->entries[out_list->count].ext, g_saveui_pfs_dir_state.states[i].ext_name, SAVEUI_EXT_NAME_LEN);
            out_list->entries[out_list->count].pad[0] = 0;
            out_list->entries[out_list->count].pad[1] = 0;
            out_list->sizes[out_list->count] = g_saveui_pfs_dir_state.states[i].file_size;
            out_list->total_size += g_saveui_pfs_dir_state.states[i].file_size;
            out_list->count++;
        }
    }
}

s32 saveui_check_device_ready(s32 port) {
    s32 i = SAVEUI_PROBE_MAX_RETRIES;
    s32 prev = INVALID_IDX_U8;
    s32 cur;

    saveui_clear_events_noop();
    do {
        if (saveui_req_probe_device(port << 4) != 0) {
            cur = saveui_wait_pak_result();
            if (cur == SAVEUI_PROBE_ERR_UNFORMATTED) {
                return SAVEUI_PROBE_ERR_UNFORMATTED;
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
    s32 cnt = SAVEUI_READ_DIR_RETRIES;
    s32 res;

    saveui_clear_events_noop();
    do {
        if (saveui_req_read_dir(port * SAVEUI_PORT_CHANNEL_STRIDE) != 0) {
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
