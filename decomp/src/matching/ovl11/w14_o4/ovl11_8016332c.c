typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A7A];
        u16 f1A7A;
        u8 pad1A7C[0x2C];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
        u8 pad1AB4[0x23B];
        u8 f1CEF;
    } s18000;
} GameState;

typedef struct {
    u8 pad00[4];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[2];
    u16 f1AA;
    u8 pad1AC[0x3C];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    u8 pad208[0x10];
    s32 f218;
    u8 pad21C[0x44];
    s16 f260;
    s16 f262;
    u8 pad264[0xA];
    s8 f26E;
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x24];
    u8 f2B4;
    u8 pad2B5[1];
    u16 f2B6;
    u8 pad2B8[0x1A];
    u16 f2D2;
    u8 pad2D4[1];
    u8 f2D5;
} Work;

extern void func_80032b5c(Work *, s32);
extern void func_80032dbc(Work *, s32, s32, s32);
extern s32 func_80032e74(Work *, s32, s32, s32);
extern void func_800334c8(Work *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80077d18(s32, Work *);
extern void func_80089d54(Work *, s32, s32, s32);
extern void func_8008aeec(Work *, s32);
extern void ovl11_80162f78(Work *);

extern GameState D_800c76b0;
extern u16 ovl11_D_8016e244[];

void ovl11_8016332c(Work *arg0) {
    s16 rot;

    switch (arg0->f06) {
    case 0:
        arg0->f06 = 1;
        arg0->f1E8.w = (arg0->f2B4 << 0x18) + 0xF00;
        arg0->f207 = (func_80033604() & 0xF) * 2;
        arg0->f1F4 = (func_80033604() & 0xFF) + (ovl11_D_8016e244[arg0->f207] & 0x7FFF);
        arg0->f206 = (func_80033604() & 0x1F) + 0x1E;
        func_800334c8(arg0, arg0->f1A4, arg0->f218, 0);
        arg0->f1E8.b.b1 = func_80033604() & 0x1F;
        func_800334c8(arg0, arg0->f1A4, arg0->f218, 0);
        arg0->f1F6 = ((func_80033604() & 0xFF) >> 3) + 0x64;
    case 1:
        if (--arg0->f1F4 == -1) {
            if (++arg0->f207 >= 0x20) {
                arg0->f207 = 0;
            }
            arg0->f1F4 = (func_80033604() & 0x1F) + (ovl11_D_8016e244[arg0->f207] & 0x7FFF);
            arg0->f66 = (s16)(arg0->f66 - 0x10) + ((s32)(func_80033604() & 1) << 5);
        }
        if (arg0->f28C >= 0x1389U) {
            rot = 8 - ((ovl11_D_8016e244[arg0->f207] >> 0xF) * 0x10);
        } else {
            rot = 8;
        }
        func_80032dbc(arg0, arg0->f260, arg0->f262, rot);
        if (--arg0->f206 == -1) {
            arg0->f206 = (func_80033604() & 0xF) + 0x1E;
            func_80032dbc(arg0, arg0->f260, arg0->f262, 0x10);
            if (arg0->f2D5 == 0) {
                if (!(func_80033604() & 0x1F)) {
                    func_80077d18(0xA, arg0);
                    arg0->f2D5 = 0x96;
                } else if (!(func_80033604() & 0x1F)) {
                    func_80077d18(0xB, arg0);
                    arg0->f2D5 = 0x96;
                }
            }
        }
        if (arg0->f28C < 0xBB8U) {
            func_80032dbc(arg0, arg0->f260, arg0->f262, 0x10);
        }
        func_800334c8(arg0, arg0->f1A4, arg0->f218, 0);
        func_80089d54(arg0, arg0->f1A4, arg0->f218, 0x100);
        if ((arg0->f1AA & 0x80) || (arg0->f2B6 & 0x8000)) {
            if ((u8)(arg0->f1E8.b.b1 % 3) == 2) {
                ovl11_80162f78(arg0);
                func_80032dbc(arg0, arg0->f260, arg0->f262, 8);
                func_8008aeec(arg0, arg0->f218);
            }
        }
        func_80032b5c(arg0, 0);
        if (--arg0->f1F6 == 0) {
            arg0->f1F6 = ((func_80033604() & 0xFF) >> 3) + 0x64;
            if (!(func_80033604() & 3) && arg0->f28C < 0x1388U) {
                *(s32 *)&arg0->f04 = 0x01020000;
            }
        }
        if ((arg0->f1AA & 0x80) || (arg0->f2B6 & 0x1000)) {
            if (!(arg0->f2D2 & 7) && (arg0->f2B6 & 0x800)) {
                u32 r = func_80033604();
                arg0->f66 = (s16)(arg0->f66 + 0x40) - ((((s32)(r & 0xFF) >> (func_80033604() & 3)) & 1) << 7);
                if (--arg0->f1F2 < 0) {
                    *(s32 *)&arg0->f04 = 0x030A0000;
                    if (arg0->f2B6 & 0x1000) {
                        *(s32 *)&arg0->f04 = 0x030B0000;
                    }
                    arg0->f26E = 4;
                    arg0->f26F |= 0x80;
                    arg0->f2B6 |= 0x2000;
                    return;
                }
            }
            if (arg0->f2B6 & 0x1000) {
                arg0->f66 -= ((func_80033604() & 0xFF) >> 1) - 0x40;
            }
        }
        if (arg0->f28C < 0x7D0U) {
            if (func_80032e74(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x200) == 0 &&
                !(D_800c76b0.s18000.f1CEF & 0x80)) {
                *(s32 *)&arg0->f04 = 0x01020000;
            }
        }
        if ((D_800c76b0.s18000.f1A7A & 4) && arg0->f28C < 0x9C4U) {
            if (func_80032e74(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x52C) == 0) {
                *(s32 *)&arg0->f04 = 0x01020000;
            }
        }
        break;
    }
}
