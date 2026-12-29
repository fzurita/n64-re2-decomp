typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16; typedef unsigned int u32; typedef int s32;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { u8 f0, f1; u16 f2; u16 f4; u16 f6, f8, fA, fC, fE, f10, f12, f14; } ScriptOp;
typedef struct { u8 pad0[0x1C]; ScriptOp *f1C; } ScriptCtx;
extern void func_800380f0(u32, u32, s32, SVECTOR *, SVECTOR *);
extern s32 func_800717a0(s32, s32);
s32 func_8007154c(ScriptCtx *arg0) {
    SVECTOR v1, v2;
    ScriptOp *op = arg0->f1C;
    s32 f2 = op->f2;
    s32 f4 = (s16)op->f4; s32 res = func_800717a0(f4 >> 8, (s8)f4);
    u32 a0 = (((u32)f2 >> 8) << 24) | ((f2 & 0xFF) << 16) | op->f6;
    v1.vx = op->f8; v1.vy = op->fA; v1.vz = op->fC;
    v2.vx = op->fE; v2.vy = op->f10; v2.vz = op->f12;
    func_800380f0(a0, (op->f14 << 16) | op->f1, res, &v1, &v2);
    arg0->f1C = (ScriptOp *)((u8 *)op + 0x16);
    return 1;
}
