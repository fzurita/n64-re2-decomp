typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16; typedef unsigned int u32; typedef int s32;
typedef struct { u8 f0; u8 f1; s16 f2; u8 f4; u8 f5; } ScriptOp;
typedef struct { u8 pad0[2]; s8 f2; u8 pad3; u8 f4[4]; u8 f8[4]; u8 fC[4][4]; ScriptOp *f1C; u8 *f20[4][4]; u8 *f60[4][4]; u16 fA0[4][4]; } ScriptCtx;
extern s16 D_800e8c78[];
s32 func_8006debc(ScriptCtx *arg0) {
    ScriptOp *op = arg0->f1C;
    s32 idx = arg0->f2;
    s32 off;
    if (D_800e8c78[op->f5] != 0) {
        s8 depth = ++arg0->f8[idx];
        s32 tbl_idx = op->f5;
        off = op->f2;
        op = (ScriptOp *)((u8 *)op + 6);
        arg0->fA0[idx][depth] = D_800e8c78[tbl_idx];
        arg0->f1C = op;
        arg0->f60[idx][depth] = (u8 *)op + off;
        arg0->f20[idx][depth] = (u8 *)op;
        arg0->fC[idx][depth] = arg0->f4[idx];
    } else {
        off = op->f2;
        arg0->f1C = (ScriptOp *)((u8 *)op + off + 6);
    }
    return 1;
}