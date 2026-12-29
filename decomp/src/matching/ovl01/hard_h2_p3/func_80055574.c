typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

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

extern s32 func_80004cfc(u16, s32, s32, void *);
extern s32 func_80005e84(u16, s32);
extern s32 func_80005ee8(u16, s32);
extern void func_80035c08(Player55574 *, s32);
extern void func_800558fc(void);
extern void func_800559a8(void);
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
extern s32 D_800b8f60;
extern s32 D_800b8f64;
extern s32 D_800c52dc;
extern G800c76b0 D_800c76b0;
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

void func_80055574(Player55574 *arg0) {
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
