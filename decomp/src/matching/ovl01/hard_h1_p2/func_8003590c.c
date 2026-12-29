typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
extern s32 func_80040a14(s32);
static inline s32 sext16(s32 a) { return (s16)a; }
s16 func_8003590c(s16 arg0, s16 arg1) {
    s32 x = arg0;
    s32 t = (((u32)x & (0x80000000U | (((u32)x << 1) & 1U))) == 0);
    s16 r = (t << 11) | 0x400;
    s32 s0 = -arg1;
    if (s0 != 0) {
        s32 v = func_80040a14((x << 12) / s0);
        r = v;
        if (s0 < 0) {
            r = -sext16(v);
        }
    }
    return r;
}