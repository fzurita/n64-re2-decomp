/* Merged Pure-C TU: ovl01/game/ovl01_mod_112 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x18498];
    s32 f18498;
    u8 pad1[0x199B4 - 0x1849C];
    s32 f199B4;
} Unk9be80;
typedef struct {
    u16 type;
    u8 pri;
    u8 status;
    void *retQueue;
    void *dramAddr;
    u32 devAddr;
    u32 size;
    void *piHandle;
} OSIoMesg;
typedef struct S9c1e0 {
    struct S9c1e0 *next;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 pad[2];
    s32 f0c;
    u8 pad2[4];
    u8 f14[0x60];
} S9c1e0;

extern Unk9be80 D_800c76b0;
extern s32 D_80132140;
extern s32 D_80132158;
extern s32 D_8013215c;
extern S9c1e0 *D_8001290c;

extern void func_80006650(void *, s32);
extern s32 func_80006f60(void *, OSIoMesg *, s32);
extern void func_80007320(void *, s32);
extern s32 func_8000c9e0(void *, void *, s32);
extern s32 func_8000cd40(s32);
extern void func_80006d30(void *, void *, s32);
s32 sram_read_or_format(s32 *arg0);
s32 sram_write_and_verify(s32 *arg0);
void sram_init_pi_handle(S9c1e0 *arg0);

void sram_clear_state_flags(void) {
    D_800c76b0.f199B4 = 0;
    D_800c76b0.f18498 = 0;
}

s32 sram_read_header_word(void *arg0) {
    sram_read_or_format((s32 *)arg0);
    return (*(s32 *)((s8 *)(arg0) + (4)));
}

void sram_write_header_word(s32 arg0, s32 arg1) {
    sram_read_or_format((s32 *)arg0);
    (*(s32 *)((s8 *)(arg0) + (4))) = arg1;
    sram_write_and_verify(arg0);
}

s32 sram_read_or_format(s32 *arg0) {
    OSIoMesg io;

    sram_init_pi_handle(&D_8013215c);

    {
        s32 saved = func_8000cd40(1);
        func_80007320(arg0, 0x8000);
        func_8000cd40(saved);
    }

    io.pri = 0;
    io.retQueue = &D_80132140;
    io.dramAddr = arg0;
    io.devAddr = 0x08000000;
    io.size = 0x8000;
    func_80006f60(&D_8013215c, &io, 0);
    func_8000c9e0(&D_80132140, &D_80132158, 1);

    if (*arg0 != 0x42494F32) {
        func_80006650(arg0, 0x8000);
        *arg0 = 0x42494F32;

        {
            s32 saved = func_8000cd40(1);
            func_80007320(arg0, 0x8000);
            func_8000cd40(saved);
        }

        io.pri = 0;
        io.retQueue = &D_80132140;
        io.dramAddr = arg0;
        io.devAddr = 0x08000000;
        io.size = 0x8000;
        func_80006f60(&D_8013215c, &io, 1);
        func_8000c9e0(&D_80132140, &D_80132158, 1);

        func_80006650(arg0, 0x8000);

        {
            s32 saved = func_8000cd40(1);
            func_80007320(arg0, 0x8000);
            func_8000cd40(saved);
        }

        io.pri = 0;
        io.retQueue = &D_80132140;
        io.dramAddr = arg0;
        io.devAddr = 0x08000000;
        io.size = 0x8000;
        func_80006f60(&D_8013215c, &io, 0);
        func_8000c9e0(&D_80132140, &D_80132158, 1);

        if (*arg0 != 0x42494F32) {
            return -2;
        }
        return 1;
    }
    return 0;
}

s32 sram_write_and_verify(s32 *arg0) {
    OSIoMesg iom;
    s32 mask;

    *arg0 = 0x42494F32;
    sram_init_pi_handle(&D_8013215c);
    mask = func_8000cd40(1);
    func_80007320(arg0, 0x8000);
    func_8000cd40(mask);

    iom.pri = 0;
    iom.retQueue = &D_80132140;
    iom.dramAddr = arg0;
    iom.devAddr = 0x08000000;
    iom.size = 0x8000;
    func_80006f60(&D_8013215c, &iom, 1);
    func_8000c9e0(&D_80132140, &D_80132158, 1);

    iom.pri = 0;
    iom.retQueue = &D_80132140;
    iom.dramAddr = arg0;
    iom.devAddr = 0x08000000;
    iom.size = 0x8000;
    func_80006f60(&D_8013215c, &iom, 0);
    func_8000c9e0(&D_80132140, &D_80132158, 1);

    if (*arg0 != 0x42494F32) {
        return -2;
    }
    return 0;
}

void sram_init_pi_handle(S9c1e0 *arg0) {
    s32 mask;

    if (arg0->f0c != (s32)0xA8000000) {
        func_80006d30(&D_80132140, &D_80132158, 1);
        arg0->f04 = 3;
        arg0->f05 = 5;
        arg0->f08 = 0xC;
        arg0->f06 = 0xD;
        arg0->f07 = 2;
        arg0->f0c = (s32)0xA8000000;
        arg0->f09 = 1;
        func_80006650(arg0->f14, 0x60);
        mask = func_8000cd40(1);
        arg0->next = D_8001290c;
        D_8001290c = arg0;
        func_8000cd40(mask);
    }
}

u32 sram_calc_checksum(u16 *arg0, s32 arg1) {
    s32 q = arg1;
    s32 z = 0;
    s32 n, rem;
    u32 hi, lo;
    s32 i;
    u32 c1, c2;
    if (arg1 < 0) q = arg1 + 3;
    if (((u32)arg1 << 1) & 1U) z = 1;
    hi = 0;
    do { lo = 0; } while (0);
    q >>= 2;
    n = q * 2;
    rem = arg1 - q * 4;
    i = 0;
    if (z < n) {
        do {
            hi += arg0[i];
            lo += arg0[i + 1];
            i += 2;
        } while (i < n);
    }
    if (rem > 0) {
        hi += ((u8 *)&arg0[n])[0] << 8;
    }
    if (rem >= 2) {
        hi += ((u8 *)&arg0[n])[1];
    }
    if (rem == 3) {
        lo += ((u8 *)&arg0[n])[2] << 8;
    }
    while ((c1 = hi >> 16, c2 = lo >> 16, c1 != 0 || c2 != 0)) {
        hi = (hi & 0xFFFF) + c2;
        lo = (lo & 0xFFFF) + c1;
    }
    return (hi << 16) + lo;
}
