typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern s32 func_80033604(void);
extern s32 func_80077d18();
extern s32 func_80089d54();
extern void ovl32_801667c0(s32, s32);
extern s32 ovl32_D_80166fb8[][2];

void ovl32_80163438(u8 *arg0, s32 arg1, s32 arg2) {
    u8 arr[4];
    s32 i;
    u8 cnt;

    *(u16 *)(arg0 + 0x2C2) |= 2;
    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(s32 *)(arg0 + 0x1E8) = 0x02001F00;
        *(u8 *)(arg0 + 6) = 1;
        *(u16 *)(arg0 + 0x1F4) = 0;
        *(s8 *)(arg0 + 0x206) = 0;
        func_80077d18(0xB, arg0);
        *(u16 *)(arg0 + 0x1F6) = 0;
        *(s8 *)(arg0 + 0x207) = ((func_80033604() & 0xFF) >> (func_80033604() & 3)) & 7;
    case 1:
        if (*(s8 *)(arg0 + 0x206) == 0) {
            *(s16 *)(arg0 + 0x1F4) += 1;
            if (*(s16 *)(arg0 + 0x1F4) == 0x32) {
                *(s8 *)(arg0 + 0x206) |= 1;
                func_80077d18(0xB, arg0);
            }
        }
        if (*(s8 *)(arg0 + 0x206) == 1) {
            *(s16 *)(arg0 + 0x1F4) -= 1;
            if (*(s16 *)(arg0 + 0x1F4) == 0) {
                *(s8 *)(arg0 + 0x206) = 2;
                func_80077d18(0xA, arg0);
            }
        }
        *(u16 *)(arg0 + 0x1E0) = *(u16 *)(arg0 + 0x1F4);
        if (*(s32 *)(arg0 + 0x28) > 0xFA0) {
            *(s32 *)(arg0 + 0x28) -= *(s16 *)(arg0 + 0x1F4);
        }
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            *(s32 *)(arg0 + 4) = 0x01000000;
            *(u16 *)(arg0 + 0x2C2) &= 0xFFFD;
        }
        if (!(*(u16 *)(arg0 + 0x1F6) & 0x1F)) {
            s32 n = 4;
            cnt = i = 0;
            do {
                u8 v = *(u8 *)(arg0 + 0x2C4);
                if (!((v >> i) & 1) && !((v >> (i + 4)) & 1)) {
                    arr[cnt] = i;
                    cnt++;
                }
                i++;
            } while (--n != 0);
            if (cnt != 0) {
                if (*(u32 *)(arg0 + 0x28C) < 0x1B58U) {
                    *(s8 *)(arg0 + 0x207) = 0;
                }
                ovl32_801667c0(
                    arr[(u32)(func_80033604() & 0xFF) % cnt],
                    ovl32_D_80166fb8[*(s8 *)(arg0 + 0x207)][((func_80033604() & 0xFF) >> (func_80033604() & 3)) & 1]
                );
            }
        }
        *(u16 *)(arg0 + 0x1F6) += 1;
        break;
    }
}
