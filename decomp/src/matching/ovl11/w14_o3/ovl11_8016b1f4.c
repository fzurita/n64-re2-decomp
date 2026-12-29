typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 a[3][3];
} Tbl9;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u32 flags;
    u8 pad04[0x1A];
    u16 f1E;
    u8 pad20[2];
    u16 f22;
    u8 pad24[2];
    u16 f26;
    u8 pad28[0x10];
    u8 f38[0x28];
    u32 f60;
    u8 pad64[0xCC];
    s16 f130;
    s16 f132;
    s8 f134;
    s8 f135;
    s16 f136;
    u8 pad138[0x40];
} Part11;

typedef struct {
    u8 pad0[4];
    s32 f04;
} Work11Hdr;

typedef struct {
    u8 pad0[4];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC[0x1B];
    s8 f207;
    u8 pad208[0x2C];
    Part11 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
    u8 pad270[0x46];
    u16 f2B6;
    u8 pad2B8[0x18];
    u8 f2D0;
} Work11;

typedef struct {
    u8 pad0[0x1E9];
    u8 f1E9;
    u8 f1EA;
} Work11Alt;

extern u32 func_80033604(void);
extern void func_80035b84(void *);
extern void func_80037780(s32, s32, void *, SVECTOR *);
extern void func_80077d18(s32, void *);
extern s32 func_80089d54(void *, s32, s32, s32);
extern void ovl11_80167910(void *);
extern void ovl11_80167abc(void *);
extern void ovl11_80167ba4(void *);
extern void ovl11_80167c88(void *);
extern Tbl9 ovl11_D_8016de5c;

void ovl11_8016b1f4(Work11 *arg0, s32 arg1, s32 arg2) {
    Tbl9 tbl;
    SVECTOR sv;
    Part11 *p;

    tbl = ovl11_D_8016de5c;
    switch (arg0->f06) {
    case 0:
        arg0->f2B6 |= 4;
        if (arg0->f2D0 == 1) {
            arg0->f2B6 &= ~4;
        }
        if (((Work11Alt *)arg0)->f1E9 < tbl.a[arg0->f2D0][0]) {
            arg0->f1E8 = (tbl.a[arg0->f2D0][1] << 24) + 0x1F00;
            arg0->f207 = 0;
        } else {
            arg0->f2B6 &= ~4;
            arg0->f1E8 = (tbl.a[arg0->f2D0][2] << 24) + 0x1E1F00;
            arg0->f207 = 1;
        }
        arg0->f06 = 1;
        p = &arg0->f234[8];
        arg0->f25C |= 1;
        arg0->f26F |= 0x80;
        sv.vx = p->f1E;
        sv.vy = p->f22 + 0x12C;
        sv.vz = p->f26;
        p = arg0->f234;
        func_80037780(0x1FA0, arg0->f66, p->f38, &sv);
        func_80077d18((func_80033604() & 1) ? 0xD : 0xB, arg0);
        func_80035b84(arg0);
        if (arg0->f05 == 0xA && !(arg0->f1AA & 0x80)) {
            ovl11_80167910(arg0);
        }
        if (arg0->f05 == 0xB) {
            ovl11_80167abc(arg0);
            p = &arg0->f234[8];
            p->flags |= 0x10;
            p->f136 = -0x7FE2;
            p->f130 = 0;
            p->f132 = 0;
            p->f134 = 0xA;
            p->f135 = 0xA;
            p->f60 = 0x304040;
            func_80037780(0x040F0FA0, arg0->f66, p->f38, (SVECTOR *)0);
        }
        if (arg0->f05 == 9 || arg0->f05 == 0x11) {
            if (!(arg0->f1AA & 0x80)) {
                ovl11_80167ba4(arg0);
            }
        }
        if (arg0->f05 == 0xE) {
            ovl11_80167c88(arg0);
        }
        arg0->f1E0 = 0xB;
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            if (arg0->f207 == 0) {
                arg0->f06 = 2;
            } else {
                arg0->f06 = 3;
            }
        }
        break;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0x80);
        if (((Work11Alt *)arg0)->f1EA == 0) {
            arg0->f06 = 3;
        }
        break;
    case 3:
        ((Work11Hdr *)arg0)->f04 = 0x07000000;
        break;
    }
}
