typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern u16 D_80115120;

void *func_800704e0(u8 *arg0, s32 arg1) {
    switch (arg1) {
    case 1:
        return arg0 + 0x000;
    case 0:
        return arg0 + 0x002;
    case 2:
        D_80115120++;
        return arg0 + 0x004;
    case 3:
        D_80115120++;
        return arg0 + 0x005;
    case 4:
        D_80115120++;
        return arg0 + 0x006;
    case 5:
        D_80115120++;
        return arg0 + 0x007;
    case 6:
        D_80115120++;
        return arg0 + 0x008;
    case 7:
        return arg0 + 0x1AA;
    case 8:
        D_80115120++;
        return arg0 + 0x00A;
    case 9:
        D_80115120++;
        return arg0 + 0x00B;
    case 10:
        return arg0 + 0x010;
    case 11:
        return arg0 + 0x028;
    case 12:
        return arg0 + 0x02C;
    case 13:
        return arg0 + 0x030;
    case 14:
        return arg0 + 0x064;
    case 15:
        return arg0 + 0x066;
    case 16:
        return arg0 + 0x068;
    case 17:
        return arg0 + 0x1A2;
    case 18:
        return arg0 + 0x1F0;
    case 19:
        return arg0 + 0x25E;
    case 20:
        return arg0 + 0x260;
    case 21:
        return arg0 + 0x262;
    case 22:
        return arg0 + 0x268;
    case 23:
        return arg0 + 0x270;
    case 24:
        return arg0 + 0x272;
    case 25:
        return arg0 + 0x274;
    case 26:
        return arg0 + 0x276;
    case 27:
        D_80115120++;
        return arg0 + 0x1E0;
    case 28:
        return arg0 + 0x1E0;
    case 29:
        return arg0 + 0x1E2;
    case 30:
        return arg0 + 0x1E4;
    case 31:
        D_80115120++;
        return arg0 + 0x1EA;
    case 32:
        return arg0 + 0x130;
    case 33:
        return arg0 + 0x134;
    case 34:
        return arg0 + 0x132;
    case 35:
        return arg0 + 0x136;
    case 36:
        return arg0 + 0x13A;
    case 37:
        return arg0 + 0x138;
    case 38:
        return arg0 + 0x27A;
    case 39:
        return arg0 + 0x1B4;
    case 40:
        return arg0 + 0x1B6;
    case 41:
        return arg0 + 0x2B4;
    case 42:
        return arg0 + 0x2B6;
    case 43:
        D_80115120++;
        return arg0 + 0x26F;
    }
}
