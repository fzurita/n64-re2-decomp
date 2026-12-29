typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x19A7A];
    u16 f19A7A;
} S_800c76b0;

typedef struct {
    u8 pad0[0x214];
    s32 *f214;
    u8 pad1[0x48];
    s16 f260;
    s16 f262;
    u8 pad2[0xC];
    s16 f270;
} Arg81d1c;

extern void func_80032dbc(Arg81d1c *, s16, s16, s16);
extern s32 func_80032e74(Arg81d1c *, s16, s16, s32);
extern void func_80077f30(s32, u32, Arg81d1c *);
extern void func_80089d54(Arg81d1c *, s32, s32, s32);
extern S_800c76b0 D_800c76b0;

s32 func_80081d1c(Arg81d1c *arg0, s32 arg1, s32 arg2) {
    if (func_80032e74(arg0, arg0->f260, arg0->f262, 0x15E) != 0) {
        s32 flags;
        func_80032dbc(arg0, arg0->f260, arg0->f262, arg0->f270);
        flags = *arg0->f214;
        if (flags & 0x4000) {
            func_80077f30(0, (((u32)(flags & 0x2000) >> 13) * 3) + 4, arg0);
            D_800c76b0.f19A7A |= 2;
        }
        func_80089d54(arg0, arg1, arg2, 0x200);
        return 0;
    }
    return 1;
}
