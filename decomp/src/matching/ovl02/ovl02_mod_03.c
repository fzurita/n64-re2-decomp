/* Merged Pure-C TU: ovl02/ovl02_mod_03 (9 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 *Rdbfr;
    u8 pad4[4];
    u8 *Rdptr;
    u8 padC[0xC];
    u8 *Rdmax;
} LayerData;
typedef struct {
    u8 *Rdbfr;
    u32 pad04;
    u8 *Rdptr;
    u32 Bfr;
    s32 Incnt;
    u32 pad14;
    u8 *Rdmax;
} LayerData_u5;
typedef struct {
    u8 *Rdbfr;
    u32 pad04;
    u8 *Rdptr;
    u32 Bfr;
    s32 Incnt;
    u32 pad14;
    u8 *Rdmax;
} LayerData_u6;

extern s32 ovl02_D_8018581c;

extern void ovl02_8017b7e8(void);
s32 ovl02_8017bec8(s32 arg0);

s32 ovl02_8017b98c(void) {
    extern s32 ovl02_8017b8f4();

    s32 temp_s0;

    temp_s0 = ovl02_8017b8f4();
    return (temp_s0 << 8) | ovl02_8017b8f4();
}

s32 ovl02_8017b9bc(void) {
    s32 temp_s0;

    temp_s0 = ovl02_8017b98c();
    return (temp_s0 << 0x10) | ovl02_8017b98c();
}

void ovl02_8017b9ec(void) {
    extern u32 ovl02_8017b8f4(void);
    extern LayerData *ovl02_D_80186c94;

    u32 code;
    s32 l;

    for (;;) {
        code = ovl02_8017b9bc();
        switch (code) {
        case 0x1BA:
            ovl02_D_80186c94->Rdptr += 8;
            break;
        case 0x1E0:
            l = ovl02_8017b98c();
            ovl02_D_80186c94->Rdmax = ovl02_D_80186c94->Rdptr + l;
            while ((code = ovl02_8017b8f4()) == 0xFF) {
            }
            if (code >= 0x40) {
                ovl02_D_80186c94->Rdptr++;
                code = ovl02_8017b8f4();
            }
            if (code >= 0x30) {
                ovl02_D_80186c94->Rdptr += 9;
            } else if (code >= 0x20) {
                ovl02_D_80186c94->Rdptr += 4;
            }
            return;
        case 0x1B9:
            for (l = 0; l < 2048; l++) {
                ovl02_D_80186c94->Rdbfr[l++] = 0;
                ovl02_D_80186c94->Rdbfr[l++] = 0;
                ovl02_D_80186c94->Rdbfr[l++] = 1;
                ovl02_D_80186c94->Rdbfr[l] = 0xB7;
            }
            ovl02_D_80186c94->Rdptr = ovl02_D_80186c94->Rdbfr;
            ovl02_D_80186c94->Rdmax = ovl02_D_80186c94->Rdbfr + 2048;
            return;
        default:
            if (code >= 0x1BB) {
                l = ovl02_8017b98c();
                ovl02_D_80186c94->Rdptr += l;
            }
            break;
        }
    }
}

u32 ovl02_8017bbb0(s32 arg0) {
    extern s32 ovl02_D_80186c94;

    return (u32) (*(u32 *)((s8 *)(*(void **)((s32)&ovl02_D_80186c94)) + (0xC))) >> (0x20 - arg0);
}

void ovl02_8017bbcc(void) {
    ovl02_8017bec8(1);
}

void ovl02_8017bbe8(s32 N) {
    extern s32 ovl02_8017b8f4(void);
    extern LayerData_u5 *ovl02_D_80186c94;

    s32 Incnt;

    ovl02_D_80186c94->Bfr <<= N;
    Incnt = ovl02_D_80186c94->Incnt -= N;

    if (Incnt <= 24) {
        if (ovl02_D_8018581c && (ovl02_D_80186c94->Rdptr >= ovl02_D_80186c94->Rdmax - 4)) {
            do {
                if (ovl02_D_80186c94->Rdptr >= ovl02_D_80186c94->Rdmax) {
                    ovl02_8017b9ec();
                }
                ovl02_D_80186c94->Bfr |= ovl02_8017b8f4() << (24 - Incnt);
                Incnt += 8;
            } while (Incnt <= 24);
        } else if (ovl02_D_80186c94->Rdptr < ovl02_D_80186c94->Rdbfr + 2044) {
            do {
                ovl02_D_80186c94->Bfr |= *ovl02_D_80186c94->Rdptr++ << (24 - Incnt);
                Incnt += 8;
            } while (Incnt <= 24);
        } else {
            do {
                if (ovl02_D_80186c94->Rdptr >= ovl02_D_80186c94->Rdbfr + 2048) {
                    ovl02_8017b7e8();
                }
                ovl02_D_80186c94->Bfr |= *ovl02_D_80186c94->Rdptr++ << (24 - Incnt);
                Incnt += 8;
            } while (Incnt <= 24);
        }
        ovl02_D_80186c94->Incnt = Incnt;
    }
}

void ovl02_8017bd8c(void) {
    extern s32 ovl02_8017b8f4(void);
    extern LayerData_u6 *ovl02_D_80186c94;

    s32 Incnt;

    ovl02_D_80186c94->Bfr = 0;
    Incnt = ovl02_D_80186c94->Incnt;
    Incnt -= 32;
    if (ovl02_D_8018581c && (ovl02_D_80186c94->Rdptr >= ovl02_D_80186c94->Rdmax - 4)) {
        while (Incnt <= 24) {
            if (ovl02_D_80186c94->Rdptr >= ovl02_D_80186c94->Rdmax) {
                ovl02_8017b9ec();
            }
            ovl02_D_80186c94->Bfr |= ovl02_8017b8f4() << (24 - Incnt);
            Incnt += 8;
        }
    } else {
        while (Incnt <= 24) {
            if (ovl02_D_80186c94->Rdptr >= ovl02_D_80186c94->Rdbfr + 2048) {
                ovl02_8017b7e8();
            }
            ovl02_D_80186c94->Bfr |= *ovl02_D_80186c94->Rdptr++ << (24 - Incnt);
            Incnt += 8;
        }
    }
    ovl02_D_80186c94->Incnt = Incnt;
}

s32 ovl02_8017bec8(s32 arg0) {
    s32 temp_s0;

    temp_s0 = ovl02_8017bbb0(arg0);
    ovl02_8017bbe8(arg0);
    return temp_s0;
}

s32 ovl02_8017befc(void) {
    s32 temp_s0;

    temp_s0 = ovl02_8017bbb0(0x20);
    ovl02_8017bd8c();
    return temp_s0;
}
