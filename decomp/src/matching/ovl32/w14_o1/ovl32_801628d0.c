typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 b[4][4];
} Table4x4;

extern void func_80032b5c(void *, s32);
extern s32 func_800334c8();
extern u32 func_80033604(void);
extern void func_80077d18();
extern s32 func_80089d54();
extern void ovl32_8016676c(s32);
extern void ovl32_801667c0(s32, s32);
extern const Table4x4 ovl32_D_80166e20;

void ovl32_801628d0(u8 *arg0, s32 arg1, s32 arg2) {
    Table4x4 sp10 = ovl32_D_80166e20;

    *(u16 *)(arg0 + 0x2C2) |= 2;
    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(s32 *)(arg0 + 0x1E8) = 0x05001F00;
        *(u8 *)(arg0 + 6) = 1;
        ovl32_8016676c(0xB01);
        func_80077d18(0xA, arg0);
        {
            u32 r = func_80033604();
            *(s8 *)(arg0 + 0x207) = ((s32)(r & 0xFF) >> (func_80033604() & 3)) & 3;
        }
    case 1:
        if (*(u8 *)(arg0 + 0x1E9) == 0) {
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][0], 0xB01);
        }
        if (*(u8 *)(arg0 + 0x1E9) == 7) {
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][1], 0xB01);
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0xA) {
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][2], 0xB01);
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0xF) {
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][3], 0xB01);
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0x37) {
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][0], 0x70B01);
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][2], 0x70B01);
            func_80077d18(9, arg0);
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0x3D) {
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][1], 0x70B01);
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][3], 0x70B01);
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0x5A) {
            func_80077d18(0xB, arg0);
        }
        func_800334c8(arg0, arg1, arg2, 0);
        *(s16 *)(arg0 + 0x1E0) += *(s16 *)(arg0 + 0x1E0) >> 1;
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x80);
        if (*(s32 *)(arg0 + 0x28) < 0x2EE0) {
            func_80032b5c(arg0, 0);
        }
        break;
    case 2:
        *(s32 *)(arg0 + 0x1E8) = 0x02001F00;
        *(u8 *)(arg0 + 6) = 3;
        func_80077d18(0xA, arg0);
    case 3:
        func_80089d54(arg0, arg1, arg2, 0x80);
        if (*(u8 *)(arg0 + 0x1E9) == 0x55) {
            *(s32 *)(arg0 + 4) = 0x01000000;
            *(u16 *)(arg0 + 0x2C2) &= 0xFFFD;
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0x19) {
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][0], 0x90B01);
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][2], 0x90B01);
            func_80077d18(9, arg0);
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0xF) {
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][1], 0x90B01);
            ovl32_801667c0(sp10.b[*(s8 *)(arg0 + 0x207)][3], 0x90B01);
        }
        break;
    }
}
