/* Merged Pure-C TU: ovl01/game/ovl01_mod_039 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    void *err;
    u8 pad04[0x5C];
    u32 output_height;
    u8 pad64[0x14];
    u32 output_scanline;
    u8 pad7C[0x190 - 0x7C];
} JpegDecomp;
typedef struct {
    u8 pad0[0x78];
    void *f78;
    s32 f7C;
    s32 f80;
} JpegErr;
typedef struct DjpegDest DjpegDest;
struct DjpegDest {
    void *f00;
    void (*put_pixel_rows)(JpegDecomp *, DjpegDest *, u32);
    void (*finish_output)(JpegDecomp *, DjpegDest *);
    s32 output_file;
    void *buffer;
    u32 buffer_height;
};

extern s32 D_800b85a8;

extern s32 func_80004c9c(s32);
extern void func_80028450(JpegDecomp *);
extern void func_800284f4(JpegDecomp *);
extern void func_80028510(JpegDecomp *, s32, s32 (*)(JpegDecomp *));
extern void func_80028780(JpegDecomp *, s32);
extern void func_800288c0(JpegDecomp *);
extern u32 func_80028a20(JpegDecomp *, void *, u32);
extern void func_80028c58(JpegDecomp *);
extern void func_80028f04(JpegDecomp *, s32);
extern void *func_8002e890(JpegErr *);
extern DjpegDest *func_8003132c(JpegDecomp *, s32);

s32 func_80030fd0(void *arg0) {
    u8 *temp_v1;
    void *temp_s0;

    temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x14)));
    if ((*(s32 *)((s8 *)(temp_s0) + (4))) == 0) {
        if ((*(s32 (**)())((s8 *)(temp_s0) + (0xC)))() == 0) {
            (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0x11;
            (*(s32 (**)(void *))((*(s32 **)(arg0))))(arg0);
        }
    }
    temp_v1 = (*(u8 **)(temp_s0));
    (*(s32 *)((s8 *)(temp_s0) + (4))) = (s32) ((*(s32 *)((s8 *)(temp_s0) + (4))) - 1);
    return *(*(u8 **)(temp_s0))++;
}

s32 func_80031050(void *arg0) {
    s32 temp_s0;
    s32 var_s0;

    temp_s0 = func_80030fd0(arg0) << 8;
    do { var_s0 = (temp_s0 + func_80030fd0(arg0)) - 3; } while (0);
    if (var_s0 >= 0) {
        do {
            func_80030fd0(arg0);
            var_s0 -= 1;
        } while (var_s0 >= 0);
    }
    return 1;
}

s32 func_800310b0(s32 arg0, s32 arg1) {
    JpegDecomp cinfo;
    JpegErr jerr;
    DjpegDest *dest;

    if (func_80004c9c(arg1) == 0) {
        return 1;
    }
    cinfo.err = func_8002e890(&jerr);
    func_80028450(&cinfo);
    jerr.f78 = &D_800b85a8;
    jerr.f7C = 1000;
    jerr.f80 = 1043;
    func_80028510(&cinfo, 0xFE, func_80031050);
    func_80028f04(&cinfo, arg1);
    func_80028780(&cinfo, 1);
    dest = func_8003132c(&cinfo, 0);
    dest->output_file = arg0;
    func_800288c0(&cinfo);
    while (cinfo.output_scanline < cinfo.output_height) {
        u32 num_scanlines = func_80028a20(&cinfo, dest->buffer, dest->buffer_height);
        dest->put_pixel_rows(&cinfo, dest, num_scanlines);
    }
    dest->finish_output(&cinfo, dest);
    func_80028c58(&cinfo);
    func_800284f4(&cinfo);
    return 0;
}
