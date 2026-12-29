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
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
} ScriptOp;

typedef struct {
    u8 pad0[0x1C];
    ScriptOp *f1C;
} ScriptCtx;

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} RECT;

typedef struct {
    s16 f0;
    u8 pad2[0x2A];
} FadeSlot;

extern void func_800274f8(s32, s32, s32, s32);
extern void func_800275c0(s32, s32, s32, RECT *);
extern FadeSlot D_800e9184[];

s32 func_8007241c(ScriptCtx *arg0) {
    RECT rect;
    ScriptOp *op = arg0->f1C;
    s32 id = op->f1;
    s32 a0 = id | (op->f2 << 8);
    s32 a2 = op->f3;
    u16 val = op->f4;
    s16 sval = val;
    FadeSlot *slot;

    rect.w = 0x140;
    rect.x = 0;
    rect.y = 0;
    rect.h = 0xF0;
    func_800274f8(a0, sval, a2, 7);
    func_800275c0(id, 0, 0, &rect);
    slot = &D_800e9184[id];
    if (sval != 0) {
        if (sval <= 0) {
            slot->f0 = val + 0x8000;
        } else {
            slot->f0 = 0;
        }
    }
    arg0->f1C = (ScriptOp *)((u8 *)op + 6);
    return 1;
}
