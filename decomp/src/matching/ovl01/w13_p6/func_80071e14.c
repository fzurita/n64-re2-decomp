typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct {
    u8 pad00[0x1C];
    u8 *f1C;
} ScriptCtx;

typedef struct {
    u8 f00;
    u8 f01;
    s8 f02;
    u8 f03;
    u16 f04;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    s16 f0A;
    s16 f0C;
    s16 f0E;
    s16 f10;
    u16 f12;
    u16 f14;
} SpawnCmd;

typedef struct {
    u8 pad00[0x4C];
    u32 f4C;
} Sub27C;

typedef struct Obj {
    u32 f00;
    u32 f04;
    u8 f08;
    u8 f09;
    u8 pad0A[2];
    u8 f0C;
    u8 pad0D[0x1B];
    s32 f28;
    s32 f2C;
    s32 f30;
    s16 f34;
    s16 f36;
    s16 f38;
    u8 pad3A[0x2A];
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad6A[0xC2];
    s16 f12C;
    s16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x64];
    u8 f1A0;
    u8 f1A1;
    u8 f1A2;
    u8 pad1A3;
    u32 f1A4;
    s16 f1A8;
    u16 f1AA;
    u8 pad1AC[8];
    s16 f1B4;
    s16 f1B6;
    u8 pad1B8[0x2E];
    u8 f1E6;
    u8 pad1E7;
    u8 f1E8;
    u8 pad1E9[3];
    u8 f1EC;
    u8 pad1ED[3];
    s16 f1F0;
    u8 pad1F2[2];
    u16 f1F4;
    u16 f1F6;
    u8 pad1F8[0x20];
    u32 f218;
    u32 f21C;
    u32 f220;
    u32 f224;
    u32 f228;
    u8 pad22C[0x2C];
    u32 f258;
    u8 f25C;
    u8 pad25D;
    s16 f25E;
    u8 pad260[8];
    s16 f268;
    u8 f26A;
    u8 f26B;
    s16 f26C;
    u8 pad26E;
    u8 f26F;
    s16 f270;
    s16 f272;
    s16 f274;
    s16 f276;
    u8 pad278[2];
    s16 f27A;
    u8 pad27C[4];
    u32 f280;
    u32 f284;
    u8 pad288[4];
    u32 f28C;
    u32 f290;
    u8 pad294[2];
    u8 f296;
    u8 pad297[9];
    u32 f2A0;
    u32 f2A4;
    u8 pad2A8[6];
    s16 f2AE;
} Obj;

typedef struct {
    u8 pad00[0x1827C];
    Sub27C *f1827C;
    u8 pad18280[4];
    u32 f18284;
    u8 pad18288[4];
    Obj **f1828C;
    u8 pad18290[0x17CC];
    u32 f19A5C;
    u8 pad19A60[0x16];
    u8 f19A76;
    u8 pad19A77[0x2C1];
    Obj *f19D38[32];
    u8 pad19DB8[0x7840];
    s16 f215F8;
} GlobalC76B0;

typedef struct {
    u8 pad00[0x145C];
    u32 f145C;
    Obj *f1460;
    u8 f1464;
    u8 pad1465;
    u8 f1466;
    u8 f1467;
    u8 f1468;
    u8 pad1469[3];
    u8 f146C;
    u8 f146D;
} Global113AD0;

extern GlobalC76B0 D_800c76b0;
extern Global113AD0 D_80113ad0;
extern SpawnCmd *D_80115284;
extern u8 D_800e8d08[];
extern u8 D_800e8d28[];

s32 func_800837ac(u8 *, u32);
void func_8003287c(u32);
u32 func_8006d108(u32);
u32 func_80031c14(u32, Obj *, u32);
u32 func_80082674(Obj *, Obj *, u32);
u32 func_80088eec(Obj *, u32);
u32 func_80088f1c(Obj *, u32, u32, u32);
void func_800661e4(Obj *, u32);

s32 func_80071e14(ScriptCtx *arg0) {
    GlobalC76B0 *g = &D_800c76b0;
    u8 *tbl;
    s32 idx;
    Obj *obj;
    u32 mem;

    D_80115284 = (SpawnCmd *)arg0->f1C;
    if (g->f215F8 >= 3 || (g->f19A5C & 0x02000000)) {
        tbl = D_800e8d28;
    } else {
        tbl = D_800e8d08;
    }

    if (D_80115284->f09 == 0xFF || func_800837ac(tbl, D_80115284->f09) == 0) {

    func_8003287c(D_80115284->f03);
    idx = D_80115284->f02 + 2;
    if (idx != 1) {
        g->f19A76++;
    }

    obj = g->f19D38[idx] = (Obj *)(g->f18284 = (g->f18284 + 7) & ~7);
    obj->f0C = idx;
    g->f18284 += 0x300;
    if (g->f1828C < &g->f19D38[idx + 1]) {
        g->f1828C = &g->f19D38[idx + 1];
    }
    mem = g->f18284;

    obj->f00 = 1;
    obj->f296 = D_80115284->f07;
    if (D_80113ad0.f146C != D_80115284->f07) {
        if (D_80113ad0.f146C != 0) {
            D_80113ad0.f146D = D_80115284->f07;
        } else {
            D_80113ad0.f146C = D_80115284->f07;
        }
    }

    obj->f28 = obj->f34 = D_80115284->f0A;
    obj->f2C = obj->f36 = D_80115284->f0C;
    obj->f30 = obj->f38 = D_80115284->f0E;
    obj->f1B4 = D_80115284->f0A;
    obj->f1B6 = D_80115284->f0E;
    obj->f64 = 0;
    obj->f66 = D_80115284->f10;
    obj->f68 = 0;
    obj->f08 = D_80115284->f03;
    obj->f1AA = D_80115284->f04;
    obj->f26A = D_80115284->f09;
    obj->f26B = D_80115284->f08;
    obj->f1A2 = D_80115284->f06;
    obj->f25E = D_80115284->f06 * -1800;

    obj->f04 = 0;
    obj->f26C = 0;
    obj->f26F = 0;
    obj->f1F0 = 0;
    obj->f1E6 = 0;
    obj->f268 = 0;
    obj->f27A = 0x1000;
    obj->f270 = 0;
    obj->f272 = 0;
    obj->f274 = 0;
    obj->f276 = 0;
    obj->f2A0 = 0;
    obj->f2A4 = 0;
    obj->f280 = 0;
    obj->f2AE = 0;
    obj->f1A8 = 0;
    obj->f28C = 0;
    obj->f290 = 0;
    if (obj->f08 < 0x40) {
        obj->f09 = 4;
    } else {
        obj->f09 = 0x80;
    }

    obj->f134 = -0x5FA;
    obj->f136 = 0x1C2;
    obj->f138 = 0x1C2;
    obj->f13A = 0x5FA;
    obj->f12C = 0x1C2;
    obj->f12E = 0x1C2;
    obj->f1EC = idx & 7;
    obj->f284 = 0;
    obj->f130 = 0;
    obj->f132 = 0;

    if (obj->f08 != D_80113ad0.f1466) {
        Obj *prev;
        u32 v;

        D_80113ad0.f1466 = obj->f08;
        D_80113ad0.f1467 = obj->f26B;
        prev = D_80113ad0.f1460;
        D_80113ad0.f1460 = obj;
        v = func_8006d108(obj->f08);
        if (v != D_80113ad0.f1468) {
            obj->f26B &= 0x7F;
        }
        D_80113ad0.f1468 = v;
        mem = func_80031c14(D_80113ad0.f1466, obj, mem);
        D_80113ad0.f1464 = 0;
        D_80113ad0.f145C = D_800c76b0.f1827C->f4C;
        if (obj->f26B & 0x80) {
            obj->f21C = prev->f21C;
            obj->f220 = prev->f220;
            obj->f224 = prev->f224;
            obj->f228 = prev->f228;
        }
    } else {
        obj->f1A4 = D_80113ad0.f1460->f1A4;
        obj->f218 = D_80113ad0.f1460->f218;
        obj->f21C = D_80113ad0.f1460->f21C;
        obj->f220 = D_80113ad0.f1460->f220;
        obj->f224 = D_80113ad0.f1460->f224;
        obj->f228 = D_80113ad0.f1460->f228;
        obj->f258 = D_80113ad0.f1460->f258;
        mem = func_80082674(D_80113ad0.f1460, obj, mem);
        obj->f1A0 = D_80113ad0.f1460->f1A0;
        obj->f1A1 = D_80113ad0.f1460->f1A1;
    }

    mem = func_80088f1c(obj, func_80088eec(obj, mem), obj->f1A4, 0);
    func_800661e4(obj, obj->f258);
    g->f18284 = mem;
    obj->f1E8 = 0;
    obj->f1F4 = D_80115284->f12;
    obj->f1F6 = D_80115284->f14;
    if (obj->f1AA & 0x4000) {
        obj->f25C = 0x92;
    }
    }

    arg0->f1C += 0x16;
    return 1;
}
