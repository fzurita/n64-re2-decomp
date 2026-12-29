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
    u8 pad00[6];
    u16 f06;
    u16 f08;
    u16 f0A;
} InitRot;

typedef struct {
    u32 f00;
    u8 pad04[0x4A];
    u16 f4E;
    u8 pad50[2];
    s16 f52;
    u8 pad54[2];
    s16 f56;
    u8 pad58[4];
    s16 f5C;
    u8 pad5E[0xC6];
    s16 f124;
    u8 pad126[0x52];
} Part;

typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 pad07[0x21];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    u16 f64;
    u16 f66;
    s16 f68;
    u8 pad6A[0x17E];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207[0x2D];
    Part *f234;
    u8 pad238[0x4C];
    s32 f284;
    u8 pad288[0x2C];
    u8 f2B4;
    s8 f2B5;
    s16 f2B6;
    u16 f2B8;
    u16 f2BA;
    u8 pad2BC[2];
    s8 f2BE;
} Work;

extern u32 func_80033604(void);
extern void func_8004276c(void *, SVECTOR *, SVECTOR *);
extern void func_80077d18(s32, Work *);
extern void func_80089d54(Work *, s32, s32, s32);
extern void ovl33_80166510(Work *, Part *);
extern void ovl33_80166598(Work *, Part *);

extern InitRot ovl33_D_801671c8[];

void ovl33_80163aa0(Work *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv;
    Part *parts;

    parts = arg0->f234;
    switch (arg0->f06) {
    case 0:
        arg0->f1E8 = 0;
        arg0->f64 = ovl33_D_801671c8[arg0->f2B4].f06;
        arg0->f66 = ovl33_D_801671c8[arg0->f2B4].f08;
        arg0->f68 = ovl33_D_801671c8[arg0->f2B4].f0A;
        arg0->f1F6 = 0x40;
        arg0->f2B5 = 2;
        arg0->f206 = 0;
        arg0->f1F4 = 0;
        arg0->f06 = 1;
        parts->f124 = 0;
        parts->f00 |= 1;
        arg0->f284 = 4;
        func_80077d18(0, arg0);
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x40);
        parts->f124 += arg0->f1F4;
        arg0->f1F4 += 8;
        if (parts->f124 >= 0xC01) {
            arg0->f06 = 2;
            arg0->f1E8 = 0x02001F00;
        }
        arg0->f68 -= arg0->f1F6;
        arg0->f1F6 -= 4;
        break;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0x80);
        parts->f124 += arg0->f1F4;
        arg0->f1F4 += 0x10;
        if (parts->f124 >= 0x1001) {
            parts->f124 = 0x1000;
            arg0->f06 = 3;
            func_80077d18(0xF, arg0);
        }
    case 3:
        arg0->f68 -= arg0->f1F6;
        if (arg0->f06 == 3) {
            arg0->f1F6 -= 4;
        }
        ovl33_80166510(arg0, arg0->f234);
        parts = &arg0->f234[3];
        sv.vx = 0x5DC;
        sv.vy = 0;
        sv.vz = 0;
        func_8004276c((u8 *)parts + 0x38, &sv, &sv);
        sv.vy += parts->f52;
        sv.vz += parts->f56;
        if (sv.vy > 0 && arg0->f206 == 0) {
            arg0->f06 = 4;
        }
        if (sv.vy < -0x1388 && arg0->f206 == 0) {
            arg0->f06 = 4;
        }
        if (sv.vz < -0x6978 && arg0->f206 == 0) {
            arg0->f06 = 4;
        }
        if (sv.vz >= -0x4D57 && arg0->f206 == 0) {
            arg0->f06 = 4;
        }
        break;
    case 4:
        arg0->f1F6 = 0x40;
        arg0->f1F4 = 0x3C;
        arg0->f06 = 5;
        arg0->f206 = 1;
        arg0->f2B5 = 1;
        func_80077d18(2, arg0);
        arg0->f2BE = 7;
    case 5:
        if (--arg0->f1F4 == -1) {
            arg0->f06 = 6;
            arg0->f1E8 = 0x3F00;
            arg0->f1F4 = 8;
            arg0->f2B6 = parts[3].f4E - parts[0].f4E;
            arg0->f2B8 = parts[0].f124;
            arg0->f2BA = parts[0].f4E;
        }
        parts[0].f5C += arg0->f1F6;
        parts[1].f5C -= arg0->f1F6;
        parts[2].f5C -= arg0->f1F6;
        parts[3].f5C -= arg0->f1F6 >> 1;
        arg0->f1F6 -= arg0->f206 * 2;
        if (arg0->f1F6 == 0) {
            arg0->f1F4 = 0;
        }
        ovl33_80166598(arg0, arg0->f234);
        parts = arg0->f234;
        if ((u32)(((arg0->f68 + parts[0].f5C + parts[1].f5C + parts[2].f5C + parts[3].f5C) & 0xFFF) - 0x801) < 0x7FFU) {
            parts[0].f5C -= arg0->f1F6;
            parts[1].f5C += arg0->f1F6;
            parts[2].f5C += arg0->f1F6;
            parts[3].f5C += arg0->f1F6 >> 1;
            ovl33_80166598(arg0, arg0->f234);
            arg0->f1F6 = 0;
            arg0->f206 = 0;
        }
        break;
    case 6:
        arg0->f1F4 = 0;
        break;
    case 7:
        if (arg0->f1F4 < 0xA) {
            parts[0].f5C -= arg0->f1F4 * 2;
            parts[1].f5C += arg0->f1F4 * 2;
            parts[2].f5C += arg0->f1F4 * 2;
            parts[3].f5C += arg0->f1F4;
            ovl33_80166598(arg0, arg0->f234);
        }
        if ((u32)((u16)arg0->f1F4 - 8) < 0xA7U) {
            arg0->f28 += (func_80033604() & 0xF) * (1 - ((arg0->f1F4 & 1) * 2));
            arg0->f2C += (func_80033604() & 0xF) * (1 - ((arg0->f1F4 & 1) * 2));
            arg0->f30 += (func_80033604() & 0xF) * (1 - ((arg0->f1F4 & 1) * 2));
        }
        if (arg0->f1F4 >= 0xA6) {
            parts[0].f5C += 4;
            parts[1].f5C -= 4;
            parts[2].f5C -= 4;
            parts[3].f5C -= 2;
            ovl33_80166598(arg0, arg0->f234);
        }
        if (arg0->f1F4 == 0xB4) {
            arg0->f06 = 8;
        }
        arg0->f1F4++;
        break;
    case 9:
        func_80089d54(arg0, arg1, arg2, 0x40);
        parts->f124 -= arg0->f1F4;
        arg0->f1F4 += 4;
        arg0->f68 += 8;
        if (parts->f124 < 0) {
            parts->f124 = 0;
            arg0->f06 = 0xA;
            func_80077d18(0, arg0);
        }
        break;
    }
}
