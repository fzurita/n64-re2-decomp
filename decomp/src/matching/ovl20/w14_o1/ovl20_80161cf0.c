typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x1828C];
    u8 **f1828C;
    u8 pad18290[0x17D0];
    s32 f19A60;
} GlobalC76B0;

typedef struct {
    u8 pad0[8];
    u8 f08[0x44];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 f58[2];
    s16 f5A;
    u8 pad5C[0xC4];
    u8 *f120;
    u8 pad124[0x54];
} Part178;

extern u32 func_80033604(void);
extern void func_80033648();
extern void func_800349d0();
extern void func_80040e58();
extern void func_8004d3a0();
extern void func_8004da40();
extern void func_8004dcb8();
extern void func_800653d0();
extern void func_80066288();
extern void func_80066554();
extern void ovl20_80165584();
extern void ovl20_80166220();
extern void ovl20_80167b18();
extern GlobalC76B0 D_800c76b0;
extern u8 D_800e1130[];
extern u8 D_800e1158[];
extern u8 *D_800e13e8[];
extern void (*ovl20_D_80167f60[])(u8 *, s32, s32);
extern s8 ovl20_D_80167f80[];
extern s8 ovl20_D_80167fca;
extern s8 ovl20_D_80167fcb;

void ovl20_80161cf0(u8 *arg0) {
    s32 pad[2];
    s16 sp18;
    Part178 *part;
    u8 **p;

    func_800653d0(arg0, D_800e1158, 0, 0);
    if (D_800c76b0.f19A60 & 0x20000000) {
        return;
    }
    if (*(u8 *)(arg0 + 0x26F) & 0x7F) {
        *(u8 *)(arg0 + 0x26F) -= 1;
    }
    if (*(u8 *)(arg0 + 0x2BE) & 0x7F) {
        *(u8 *)(arg0 + 0x2BE) -= 1;
    }
    ovl20_D_80167f60[*(u8 *)(arg0 + 4)](arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218));
    if (*(u16 *)(arg0 + 0x2B4) != 0) {
        *(u16 *)(arg0 + 0x2B4) -= 1;
    }
    if (*(u8 *)(arg0 + 0x2B9) != 0) {
        *(u8 *)(arg0 + 0x2B9) -= 1;
    }
    if (*(u8 *)(arg0 + 0x2C4) != 0) {
        *(u8 *)(arg0 + 0x2C4) -= 1;
    }
    if (**(s32 **)(arg0 + 0x214) & 0x08000000) {
        ovl20_D_80167fca = 3 - ((func_80033604() & 0xFF) % 6);
        ovl20_D_80167fcb = 7 - ((func_80033604() & 0xFF) % 14);
    }
    ovl20_80167b18(arg0, *(u8 **)(arg0 + 0x234) + 0x178);
    if (*(u16 *)(arg0 + 0x2BA) & 0x100) {
        s16 saved;
        part = (Part178 *)(*(u8 **)(arg0 + 0x234) + 0x178);
        saved = *(s16 *)(part->f120 + 0xC);
        *(s16 *)(part->f120 + 0xC) = saved - ovl20_D_80167f80[*(u8 *)(arg0 + 0x2BD)] * 5;
        *(u8 *)(arg0 + 0x2BD) = (*(u8 *)(arg0 + 0x2BD) + 1) & 0x3F;
        func_80066288(arg0, part);
        func_80066554(arg0, part);
        *(s16 *)(part->f120 + 0xC) = saved;
    }
    ovl20_80165584(arg0);
    ovl20_80166220(arg0, *(u8 **)(arg0 + 0x234) + 0xD38);
    *(u8 **)(arg0 + 0x250) = D_800e1130;
    if (!(*(u16 *)(arg0 + 0x2BA) & 0x4000)) {
        Part178 *parts;
        func_800349d0(arg0, *(s16 *)(arg0 + 0x66), &sp18);
        sp18 &= 0xFFF;
        if (sp18 > 0x800) {
            sp18 -= 0xFFF;
        }
        parts = *(Part178 **)(arg0 + 0x234);
        part = &parts[2];
        sp18 /= 3;
        part->f5A += sp18;
        func_80040e58(parts[2].f58, parts[2].f08);
        part->f5A -= sp18;
        part = &parts[3];
        part->f5A += sp18;
        func_80040e58(parts[3].f58, parts[3].f08);
        part->f5A -= sp18;
        part = &parts[4];
        part->f5A += sp18;
        func_80040e58(parts[4].f58, parts[4].f08);
        part->f5A -= sp18;
    }
    func_80033648(arg0);
    func_8004da40(arg0, arg0 + 0x28);
    part = &((Part178 *)*(u8 **)(arg0 + 0x234))[3];
    *(s32 *)(arg0 + 0x140) = part->f4C;
    *(s32 *)(arg0 + 0x148) = part->f54;
    part = &((Part178 *)*(u8 **)(arg0 + 0x234))[18];
    *(s32 *)(arg0 + 0x160) = part->f4C;
    *(s32 *)(arg0 + 0x168) = part->f54;
    *(u8 *)(arg0 + 0xD) = 0xFF;
    for (p = D_800e13e8; p != D_800c76b0.f1828C; p++) {
        if (arg0 != *p && (*(s32 *)(*p) & 1)) {
            func_8004d3a0(*p, arg0);
        }
    }
    func_8004dcb8(arg0, 0x400);
}
