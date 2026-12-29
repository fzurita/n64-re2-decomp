/* Merged Pure-C TU: ovl04/ovl04_mod_05 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef enum SaveUiPakIoResult {
    SAVEUI_PAK_RES_OK           = 0,
    SAVEUI_PAK_RES_NOPACK       = 1,
    SAVEUI_PAK_RES_NEW_PACK     = 2,
    SAVEUI_PAK_RES_INCONSISTENT = 3,
    SAVEUI_PAK_RES_CONTRFAIL    = 4,
    SAVEUI_PAK_RES_ID_FATAL     = 10,
    SAVEUI_PAK_RES_DEVICE_ERR   = 11
} SaveUiPakIoResult;

typedef enum SaveUiSramDirStatus {
    SAVEUI_SRAM_ERR_FORMAT = -3,
    SAVEUI_SRAM_ERR_VERIFY = -2,
    SAVEUI_SRAM_ERR_IO     = -1,
    SAVEUI_SRAM_READY      = 0,
    SAVEUI_SRAM_DIRTY      = 1
} SaveUiSramDirStatus;

typedef struct {
    s32 cmd;
    volatile s32 *param;
} SipakProbeReq;
typedef struct {
    s32 channel;
    volatile s32 *result_ptr;
    void *reply_mq;
} SipakProbeParam;
typedef struct {
    s32 w[8];
} Header;
typedef struct {
    s32 cmd;
    void *param;
} SipakDirReq;
typedef struct {
    s32 channel;
    volatile s32 *result_ptr;
    u8 pad08[0x40];
    Header headers[16];
    void *reply_mq;
} PfsDirListParam;
typedef struct {
    u32 pad00[2];
    u32 crc;
    Header hdr;
    u8 body[0x7F8];
} SaveSlot;

extern s32 g_saveui_reply_mesg_queue;
extern s32 g_saveui_cpak_enable_flag;
extern SipakProbeParam g_saveui_probe_req_param;
extern s32 g_save_sram_mode_flag;
extern s32 g_save_pak_dir_dirty;
extern PfsDirListParam g_saveui_pfs_dir_state;
extern Header g_saveui_sram_dir_headers[15];
extern SaveSlot g_saveui_sram_slots[15];

extern void osRecvMesg(void *, s32, s32);
extern void bzero(void *, s32);
extern s32 sram_read_or_format(void *);
extern u32 sram_calc_checksum(void *, s32);

s32 saveui_wait_pak_result(void) {
    extern s32 g_saveui_pak_io_result;

    s32 ret;

    osRecvMesg(&g_saveui_reply_mesg_queue, 0, 1);
    switch (g_saveui_pak_io_result) {
    case SAVEUI_PAK_RES_OK:
        ret = 0;
        break;
    case SAVEUI_PAK_RES_NEW_PACK:
        ret = 2;
        break;
    case SAVEUI_PAK_RES_NOPACK:
    case SAVEUI_PAK_RES_INCONSISTENT:
    case SAVEUI_PAK_RES_CONTRFAIL:
    case SAVEUI_PAK_RES_ID_FATAL:
    case SAVEUI_PAK_RES_DEVICE_ERR:
        ret = 3;
        break;
    }
    return ret;
}

s32 saveui_format_pak_stub(char *arg0) {

}

s32 saveui_req_probe_device(s32 arg0) {
    extern volatile s32 g_saveui_pak_io_result;

    extern s32 osSendMesg();
    extern void sipak_send_request_msg();
    extern SipakProbeReq g_saveui_sipak_req;

    s32 temp_a0;

    g_saveui_sipak_req.cmd = 5;
    temp_a0 = arg0 >> 4;
    g_saveui_sipak_req.param = &g_saveui_probe_req_param;
    g_saveui_probe_req_param.channel = temp_a0;
    g_saveui_probe_req_param.result_ptr = &g_saveui_pak_io_result;
    g_saveui_probe_req_param.reply_mq = &g_saveui_reply_mesg_queue;
    if (temp_a0 == 0) {
        g_saveui_pak_io_result = 0;
        osSendMesg(&g_saveui_reply_mesg_queue, 0, 0);
    } else if (g_saveui_cpak_enable_flag != 0) {
        sipak_send_request_msg(&g_saveui_sipak_req);
        return 1;
    } else {
        g_saveui_pak_io_result = 0xA;
        osSendMesg(&g_saveui_reply_mesg_queue, 0, 0);
    }
    return 1;
}

s32 saveui_req_read_dir(s32 arg0) {
    extern volatile s32 g_saveui_pak_io_result;

    extern void osSendMesg(void *, s32, s32);
    extern void sipak_send_request_msg(SipakDirReq *);
    extern SipakDirReq g_saveui_sipak_req;

    s32 res;
    s32 i;

    g_saveui_sipak_req.cmd = 6;
    g_saveui_sipak_req.param = &g_saveui_pfs_dir_state;
    g_saveui_pfs_dir_state.channel = arg0 >> 4;
    g_saveui_pfs_dir_state.result_ptr = &g_saveui_pak_io_result;
    g_saveui_pfs_dir_state.reply_mq = &g_saveui_reply_mesg_queue;
    if ((arg0 >> 4) == 0) {
        if (g_save_sram_mode_flag != 0) {
            res = sram_read_or_format(g_saveui_sram_slots);
        } else {
            res = (g_save_pak_dir_dirty != 0);
        }
        switch (res) {
        case SAVEUI_SRAM_ERR_FORMAT:
        case SAVEUI_SRAM_ERR_VERIFY:
        case SAVEUI_SRAM_ERR_IO:
            g_saveui_pak_io_result = 10;
            break;
        case SAVEUI_SRAM_DIRTY:
            g_save_pak_dir_dirty = 0;
        case SAVEUI_SRAM_READY:
            i = 0;
            while (1) {
                Header *h;
                if (i >= 15) {
                    break;
                }
                h = &g_saveui_sram_slots[i].hdr;
                if (sram_calc_checksum(h, 0x820) != g_saveui_sram_slots[i].crc) {
                    bzero(&g_saveui_sram_slots[i].crc, 0x824);
                }
                g_saveui_sram_dir_headers[i] = *h;
                i++;
            }
            g_saveui_pak_io_result = 0;
            break;
        }
        osSendMesg(g_saveui_pfs_dir_state.reply_mq, 0, 0);
        return 1;
    }
    sipak_send_request_msg(&g_saveui_sipak_req);
    return 1;
}
