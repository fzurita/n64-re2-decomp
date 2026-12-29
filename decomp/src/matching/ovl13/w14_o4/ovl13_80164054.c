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
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A86];
        s8 f1A86;
        u8 pad1A87[0x21];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
        u8 pad1AB4[0x1BE];
        s16 f1C72;
        u8 pad1C74[0x30];
        s32 f1CA4;
        s32 f1CA8;
        u8 pad1CAC[0x24];
        void *f1CD0;
    } s18000;
} GameState;

typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 pad07[0x23];
    u16 f2A;
    s32 f2C;
    u8 pad30[2];
    u16 f32;
    u8 pad34[0x30];
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad6A[0x176];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[0x38];
    s32 f224;
    s32 f228;
    u8 pad22C[0x88];
    u8 f2B4[4];
    u8 pad2B8[3];
    s8 f2BB;
    s8 f2BC;
    u8 pad2BD[3];
    s16 f2C0;
    u8 pad2C2[4];
    u16 f2C6;
} Work;

extern void func_80032dbc(Work *, s32, s32, s32);
extern s32 func_800331b8(void);
extern u32 func_80033604(void);
extern void func_80037780(u32, s32, void *, SVECTOR *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern s32 func_80059e00(s32, s32);
extern s32 func_80065628(void);
extern void func_80077d18(s32, Work *);
extern void func_80089d54(Work *, s32, s32, s32);
extern void ovl13_80165c58(void *, s32, s32);
extern void ovl13_80165c68(Work *, s32);
extern void ovl13_8016608c(s32);
extern void ovl13_801661d8(Work *, s32);
extern void ovl13_80166294(Work *, s32);

extern GameState D_800c76b0;
extern s32 D_800e1130;
extern s32 D_800e9028;

void ovl13_80164054(Work *arg0, s32 arg1, s32 arg2) {
    SVECTOR pos;
    s32 r;

    if (D_800c76b0.s18000.f1C72 <= 0) {
        arg0->f2B4[0] = 0;
    } else {
        arg0->f2B4[0] = 1;
    }

    switch (arg0->f06) {
    case 0:
        if (D_800c76b0.s18000.f1C72 < 0) {
            goto case_5;
        }
        arg0->f1E0 = 0;
        arg0->f1E2 = 0;
        arg0->f1E4 = 0;
        arg0->f64 = 0;
        arg0->f68 = 0;
        if (arg0->f2C6 & 4) {
            ovl13_8016608c(8);
            ovl13_8016608c(0x40);
            ovl13_80165c58(&D_800e1130, 5, 0);
            D_800c76b0.s18000.f1CD0 = arg0;
            D_800c76b0.s18000.f1CA4 = arg0->f224;
            D_800c76b0.s18000.f1CA8 = arg0->f228;
        }
        arg0->f2C = arg0->f2C0;
        func_80032dbc(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x800);
        arg0->f1E8 = 0x05000700;
        arg0->f2B4[1] = 0x64;
        arg0->f1E0 = 0x12C;
        arg0->f2B4[2] = 0;
        arg0->f06 = 1;
    case 1:
        if (arg0->f2C6 & 4) {
            func_80052bd0(6, 0);
            func_80052c6c(4, 0x96, 1);
            pos.vx = arg0->f2A;
            pos.vy = *(u16 *)((u8 *)arg0 + 0x2E) + 0x1F4;
            pos.vz = arg0->f32;
            func_80037780(0x11000, arg0->f66, &D_800e9028, &pos);
            if (!(func_80033604() & 3)) {
                ovl13_801661d8(arg0, 1);
            }
            func_80077d18(2, arg0);
            r = func_80059e00(5, arg0->f2B4[0]);
            if (r == 1) {
                goto case_5;
            }
            if (r == 2) {
                ovl13_8016608c(0x80);
                goto case_5;
            }
        } else {
            if (!(func_80033604() & 7)) {
                ovl13_801661d8(arg0, 1);
            }
        }
        arg0->f2B4[3] = 4;
        arg0->f06 = 2;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0x200);
        {
            s32 n = func_800331b8();
            arg0->f2B4[1]--;
            arg0->f2B4[1] -= n * 3;
        }
        if ((s8)arg0->f2B4[1] < 0) {
            goto case_5;
        }
        {
            u8 *p = arg0->f2B4;
            if ((p[3] = arg0->f2B4[3] - 1) == 0xFF) {
                arg0->f2C0 = 0x96;
                arg0->f2B4[3] = p[2] = (func_80033604() & 7) + 2;
                arg0->f06 = 3;
            }
        }
        break;
    case 3:
        func_80089d54(arg0, arg1, arg2, 0x200);
        {
            s32 n = func_800331b8();
            arg0->f2B4[1]--;
            arg0->f2B4[1] -= n * 3;
        }
        if ((s8)arg0->f2B4[1] < 0) {
            goto case_5;
        }
        arg0->f2C -= arg0->f2C0;
        arg0->f2C0 -= 0xF;
        if (--arg0->f2B4[2] == 0xFF) {
            arg0->f06 = 4;
        }
        break;
    case 4:
        func_80089d54(arg0, arg1, arg2, 0x200);
        {
            s32 n = func_800331b8();
            arg0->f2B4[1]--;
            arg0->f2B4[1] -= n * 3;
        }
        if ((s8)arg0->f2B4[1] < 0) {
            goto case_5;
        }
        arg0->f2C0 += 0xF;
        arg0->f2C += arg0->f2C0;
        if (--arg0->f2B4[3] == 0xFF) {
            arg0->f1E8 = 0x05000700;
            arg0->f06 = 1;
            arg0->f2B4[2] = 7;
        }
        break;
    case 5:
    case_5:
        arg0->f2BC = func_80033604() & 0x7F;
        arg0->f2BB = func_80065628();
        ovl13_80165c68(arg0, 4);
        if (arg0->f2C6 & 4) {
            ovl13_80166294(arg0, 0x15E);
            ovl13_8016608c(0x10);
            D_800c76b0.s18000.f1A86 = 3;
        }
        break;
    }
}
