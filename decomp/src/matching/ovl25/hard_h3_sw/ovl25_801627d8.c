typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad00[0x4C];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x178 - 0x58];
} Part178;

typedef struct {
    u8 f00, f01, f02, f03, f04, f05, f06;
} Entry7;

typedef struct {
    u8 pad00[4];
    union { s32 w; struct { u8 b0, b1, b2, b3; } b; } f04;
    u8 pad08[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x3C];
    union { s32 w; struct { u8 b0, b1, b2, b3; } b; } f1E8;
    u8 pad1EC[0xA];
    s16 f1F6;
    u8 pad1F8[0x2C];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    Part178 *f234;
} Work;

typedef struct {
    s32 f00;
    u8 pad04[0x19A74];
    s16 f19A78;
    u8 pad19A7A[0xC];
    s8 f19A86;
    u8 pad19A87[0x21];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x19CA4 - 0x19AB4];
    s32 f19CA4;
    s32 f19CA8;
    u8 pad19CAC[0x24];
    Work *f19CD0;
} GState;

extern s32 func_800331b8(void);
extern u32 func_80033604(void);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern s32 func_80052d10(s32, s32, s32, s32);
extern void func_80077d18(s32, Work *);
extern void func_80089d54(Work *, s32, s32, s32);
extern GState D_800c76b0;
extern s32 D_800e1134;
extern Entry7 ovl25_D_80163020[];

s32 ovl25_801627d8(Work *arg0, s32 arg1, s32 arg2) {
    Part178 *p;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f04.b.b2 = 1;
        arg0->f1E8.w = 0x05000F00;
        p = &arg0->f234[ovl25_D_80163020[arg0->f1AA & 1].f02];
        D_800c76b0.f19AA8 = p->f4C;
        D_800c76b0.f19AB0 = p->f54;
        D_800c76b0.f19CD0 = arg0;
        D_800c76b0.f19CA4 = arg0->f224;
        D_800e1134 = 0x05000000;
        D_800c76b0.f19CA8 = arg0->f228;
        func_80052bd0(4, 0);
        {
            u32 tmp = ((u32)&D_800c76b0 + 0x18000) + (((u32)arg0 << 2) & 1U);
            if (((u32)arg0 << 1) & 1U) {
                *(s32 *)(tmp + 0x1AA8) = 0;
            }
        }
        func_80052c6c(4, 0xFA, 0);
        { s32 ret = func_80052d10(0x64, 0x32, 0x96, 0); arg0->f1F6 = 0x96; return ret; }
    case 1:
        if (arg0->f1E8.b.b1 == 0) {
            func_80052bd0(2, 0);
            func_80052c6c(1, 0xB4, 0);
            func_80052c6c(2, 0xFA, 1);
            func_80077d18((func_80033604() & 1) ? 5 : 7, arg0);
        }
        func_80089d54(arg0, arg1, arg2, 0x100);
        { s32 d = func_800331b8() * 2 + 1; arg0->f1F6 -= d; }
        if (arg0->f1F6 < 0) {
            arg0->f04.b.b2 = 2;
            D_800c76b0.f19A86 = 2;
        }
        break;
    case 2:
        D_800c76b0.f19A78 = 0x78;
        arg0->f04.w = 0x01050000;
        break;
    }
}
