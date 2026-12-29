typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s8 f0;
    s8 f1;
    u8 pad2[0x16];
    s16 f18;
    u8 pad1A[2];
    u8 f1C;
    u8 pad1D;
    u8 f1E;
    u8 pad1F[0x4D];
    s32 f6C;
    u8 pad70[0xC];
} Ent38e98;

extern Ent38e98 D_800ebda8[];

s32 func_80038e98(u8 arg0, u8 arg1, s32 arg2) {
    u32 i;

    if (arg2 != 0) {
        for (i = 0; i < 96; i++) {
            if (D_800ebda8[i].f1C == arg0 && D_800ebda8[i].f1E == arg1 && D_800ebda8[i].f6C == arg2) {
                D_800ebda8[i].f1 = 0;
                D_800ebda8[i].f0 = 0;
                D_800ebda8[i].f18 = 0;
            }
        }
    } else {
        for (i = 0; i < 96; i++) {
            if (D_800ebda8[i].f1C == arg0 && D_800ebda8[i].f1E == arg1) {
                D_800ebda8[i].f1 = 0;
                D_800ebda8[i].f0 = 0;
                D_800ebda8[i].f18 = 0;
            }
        }
    }
    return 0;
}
