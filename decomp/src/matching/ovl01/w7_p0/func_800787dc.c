typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef struct { u8 unk0; u8 unk1; } Entry;
extern Entry D_80119efc[];

s32 func_800787dc(u8 arg0, s32 arg1) {
    u8 val = D_80119efc[arg0].unk0;
    u32 bits = arg1 & 7;
    if (bits < val) {
        return 1;
    }
    if (val == bits && (arg1 & 8)) {
        return 1;
    }
    return 0;
}