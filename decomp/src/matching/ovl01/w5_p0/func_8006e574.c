typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef struct { u8 pad[0x1C]; u8 *f1C; } Arg;
extern u32 *D_80115090[];
s32 func_8006e574(Arg *arg0) {
    u8 *p = arg0->f1C;
    s32 b1 = p[1], b2 = p[2], b3 = p[3];
    arg0->f1C = p + 4;
    return (((*(u32 *)((u8 *)D_80115090[b1] + ((b2 >> 5) << 2))) & (0x80000000U >> (b2 & 0x1F))) != 0) ^ (b3 == 0);
}