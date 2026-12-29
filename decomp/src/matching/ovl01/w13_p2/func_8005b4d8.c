typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad_0[0x8];
    s16 f_0x8;
    s16 f_0xA;
    s16 f_0xC;
    s16 f_0xE;
    s16 f_0x10;
    s16 f_0x12;
} Struct5B4D8;

s32 func_8005b4d8(Struct5B4D8 *arg0, u8 arg1, s32 *arg2, s32 *arg3) {
    s32 i = 0;
    s32 ret;

    while (!(arg1 & 1)) {
        arg1 >>= 1;
        i++;
    }
    switch (i) {
    case 0:
        ret = (arg0->f_0x10 - arg0->f_0x12) / 3;
        *arg2 = arg0->f_0x10 - ret * 2;
        *arg3 = arg0->f_0x12 - ret * 2;
        break;
    case 1:
        ret = (arg0->f_0x10 - arg0->f_0x12) / 3;
        *arg2 = arg0->f_0x10 - ret;
        *arg3 = arg0->f_0x12 - ret;
        break;
    case 2:
        ret = (arg0->f_0x10 - arg0->f_0x12) / 3;
        *arg2 = arg0->f_0x10;
        *arg3 = arg0->f_0x12;
        break;
    case 3:
        ret = (arg0->f_0xC - arg0->f_0xE) / 3;
        *arg2 = arg0->f_0xC;
        *arg3 = arg0->f_0xE;
        break;
    case 4:
        ret = (arg0->f_0x8 - arg0->f_0xA) / 3;
        *arg2 = arg0->f_0x8;
        *arg3 = arg0->f_0xA;
        break;
    case 5:
        ret = (arg0->f_0x8 - arg0->f_0xA) / 3;
        *arg2 = arg0->f_0x8 + ret;
        *arg3 = arg0->f_0xA + ret;
        break;
    case 6:
        ret = (arg0->f_0x8 - arg0->f_0xA) / 3;
        *arg2 = arg0->f_0x8 + ret * 2;
        *arg3 = arg0->f_0xA + ret * 2;
        break;
    }
    return ret;
}
