typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef struct { u8 pad[6]; s16 f6; s32 f8; } Ovl15Tbl;
extern s32 func_80033604();
extern void ovl15_80165e14();
extern Ovl15Tbl ovl15_D_80166134[];
void ovl15_801654d0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 i;
    Ovl15Tbl *tbl;
    u32 off;
    for (i = arg1 - 1; i != -1; i--) {
        u32 idx;
        if (arg5 != 0) idx = (u8)((u32)(func_80033604() & 0xFF) % 24U);
        else idx = func_80033604() & 7;
        do {
            off = idx * 2; off += idx; off <<= 2;
            tbl = (Ovl15Tbl *)((u8 *)ovl15_D_80166134 + off);
        } while (0);
        ovl15_80165e14(arg0, arg2, arg3, arg4, tbl->f6 + ((s8)func_80033604() << 4), tbl->f8, tbl);
    }
    if (((u32)i << 1) & 1U) {
        s32 t;
        off = i;
        t = ovl15_D_80166134[0].f8;
        tbl = (Ovl15Tbl *)((u8 *)ovl15_D_80166134 + off);
        tbl->f8 = t;
    }
}
