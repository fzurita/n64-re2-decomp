/* Merged Pure-C TU: ovl20/ovl20_mod_03 (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u1;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u32 f00;
    u32 f04;
    u8 pad08[0x16];
    s16 f1E;
    u8 pad20[2];
    s16 f22;
    u8 pad24[2];
    s16 f26;
    u8 pad28[0x10];
    MATRIX f38;
    u8 pad58[8];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f60;
    u8 pad64[0xAD];
    s8 f111;
    s8 f112;
    u8 pad113[9];
    s16 f11C;
    s16 f11E;
    u8 pad120[4];
    s16 f124;
    s16 f126;
    s16 f128;
    u8 pad12A[6];
    u8 f130;
    u8 pad131[0x47];
} Part;
typedef struct {
    u8 pad00[0x66];
    s16 f66;
    u8 pad68[0x19F];
    s8 f207;
    u8 pad208[0x2C];
    Part *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0x5A];
    u16 f2BA;
} Work;
typedef struct {
    u32 f0;
    u8 pad4[0x56];
    u16 f5A;
    u8 pad5C[0x11C];
} Part_u2;
typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f4;
    u8 pad8[0x5E];
    u16 f66;
    u8 pad68[0x180];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Part_u2 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x5D];
    u16 f2BA;
    u8 pad2BC[2];
    u8 f2BE;
} Work_u2;

extern s8 ovl20_D_80167fca;
extern s8 ovl20_D_80167fcb;

extern u32 func_80033604(void);
extern s32 func_8004226c();
extern s32 func_80052c6c();
extern void func_8004a5b4(void *, s32);
extern s32 ovl20_80164e20();
extern s32 ovl20_8016524c();
extern s32 ovl20_801626f4();
extern s32 ovl20_80166e9c();

void ovl20_80165e1c(u8 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_800334c8();
    extern s32 func_80037780();
    extern s32 func_80089d54();

    SVECTOR sp10;

    *(u8 *)(arg0 + 0x2BE) |= 0x52;
    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        u8 *p = *(u8 **)(arg0 + 0x234);
        *(s32 *)(arg0 + 0x1E8) = 0x02001F00;
        *(u8 *)(arg0 + 6) = 1;
        *(u16 *)(arg0 + 0x2BA) |= 1;
        *(s32 *)(p + 0xD38) |= 0x40;
        *(u8 *)(arg0 + 0x25C) &= 0xFD;
        *(u16 *)(arg0 + 0x2BA) |= 0x200;
    }
    case 1:
        if (*(u8 *)(arg0 + 0x1E9) == 0x23) {
            func_80052c6c(8, 0x96, 0);
        }
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            u8 *p = *(u8 **)(arg0 + 0x234);
            *(u8 *)(arg0 + 6) = 2;
            *(s32 *)(p + 0xEB0) |= 0x200;
            *(s32 *)(p + 0x1028) |= 0x200;
            *(s32 *)(p + 0x11A0) |= 0x200;
            *(s32 *)(arg0 + 0x1E8) = 0x09001F00;
            *(u16 *)(arg0 + 0x1F4) = 0xB4;
            *(u8 *)(arg0 + 0x207) = 0;
        }
        func_80032b5c(arg0, 0);
        {
            u8 *p = *(u8 **)(arg0 + 0x234);
            func_8004226c(p + 0x1B0, p + 0xD40, p + 0xD70);
        }
        break;
    case 2:
        if ((s8)(--*(s8 *)(arg0 + 0x207)) == -1) {
            *(u8 *)(arg0 + 0x207) = (func_80033604() & 1) + 1;
            *(s16 *)(arg0 + 0x1F6) = 0x20 - (func_80033604() & 0x3F);
            *(s16 *)(arg0 + 0x1E0) = 0x10 - (func_80033604() & 0x1F);
            *(s16 *)(arg0 + 0x1E4) = 0x10 - (func_80033604() & 0x1F);
        }
        *(u16 *)(arg0 + 0x66) += *(u16 *)(arg0 + 0x1F6);
        *(s32 *)(arg0 + 0x28) += *(s16 *)(arg0 + 0x1E0);
        *(s32 *)(arg0 + 0x30) += *(s16 *)(arg0 + 0x1E4);
        func_80089d54(arg0, arg1, arg2, 0x80);
        if ((s16)(--*(s16 *)(arg0 + 0x1F4)) == -1) {
            *(u8 *)(arg0 + 6) = 3;
            *(s16 *)(*(u8 **)(arg0 + 0x234) + 0xE54) = 0xFF;
        }
        if (!(*(u16 *)(arg0 + 0x1F4) & 3)) {
            u8 *p = *(u8 **)(arg0 + 0x234);
            u8 *q = p + 0xD38;
            s32 r;
            r = (func_80033604() & 0x7F) - 0x40;
            sp10.vx = *(u16 *)(q + 0x1E) - r;
            r = (func_80033604() & 0x7F) - 0x40;
            sp10.vy = *(u16 *)(q + 0x22) - r;
            r = (func_80033604() & 0x7F) - 0x40;
            sp10.vz = *(u16 *)(q + 0x26) - r;
            func_80037780(((func_80033604() & 0xFF) * 8) | 0x91000, (s16)(*(u16 *)(arg0 + 0x66) - 0x400), p + 0x1B0, &sp10);
        }
        break;
    case 3:
        *(s32 *)(arg0 + 0x1E8) = 0x0B001F00;
        *(u8 *)(arg0 + 6) = 4;
    case 4:
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            *(u8 *)(arg0 + 6) = 5;
            *(s32 *)(arg0 + 0x1E8) = 0x03001F00;
        }
        break;
    case 5:
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            *(s32 *)(arg0 + 4) = 0x01010000;
            *(s8 *)(arg0 + 0x2BC) = 6;
            *(u8 *)(arg0 + 0x2BE) &= 0x7F;
            *(u16 *)(arg0 + 0x2BA) &= 0xFDFF;
        }
        break;
    }
    if (!(*(u8 *)(arg0 + 0x1E9) & 0xF)) {
        ovl20_D_80167fca = 3 - ((func_80033604() & 0xFF) % 6U);
        ovl20_D_80167fcb = 0xF - ((func_80033604() & 0xFF) % 30U);
    }
}

void ovl20_80166220(Work *arg0, Part *arg1) {
    extern void func_80037780(s32, s16, MATRIX *, SVECTOR_u1 *);

    SVECTOR_u1 sv;
    s32 i;
    Part *p;

    if (arg0->f2BA & 1) {
        arg1->f00 |= 0x40;
        arg0->f2BA = (arg0->f2BA | 2) & 0xFFFE;
        arg1->f130 = 0;
    }

    if (arg0->f2BA & 2) {
        s32 *pos = arg1->f38.t;
        p = &arg0->f234[1];
        switch (arg1->f130) {
        case 0:
            arg1->f130 = 1;
            arg1->f11C = 0x64;
            arg1->f112 = 4;
            arg1->f111 = 0;
            sv.vx = arg1->f1E - ((func_80033604() & 0x7F) - 0x40);
            sv.vy = arg1->f22 - ((func_80033604() & 0x7F) - 0x40);
            sv.vz = arg1->f26 - ((func_80033604() & 0x7F) - 0x40);
            func_80037780(0x91F40, arg0->f66 - 0x400, &p->f38, &sv);
        case 1:
            if (++arg1->f111 < 0x5A && !(arg1->f111 & 3)) {
                sv.vx = arg1->f1E - ((func_80033604() & 0x7F) - 0x40);
                sv.vy = arg1->f22 - ((func_80033604() & 0x7F) - 0x40);
                sv.vz = arg1->f26 - ((func_80033604() & 0x7F) - 0x40);
                func_80037780((((func_80033604() & 0xFF) * 8) + 0x1000) | 0x80000, arg0->f66 - 0x400, &p->f38, &sv);
                sv.vx = 0x40 - (func_80033604() & 0x7F);
                sv.vy = 0x40 - (func_80033604() & 0x7F);
                sv.vz = 0x40 - (func_80033604() & 0x7F);
                func_80037780((((func_80033604() & 0xFF) * 8) + 0x1000) | 0x80000, 0, &arg1->f38, &sv);
            }
            pos[1] += (arg1->f11C += 0x1E);
            if (arg0->f25E - 0xC8 < pos[1]) {
                pos[1] = arg0->f25E - 0xC8;
                arg1->f112--;
                arg1->f11C *= -1;
                arg1->f11C >>= 1;
                sv.vx = 0x40 - (func_80033604() & 0x7F);
                sv.vy = 0x40 - (func_80033604() & 0x7F);
                sv.vz = 0x40 - (func_80033604() & 0x7F);
                func_80037780(((func_80033604() & 0xFF) * 8) | 0x81000, 0, &arg1->f38, &sv);
                if (arg1->f112 == 0) {
                    arg1->f130 = 2;
                }
            }
            break;
        case 2:
            arg1->f130 = 3;
            for (i = 4; i != 0; i--) {
                p = &arg1[i] - 1;
                p->f00 |= 0x2000;
                p->f124 = 0x1000;
                p->f126 = 0x1000;
                p->f128 = 0x1000;
            }
            arg1->f11C = 0;
        case 3:
            arg1->f11C++;
            pos[1] += 2;
            for (i = 4; i != 0; i--) {
                p = &arg1[i] - 1;
                p->f00 |= 0x2000;
                p->f124 += 0x14;
                p->f126 -= 0x28;
                p->f128 += 0x14;
                p->f60.w += 0xFFFEFFFF;
            }
            if (!(arg1->f11C & 1)) {
                sv.vx = 0x80 - (func_80033604() & 0xFF);
                sv.vy = 0x80 - (func_80033604() & 0xFF);
                sv.vz = 0x80 - (func_80033604() & 0xFF);
                func_80037780((((func_80033604() & 0xFF) * 4) + 0x448) | 0x80000, 0, &arg1[(func_80033604() & 1) + 1].f38, &sv);
            }
            if (arg1->f126 < 0x28) {
                arg1->f130 = 4;
            }
            break;
        case 4:
            for (i = 4; i != 0; i--) {
                p = &arg1[i] - 1;
                func_8004a5b4(&p->f04, 1);
                p->f04 |= 2;
                p->f60.w -= 0x2000;
            }
            arg1->f130 = 5;
        case 5:
            if (arg1->f60.b.b3 != 0) {
                for (i = 4; i != 0; i--) {
                    p = &arg1[i] - 1;
                    p->f60.w += 0xFFFEFFFF;
                }
            }
            if (arg1->f60.w & 0xFF00) {
                for (i = 4; i != 0; i--) {
                    p = &arg1[i] - 1;
                    p->f60.w -= 0x100;
                }
            } else {
                arg1->f130 = 6;
            }
            break;
        case 6:
            for (i = 4; i != 0; i--) {
                p = &arg1[i] - 1;
                p->f04 &= ~2;
                p->f00 &= ~0x2000;
                p->f00 |= 0x400;
                p->f00 &= ~0x40;
                p->f00 &= ~0x200;
                if (i != 1) {
                    p->f00 |= 0x800;
                }
                p->f60.w = 0x508050;
                p->f124 = 0x1000;
                p->f126 = 0;
                p->f128 = 0x1000;
            }
            arg1->f130 = 7;
            arg1->f11C = 0;
        case 7:
            if (arg1->f11C == 0xFF) {
                arg1->f130 = 8;
                arg1->f112 = 4;
                arg1->f11C = 0;
                arg1->f111 = 1;
                arg1->f11E = 0;
            }
            break;
        case 8:
            if (!(++arg1->f11C & 3)) {
                sv.vx = 0x80 - (func_80033604() & 0xFF);
                sv.vy = 0x80 - (func_80033604() & 0xFF);
                sv.vz = 0x80 - (func_80033604() & 0xFF);
                func_80037780((((func_80033604() & 0xFF) * 8) + 0xC18) | 0x80000, arg0->f66 - 0x400, &arg1->f38, &sv);
                sv.vx = 0x80 - (func_80033604() & 0xFF);
                sv.vy = 0x80 - (func_80033604() & 0xFF);
                sv.vz = 0x80 - (func_80033604() & 0xFF);
                func_80037780((((func_80033604() & 0xFF) * 8) + 0x830) | 0x110000, arg0->f66 - 0x400, &arg1->f38, &sv);
            }
            if (arg1->f11C >= 0x3D && arg1->f60.b.b3 != 0x80) {
                p = arg1;
                for (i = 4; i != 0; i--) {
                    p->f60.w += 0x80008;
                    p++;
                }
            }
            p = &arg1[arg1->f112] - 1;
            p->f126 += 0xF0 + (arg1->f111 * 0x78);
            arg1->f111 *= -1;
            if (p->f126 >= 0x1001) {
                p->f126 = 0x1000;
                p->f00 &= ~0x400;
                p[1].f00 &= ~0x800;
                arg1->f112--;
                arg0->f207 = 0;
                if (arg1->f112 == 0) {
                    arg1->f130 = 9;
                }
            }
            break;
        case 9:
            break;
        }
    }
}

void ovl20_801669bc(Work_u2 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(void *, s32);
    extern void func_800334c8(void *, s32, s32, s32);
    extern s32 func_80089d54(void *, s32, s32, s32);

    s32 pad[10];
    Part_u2 *p;

    arg0->f2BE |= 0x82;
    switch (arg0->f4.b.b2) {
    case 0:
        p = arg0->f234;
        arg0->f1E8 = 0x06000700;
        arg0->f4.b.b2 = 1;
        arg0->f1F4 = 0;
        arg0->f25C &= 0xFD;
        arg0->f66 += p->f5A;
        p->f5A = 0;
        arg0->f2BA |= 0x1000;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f4.w = 0x01010000;
            arg0->f2BE &= 0x7F;
            p = &arg0->f234[2];
            p[0].f0 &= ~0xC00;
            p[1].f0 &= ~0xC00;
            arg0->f2BA &= 0xEFFF;
        }
        func_80032b5c(arg0, 0);
        break;
    }
    if ((*((u8 *)arg0 + 0x1E9) & 0xF) == 0) {
        ovl20_D_80167fca = 3 - (func_80033604() & 0xFF) % 6U;
        ovl20_D_80167fcb = 15 - (func_80033604() & 0xFF) % 30U;
    }
}

void ovl20_80166b6c(u8 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_800334c8();
    extern s32 func_80037780();
    extern s32 func_80089d54();

    s32 pad[2];

    *(u8 *)(arg0 + 0x2BE) |= 0x82;
    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        u8 *p = *(u8 **)(arg0 + 0x234);
        *(u8 *)(arg0 + 6) = 1;
        *(s32 *)(arg0 + 0x1E8) = 0x06000700;
        *(u8 *)(arg0 + 0x25C) &= 0xFD;
        *(u16 *)(arg0 + 0x66) += *(u16 *)(p + 0x5A);
        *(u16 *)(p + 0x5A) = 0;
        if (*(u8 *)(arg0 + 5) == 0x11) {
            ovl20_80164e20(arg0);
        }
        *(u16 *)(arg0 + 0x2BA) |= 0x1000;
    }
    case 1:
        if (*(u8 *)(arg0 + 5) == 0xE) {
            if (!(*(u8 *)(arg0 + 0x1E9) & 3)) {
                ovl20_8016524c(arg0, 0);
            }
        }
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            u8 *p1, *p2, *p3, *p4;
            *(s32 *)(arg0 + 0x1E8) = 0x0A003F00;
            *(u8 *)(arg0 + 6) = 2;
            *(u8 *)(arg0 + 0x25C) &= 0xFD;
            p1 = *(u8 **)(arg0 + 0x234);
            func_80037780((((func_80033604() & 0xFF) * 4) + 0x17D0) | 0x040F0000, *(s16 *)(arg0 + 0x66), p1 + 0xD70, 0);
            p2 = *(u8 **)(arg0 + 0x234);
            func_80037780((((func_80033604() & 0xFF) * 4) + 0x1FA0) | 0x040F0000, *(s16 *)(arg0 + 0x66), p2 + 0x1350, 0);
            p3 = *(u8 **)(arg0 + 0x234);
            func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x040F0000, *(s16 *)(arg0 + 0x66), p3 + 0x4A0, 0);
            p4 = *(u8 **)(arg0 + 0x234);
            func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x040F0000, *(s16 *)(arg0 + 0x66), p4 + 0x1B0, 0);
            if (*(u8 *)(arg0 + 5) == 0xE) {
                ovl20_8016524c(arg0, 1);
            }
        }
        func_80032b5c(arg0, 0);
        break;
    case 2:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
            *(s32 *)(arg0 + 4) = 0x01010000;
            *(u8 *)(arg0 + 0x2BE) &= 0x7F;
        }
        func_80032b5c(arg0, 0);
        break;
    }
    if (!(*(u8 *)(arg0 + 0x1E9) & 3)) {
        ovl20_D_80167fca = 3 - ((func_80033604() & 0xFF) % 6U);
        ovl20_D_80167fcb = 0xF - ((func_80033604() & 0xFF) % 30U);
    }
}

void ovl20_80166e58(void *arg0) {
    if ((*(u16 *)((s8 *)(arg0) + (0x2BA))) & 0x2000) {
        (*(s16 *)((s8 *)(arg0) + (0x1F2))) = 0;
        (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x298)));
        ovl20_801626f4();
        return;
    }
    ovl20_80166e9c();
}
