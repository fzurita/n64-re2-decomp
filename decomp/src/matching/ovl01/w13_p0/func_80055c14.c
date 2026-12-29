typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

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
} G800c76b0;

extern void func_800339dc(void *, s32, s32, s32, void *);
extern void func_8005fa54(Player55C14 *);
extern s32 func_800837ac(void *, s32);
extern void func_80089d54(Player55C14 *, s32, s32, s32);
extern G800c76b0 D_800c76b0;
extern s32 D_800e8cc0;
extern s32 D_800e8ce0;

void func_80055c14(Player55C14 *arg0) {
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
