/* Merged Pure-C TU: ovl04/ovl04_mod_05 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s32 f0;
    volatile s32 *f4;
} S_adc;
typedef struct {
    s32 f0;
    volatile s32 *f4;
    void *f8;
} S_ae4;
typedef struct {
    s32 w[8];
} Header;
typedef struct {
    s32 f00;
    void *f04;
} Req;
typedef struct {
    s32 f00;
    volatile s32 *f04;
    u8 pad08[0x40];
    Header headers[16];
    void *f248;
} ListParam;
typedef struct {
    u32 pad00[2];
    u32 crc;
    Header hdr;
    u8 body[0x7F8];
} SaveSlot;

extern s32 ovl04_D_80181f94;
extern s32 D_80131f10;
extern S_ae4 ovl04_D_80180ae4;
extern s32 D_800c52d0;
extern s32 D_800c52d4;
extern ListParam ovl04_D_80180af0;
extern Header ovl04_D_80180b38[15];
extern SaveSlot ovl04_D_80181fc0[15];

extern void func_8000c9e0(void *, s32, s32);
extern void func_80006650(void *, s32);
extern s32 sram_read_or_format(void *);
extern u32 sram_calc_checksum(void *, s32);

s32 saveui_wait_pak_result(void) {
    extern s32 ovl04_D_80180ad8;

    s32 ret;

    func_8000c9e0(&ovl04_D_80181f94, 0, 1);
    switch (ovl04_D_80180ad8) {
    case 0:
        ret = 0;
        break;
    case 2:
        ret = 2;
        break;
    case 1:
    case 3:
    case 4:
    case 10:
    case 11:
        ret = 3;
        break;
    }
    return ret;
}

s32 saveui_format_pak_stub(char *arg0) {

}

s32 saveui_req_probe_device(s32 arg0) {
    extern volatile s32 ovl04_D_80180ad8;

    extern s32 func_8000cb60();
    extern void sipak_send_request_msg();
    extern S_adc ovl04_D_80180adc;

    s32 temp_a0;

    ovl04_D_80180adc.f0 = 5;
    temp_a0 = arg0 >> 4;
    ovl04_D_80180adc.f4 = &ovl04_D_80180ae4;
    ovl04_D_80180ae4.f0 = temp_a0;
    ovl04_D_80180ae4.f4 = &ovl04_D_80180ad8;
    ovl04_D_80180ae4.f8 = &ovl04_D_80181f94;
    if (temp_a0 == 0) {
        ovl04_D_80180ad8 = 0;
        func_8000cb60(&ovl04_D_80181f94, 0, 0);
    } else if (D_80131f10 != 0) {
        sipak_send_request_msg(&ovl04_D_80180adc);
        return 1;
    } else {
        ovl04_D_80180ad8 = 0xA;
        func_8000cb60(&ovl04_D_80181f94, 0, 0);
    }
    return 1;
}

s32 saveui_req_read_dir(s32 arg0) {
    extern volatile s32 ovl04_D_80180ad8;

    extern void func_8000cb60(void *, s32, s32);
    extern void sipak_send_request_msg(Req *);
    extern Req ovl04_D_80180adc;

    s32 res;
    s32 i;

    ovl04_D_80180adc.f00 = 6;
    ovl04_D_80180adc.f04 = &ovl04_D_80180af0;
    ovl04_D_80180af0.f00 = arg0 >> 4;
    ovl04_D_80180af0.f04 = &ovl04_D_80180ad8;
    ovl04_D_80180af0.f248 = &ovl04_D_80181f94;
    if ((arg0 >> 4) == 0) {
        if (D_800c52d0 != 0) {
            res = sram_read_or_format(ovl04_D_80181fc0);
        } else {
            res = (D_800c52d4 != 0);
        }
        switch (res) {
        case -3:
        case -2:
        case -1:
            ovl04_D_80180ad8 = 10;
            break;
        case 1:
            D_800c52d4 = 0;
        case 0:
            i = 0;
            while (1) {
                Header *h;
                if (i >= 15) {
                    break;
                }
                h = &ovl04_D_80181fc0[i].hdr;
                if (sram_calc_checksum(h, 0x820) != ovl04_D_80181fc0[i].crc) {
                    func_80006650(&ovl04_D_80181fc0[i].crc, 0x824);
                }
                ovl04_D_80180b38[i] = *h;
                i++;
            }
            ovl04_D_80180ad8 = 0;
            break;
        }
        func_8000cb60(ovl04_D_80180af0.f248, 0, 0);
        return 1;
    }
    sipak_send_request_msg(&ovl04_D_80180adc);
    return 1;
}
