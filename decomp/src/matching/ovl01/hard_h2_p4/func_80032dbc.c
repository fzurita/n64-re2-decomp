typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    u8 pad34[0x32];
    u16 f66;
} Obj32;

extern s32 func_80032d14(s32, s32, s32, s32);

void func_80032dbc(Obj32 *arg0, s16 arg1, s16 arg2, s32 arg3) {
    u16 step;
    s32 tgt;
    u16 cur;
    s32 diff;

    step = arg3;
    tgt = func_80032d14(arg0->f2A, arg0->f32, arg1, arg2);
    arg3 <<= 16;
    arg3 >>= 16;
    if (arg3 & 0x8000) {
        step = -arg3;
        tgt = (tgt + 0x800) & 0xFFF;
    }
    cur = arg0->f66;
    diff = (u16)(step + (u16)(tgt - cur)) & 0xFFF;
    if (diff < ((s32)((s16)step) * 2)) {
        arg0->f66 = tgt;
    } else {
        u16 nv = cur - step;
        arg0->f66 = nv;
        if ((u32)diff < 0x801U) {
            arg0->f66 = (u16)(nv + (u16)(step << 1));
        }
    }
}
