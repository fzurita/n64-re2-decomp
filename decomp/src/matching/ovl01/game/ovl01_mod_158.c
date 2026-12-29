/* Merged Pure-C TU: ovl01/game/ovl01_mod_158 (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[8];
    u8 f08;
    u8 f09;
    u8 pad0A[0x6E];
    u8 f78[0x40];
    u8 fB8[4];
    u8 fBC[4];
    s32 fC0;
    s32 fC4;
    u8 padC8[0x14];
    s32 fDC;
    u8 padE0[0x4C];
    s16 f12C;
    s16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x68];
    s32 f1A4;
    u8 pad1A8[2];
    u16 f1AA;
    u8 pad1AC[0x44];
    u16 f1F0;
    u8 pad1F2[0xC];
    s16 f1FE;
    u8 pad200[0x18];
    s32 f218;
    s32 f21C;
    s32 f220;
    u8 pad224[0x10];
    s32 *f234;
    u8 pad238[0x42];
    s16 f27A;
    u8 pad27C[8];
    s32 f284;
    u8 pad288[0x18];
    void *f2A0;
    void *f2A4;
} Player55574;
typedef struct {
    u8 pad0[0x18270];
    u32 f18270;
    s32 f18274;
    s32 f18278;
    u8 pad1827C[0x19AC];
    s16 f19C28;
    u8 pad19C2A[0x79DE];
    s16 f21608;
} G800c76b0;
typedef struct {
    u8 pad0[8];
    u8 f08;
    u8 pad09;
    u8 f0A;
} G8012bf98;
typedef struct {
    u8 pad0[0xB4];
    s32 fB4;
    s32 fB8;
    s32 fBC;
    s32 fC0;
} Sub1028;
typedef struct {
    u8 pad0[8];
    u8 f08;
} S558fcArg;
typedef struct {
    u8 pad0[0x19A60];
    s32 f19a60;
} S558fcGlob;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    s32 f19A60;
    u8 pad19A64[0x16];
    u16 f19A7A;
    u8 pad19A7C[0x2B8];
    u16 f19D34;
    u8 f19D36;
} S_800c76b0;
typedef struct {
    u8 pad0[0x60];
    s32 f60;
    u8 pad64[0x68];
    u32 fCC;
} S_f234;
typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 pad5[3];
    u8 f8;
    u8 pad9[0x5D];
    s16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[2];
    u16 f1AA;
    u8 pad1AC[0x3D];
    u8 f1E9;
    u8 pad1EA[8];
    s16 f1F2;
    u8 pad1F4[0xA];
    s16 f1FE;
    u8 pad200[0x18];
    s32 f218;
    u8 pad21C[0x18];
    S_f234 *f234;
    u8 pad238[0x37];
    u8 f26F;
} S_arg0;
typedef struct {
    s32 f00;
    u8 pad04[0x18];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x10];
    u8 f38[0x14];
    u8 f4C[0xC];
    s16 f58;
    s16 f5A;
    s16 f5C;
    u8 pad5E[6];
    void *f64;
    u8 pad68[0xC4];
    void *f12C;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x3C];
} Bone178;
typedef struct {
    u8 pad0[4];
    s8 f04;
    u8 pad05[3];
    u8 f08;
    u8 pad09[0x123];
    s16 f12C;
    s16 f12E;
    u8 pad130[4];
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x6E];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s32 f1E8;
    u8 pad1EC[0x1C];
    u8 f208[0x14];
    s32 f21C;
    s32 f220;
    u8 pad224[0x10];
    Bone178 *f234;
    u8 pad238[0x18];
    void *f250;
    void *f254;
    u8 pad258[4];
    s8 f25C;
    s8 f25D;
    u8 pad25E[6];
    s16 f264;
    u8 pad266[2];
    s16 f268;
    u8 pad26A[2];
    s16 f26C;
    u8 pad26E;
    s8 f26F;
} Player55C14;
typedef struct {
    u8 pad0[0x18572];
    u8 f18572;
} G800c76b0_u4;
typedef struct {
    u8 pad0[0x18264];
    s32 f18264;
    s32 f18268;
} S_800c76b0_u5;
typedef struct {
    u8 pad0[5];
    u8 f5;
    u8 pad1[0x19E];
    s32 f1A4;
    u8 pad2[0x70];
    s32 f218;
} Arg55fa4;

extern s32 D_800b8f60;
extern s32 D_800b8f64;
extern s32 D_800c52dc;
extern s32 D_800e8ce0;
extern u16 D_8010db80[];
extern u16 D_8010dba0[];
extern u16 D_8010dbc0[];
extern u16 D_8010dbe0[];
extern u8 D_8010dc01;
extern s32 D_8010dd58;
extern s32 D_8010dd5c;
extern s32 D_8010dd60;
extern s32 D_8010dd64;
extern G8012bf98 D_8012bf98;
extern void (*D_8010dc10[])(S_arg0 *, s32, s32);
extern s32 D_8010dc34;
extern s32 D_800e8cc0;
extern void (*D_8010dc38[])(void *, s32, s32);
extern void (*D_8010dc68[])(void *, s32, s32);

extern s32 func_80004cfc(u16, s32, s32, void *);
extern s32 func_80005e84(u16, s32);
extern s32 func_80005ee8(u16, s32);
extern void func_80035c08(Player55574 *, s32);
extern void func_8005a3d0(Player55574 *);
extern void func_800761ac(u8);
extern void func_800824b8(s32);
extern s32 func_800837ac(void *, s32);
extern void func_80085398(s32, s32, void *);
extern s32 func_800874d4(s32, void *, void *, u16, void *);
extern void func_80087868(void *, u16);
extern void func_8008794c(Player55574 *, void *, s32);
extern s32 func_80088eec(Player55574 *, s32);
extern s32 func_80088f1c(Player55574 *, s32, s32, s32);
extern void func_8008af50(s32);
extern s32 func_8008cce4(s32);
extern void func_800350e8(S558fcArg *);
extern void func_800351e8(S558fcArg *);
extern void func_80035c9c(S558fcArg *);
extern void func_80034280(S_arg0 *, s32);
extern void func_80057718(S_arg0 *, s32, s32);
extern void func_80059ed8(s32);
extern void func_8005c03c(S_arg0 *);
extern void func_8005c27c(S_arg0 *);
extern void func_8005c32c(S_arg0 *);
extern void func_8005fce0(S_arg0 *);
extern void func_800339dc(void *, s32, s32, s32, void *);
extern void func_8005fa54(Player55C14 *);
extern void func_80089d54(Player55C14 *, s32, s32, s32);
void func_800558fc(S558fcArg *arg0);
void func_800559a8(void);

void func_80055574(Player55574 *arg0) {
    extern G800c76b0 D_800c76b0;

    s32 buf;
    s32 saved_buf;
    u16 id_val;
    s32 sz;
    Sub1028 *p;
    s32 a, b, c, d;

    buf = D_800c52dc + 0x17800;
    func_80085398(buf, D_800c52dc + 0x3B800, &D_800b8f60);
    buf = (buf + 7) & ~7;
    func_8008af50(2);
    arg0->f218 = buf;
    buf = (func_80005e84(D_8010db80[arg0->f08], buf) + 7) & ~7;
    arg0->f1A4 = buf;
    buf = (func_80005ee8(D_8010dba0[arg0->f08], buf) + 7) & ~7;
    arg0->f220 = 0;
    arg0->f21C = 0;
    arg0->fC4 = 0;
    arg0->fC0 = 0;
    arg0->fC4 = buf;
    buf += func_80004cfc(D_8010dbc0[arg0->f08], buf, 1, &D_800b8f64);
    buf = (buf + 7) & ~7;
    func_800824b8(arg0->fC4);
    id_val = D_8010dbe0[arg0->f08];
    func_80087868(arg0->f78, id_val);
    buf = func_800874d4(buf, arg0->fB8, arg0->fBC, id_val, arg0->f78);
    arg0->fDC = -1;
    if (arg0->f08 == 0xE) {
        saved_buf = buf;
        buf += 0x2800;
    }
    buf = func_80088eec(arg0, buf);
    D_800c76b0.f18274 = buf;
    buf = func_80088f1c(arg0, buf, arg0->f1A4, 1);
    if (arg0->f08 == 0xE) {
        func_80035c08(arg0, saved_buf);
    }
    D_800c76b0.f18278 = buf;
    D_800c76b0.f18270 = 0xD2706CA4;
    p = (Sub1028 *)((u8 *)arg0->f234 + 0x1028);
    a = p->fB4;
    b = p->fBC;
    c = p->fB8;
    d = p->fC0;
    arg0->f1FE = 0xC8;
    D_8010dd58 = a;
    D_8010dd5c = b;
    D_8010dd60 = c;
    D_8010dd64 = d;
    if (arg0->f08 == 0xD) {
        arg0->f1FE = 0x190;
    }
    arg0->f27A = 0x1000;
    arg0->f1F0 = 0;
    if (D_8012bf98.f08 != 0x80) {
        arg0->f1AA = D_8012bf98.f0A;
    } else {
        arg0->f1AA = 0;
    }
    func_8005a3d0(arg0);
    arg0->f09 = 0x80;
    D_800c76b0.f21608 = arg0->f08;
    D_800c76b0.f19C28 = 0;
    func_800761ac(((u8 *)&arg0->f1AA)[1]);
    arg0->f284 = 1;
    arg0->f134 = -0x5FA;
    arg0->f136 = 0x1C2;
    arg0->f138 = 0x1C2;
    arg0->f13A = 0x5FA;
    arg0->f12C = 0x1C2;
    arg0->f12E = 0x1C2;
    arg0->f2A0 = func_800558fc;
    arg0->f2A4 = func_800559a8;
    arg0->f130 = 0;
    arg0->f132 = 0;
    if (arg0->f08 == 0xE) {
        *arg0->f234 |= 0x4000;
    }
    D_8010dc01 = 0;
    if ((arg0->f08 == 0 || arg0->f08 == 2) && func_800837ac(&D_800e8ce0, 0x3E) != 0) {
        func_8008794c(arg0, arg0->f234, 1);
    }
    if (func_8008cce4(arg0->f1AA & 0xFFF) != 0) {
        arg0->f1F0 |= 1;
    }
}

void func_800558fc(S558fcArg *arg0) {
    extern S558fcGlob D_800c76b0;

    if (D_800c76b0.f19a60 >= 0) {
        u8 v = arg0->f08;
        if (v < 10 && (v & 1)) {
            func_800350e8(arg0);
            return;
        }
    }
    if (arg0->f08 == 14) {
        func_80035c9c(arg0);
    }
    if (arg0->f08 == 15) {
        if (func_800837ac(&D_800e8ce0, 0xFF) != 0) {
            func_800351e8(arg0);
        }
    }
}

void func_800559a8(void) {

}

void func_800559b0(S_arg0 *arg0) {
    extern S_800c76b0 D_800c76b0;

    s32 pad[2];
    (void)&pad;
    if (D_8010dc34 != 0) {
        func_80059ed8(1000);
    }
    if (D_800c76b0.f19A60 >= 0) {
        D_800c76b0.f19A5C &= ~0x80;
        D_800c76b0.f19A7A &= 0xFFE0;
        if (arg0->f26F & 0x7F) {
            arg0->f26F--;
        }
        if (arg0->f8 == 0xD) {
            S_f234 *p = arg0->f234;
            u32 v = (u32)((arg0->f1F2 << 15) / arg0->f1FE) >> 8;
            u32 rgb = (v << 16) | (v << 8);
            p->f60 = rgb + 0x80;
            p->fCC = rgb | 0x800000FF;
            if (arg0->f1F2 < 0) {
                p->f60 = 0x80;
                p->fCC = 0x800000FF;
            }
            if (D_800c76b0.f19D34 != 0) {
                if (!(arg0->f1E9 & 1)) {
                    D_8010dc01++;
                }
                if (D_8010dc01 >= 0x41) {
                    D_8010dc01 = 0x40;
                }
            } else if (D_8010dc01 != 0 && !(arg0->f1E9 & 1)) {
                D_8010dc01--;
            }
            p->f60 += D_8010dc01 << 16;
        }
        if (D_800c76b0.f19D34 != 0) {
            if (--D_800c76b0.f19D36 == 0xFF) {
                D_800c76b0.f19D36 = 0x1E;
                if (arg0->f1F2 >= 2) {
                    arg0->f1F2--;
                }
            }
        }
        D_8010dc10[arg0->f4](arg0, arg0->f1A4, arg0->f218);
        func_80057718(arg0, 0x1B58, 0x5DC);
        func_80034280(arg0, arg0->f66);
        if ((arg0->f1AA & 0xFFF) == 0xC) {
            func_8005fce0(arg0);
        }
        func_8005c27c(arg0);
        func_8005c32c(arg0);
        func_8005c03c(arg0);
    }
}

void func_80055c14(Player55C14 *arg0) {
    extern G800c76b0_u4 D_800c76b0;

    s32 shadow_w;
    s32 shadow_h;
    Bone178 *b;
    Bone178 *base;
    u8 id;

    arg0->f04 = 1;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    arg0->f26F = 0;
    arg0->f250 = arg0;
    arg0->f254 = arg0;
    arg0->f1E8 = 0x02000000;
    func_80089d54(arg0, arg0->f21C, arg0->f220, 0x100);
    shadow_w = 0x1F4;
    arg0->f25D = 8;
    arg0->f25C = 0;
    b = &arg0->f234[8];
    b->f134 = 0x60;
    b->f136 = 0x60;
    b->f138 = 0x200;
    b->f130 = 0;
    b->f132 = 0;
    b->f13A = 0x138;
    id = arg0->f08;
    shadow_h = 0x258;
    if (id == 1 || id == 3 || id == 5 || id == 7 || id == 9) {
        shadow_w = 0x1A4;
        shadow_h = 0x208;
        arg0->f134 = -0x546;
        arg0->f136 = 0x15E;
        arg0->f13A = 0x546;
        arg0->f138 = 0x15E;
        arg0->f12C = 0x15E;
        arg0->f12E = 0x15E;
    }
    if (arg0->f08 == 0xE) {
        arg0->f134 = -0x546;
        arg0->f136 = 0x15E;
        arg0->f13A = 0x546;
        arg0->f138 = 0x15E;
        arg0->f12C = 0x15E;
        arg0->f12E = 0x15E;
        b = &arg0->f234[15];
        base = arg0->f234;
        base[15].f00 = 0;
        if (func_800837ac(&D_800e8cc0, 0x50) != 0) {
            base[15].f00 = 1;
        }
        shadow_w = 0x1A4;
        shadow_h = 0x208;
        b->f64 = base->f38;
        b->f1C = 0x42;
        b->f12C = base;
        b->f20 = -0x28E;
        b->f24 = 0;
        b->f58 = 0;
        b->f5A = 0;
        b->f5C = 0;
        b->f130 = 0;
        b->f132 = 0;
    }
    if (arg0->f08 == 0xF) {
        arg0->f134 = -0x32A;
        arg0->f136 = 0xFA;
        arg0->f13A = 0x32A;
        arg0->f138 = 0xFA;
        arg0->f12C = 0xFA;
        arg0->f12E = 0xFA;
        b = &arg0->f234[15];
        base = arg0->f234;
        base[15].f00 = 0;
        b->f64 = base->f38;
        b->f1C = 8;
        b->f12C = base;
        b->f20 = -0x1AD;
        b->f24 = 0;
        b->f58 = 0;
        b->f5A = 0;
        b->f5C = 0;
        b->f130 = 0;
        b->f132 = 0;
        base[15].f00 |= 0x40;
        if (func_800837ac(&D_800e8ce0, 0xFF) != 0) {
            base[15].f00 |= 1;
        }
        shadow_w = 0x172;
        shadow_h = 0x1CC;
    }
    if (arg0->f08 == 1 || arg0->f08 == 3 || arg0->f08 == 5 || arg0->f08 == 7 || arg0->f08 == 9) {
        Bone178 *base = arg0->f234;
        b = &arg0->f234[15];
        base = arg0->f234;
        b[0].f1C = -0x28;
        b[0].f20 = -0x170;
        b[0].f24 = 0;
        b[0].f130 = 0;
        b[0].f132 = 0;
        b[0].f5A = 0;
        b[0].f00 |= 0x41;
        b[1].f1C = -0x30;
        b[1].f20 = -0x20;
        b[2].f1C = -0x5B;
        b[2].f20 = 0x61;
        b[3].f1C = -1;
        b[3].f20 = 0x7F;
        b[1].f24 = 0;
        b[1].f130 = 0;
        b[1].f132 = 0;
        b[1].f5A = 0;
        b[2].f24 = 0;
        b[2].f130 = 0;
        b[2].f132 = 0;
        b[2].f5A = 0;
        b[3].f24 = 0;
        b[3].f130 = 0;
        b[3].f132 = 0;
        b[3].f5A = 0;
        b[1].f00 |= 0x41;
        b[2].f00 |= 0x41;
        b[3].f00 |= 0x41;
    }
    if (!(D_800c76b0.f18572 & 1)) {
        func_800339dc(arg0->f208, 0, shadow_w | (shadow_h << 16), 0, arg0->f234->f4C);
    }
    if ((arg0->f1AA & 0xFFF) == 0xC) {
        func_8005fa54(arg0);
    }
}

void func_80055fa4(Arg55fa4 *arg0) {
    extern S_800c76b0_u5 D_800c76b0;

    D_8010dc38[arg0->f5](arg0, D_800c76b0.f18264, D_800c76b0.f18268);
    D_8010dc68[arg0->f5](arg0, arg0->f1A4, arg0->f218);
}
