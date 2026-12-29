typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef int s32;

typedef struct { u8 pad[7]; u8 f7; } Sub;
typedef struct { u8 pad0[0xC4]; Sub *fc4; u8 pad1[0x1A3 - 0xC8]; u8 f1a3; u8 pad2[0x234 - 0x1A4]; s32 f234; } Obj;
s32 func_80088eec(Obj *arg0, s32 arg1) {
    arg0->f1a3 = arg0->fc4->f7;
    arg0->f234 = arg1;
    return arg1 + arg0->f1a3 * 0x178;
}