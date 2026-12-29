typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u32 ctrl;
    u32 width;
    u32 burst;
    u32 vSync;
    u32 hSync;
    u32 leap;
    u32 hStart;
    u32 xScale;
    u32 vCurrent;
} OSViCommonRegs;

typedef struct {
    u32 origin;
    u32 yScale;
    u32 vStart;
    u32 vBurst;
    u32 vIntr;
} OSViFieldRegs;

typedef struct {
    u8 type;
    OSViCommonRegs comRegs;
    OSViFieldRegs fldRegs[2];
} OSViMode;

extern s32 D_80000300;
extern OSViMode D_80012af0[];
extern u8 D_80112800[];
extern OSViMode D_801129c8;
extern s32 D_801137d8;
extern s32 D_801137dc;
extern s32 D_801137e0;
extern s32 D_801137e4;
extern s32 D_801137e8;
extern s32 D_801137ec;

void func_8006cdf0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11) {
    OSViMode mode;
    s32 off;
    u8 *tbl;
    u32 h0, h1, v0, v1;
    s32 yScale;

    D_801137e0 = arg2;
    D_801137e8 = arg3;
    D_801137d8 = (arg0 - arg2) - arg3;
    D_801137e4 = arg4;
    D_801137ec = arg5;
    D_801137dc = (arg1 - arg4) - arg5;

    tbl = D_80112800;
    off = arg11 * 4 + arg10 * 8;
    if (arg1 > 240) {
        off += 16;
    }
    {
        s32 off2 = (D_80000300 != 2) ? (off + 32) : off;
        s32 idx = *(s32 *)(tbl + off2);
        mode = D_80012af0[idx];
    }

    mode.comRegs.width = D_801137d8;
    mode.fldRegs[0].origin = D_801137d8 * 2 - 8;
    if (arg1 > 240) {
        mode.fldRegs[1].origin = D_801137d8 * 4 - 8;
    } else {
        mode.fldRegs[1].origin = D_801137d8 * 2 - 8;
    }

    h0 = (u32)(D_801137e0 * 640) / (u32)arg0;
    h1 = (u32)(D_801137e8 * 640) / (u32)arg0;
    v0 = (u32)(D_801137e4 * 480) / (u32)arg1;
    v1 = (u32)(D_801137ec * 480) / (u32)arg1;

    mode.comRegs.xScale = (arg0 << 10) / 640;
    yScale = (arg1 << 10) / 240;
    mode.fldRegs[0].yScale = yScale;
    mode.fldRegs[1].yScale = yScale;
    mode.comRegs.hStart = ((arg6 + h0) << 16) | (arg7 - h1);
    mode.fldRegs[0].vStart = ((arg8 + v0) << 16) | (arg9 - v1);
    v0 += 2;
    v1 -= 2;
    mode.fldRegs[1].vStart = ((arg8 + v0) << 16) | (arg9 - v1);

    D_801129c8 = mode;
}
