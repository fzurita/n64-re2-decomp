typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef struct {
    u8 pad00[4];
    u8 f04;
    u8 pad05[0x23];
    u8 f28[0x3E];
    u16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
    u8 pad21C[0x53];
    u8 f26F;
    u8 pad270[0x44];
    u16 f2B4;
    u16 f2B6;
    u16 f2B8;
    u16 f2BA;
    u16 f2BC;
    u16 f2BE;
    u16 f2C0;
    u16 f2C2;
} Work;
typedef struct { u8 pad[0x19A60]; u32 f19A60; } GState;
extern void func_80033648(Work *);
extern void func_8004da40(Work *, void *);
extern void func_8004dcb8(Work *, s32);
extern void func_800653d0(Work *, void *, s32, s32);
extern GState D_800c76b0;
extern s32 D_800e1158;
extern void (*ovl19_D_801654a0[])(Work *, s32, s32);

void ovl19_80161cf0(Work *arg0) {
    s32 pad[2];
    u16 t3, t0, t1, t2, t4, t5, t6;
    func_800653d0(arg0, &D_800e1158, 0, 0);
    if (!(D_800c76b0.f19A60 & 0x20000000)) {
        if (arg0->f26F & 0x7F) {
            arg0->f26F--;
        }
        { u32 i = arg0->f04; (*(void (**)(Work *, s32, s32))((u32)(i << 2) + (u32)ovl19_D_801654a0))(arg0, arg0->f1A4, arg0->f218); }
        t0 = arg0->f2B6;
        arg0->f2B4 = t0;
        t1 = arg0->f2B8;
        arg0->f2B6 = t1;
        t2 = arg0->f2BA;
        arg0->f2B8 = t2;
        t3 = arg0->f2BC;
        arg0->f2BA = t3;
        t4 = arg0->f2C0;
        arg0->f2BA = t4;
        t5 = arg0->f2C2;
        arg0->f2C0 = t5;
        t6 = arg0->f66;
        arg0->f2C2 = t6;
        func_80033648(arg0);
        func_8004da40(arg0, arg0->f28);
        func_8004dcb8(arg0, 0x400);
        if (((u32)arg0 << 1) & 1U) {
            t3 = arg0->f2BC;
            t0 = arg0->f2B6;
            t1 = arg0->f2B8;
            t2 = arg0->f2BA;
            t4 = arg0->f2C0;
            t5 = arg0->f2C2;
            t6 = arg0->f66;
            arg0->f2BE = t3;
            arg0->f2B4 = t3 + t0;
            arg0->f2B6 = t3 + t0 + t1;
            arg0->f2B8 = t3 + t0 + t1 + t2;
            arg0->f2BA = t3 + t0 + t1 + t2 + t4;
            arg0->f2C0 = t3 + t0 + t1 + t2 + t4 + t5;
            arg0->f2C2 = t3 + t0 + t1 + t2 + t4 + t5 + t6;
        }
    }
}
