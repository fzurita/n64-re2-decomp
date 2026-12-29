typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[4];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x1BC];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x10];
    s8 f206;
    u8 f207;
    u8 pad208[0x84];
    u32 f28C;
    u8 pad290[0x34];
    u8 f2C4;
} Work32;

typedef struct {
    u8 pad0[4];
    s32 f04_32;
} Work32Hdr;

extern s32 func_80033604(void);
extern void func_80077d18(s32, void *);
extern s32 func_80089d54(void *, s32, s32, s32);
extern void ovl32_801667c0(s32, s32);
extern s32 ovl32_D_80166fb8[][2];

void ovl32_8016255c(Work32 *arg0, s32 arg1, s32 arg2) {
    u8 buf[4];
    s32 i;
    s32 n;
    u8 cnt;

    switch (arg0->f06) {
    case 0:
        arg0->f1E8 = 0x1F00;
        arg0->f06 = 1;
        arg0->f1F4 = (func_80033604() & 0x1F) + 0x78;
        arg0->f207 = 0;
        if (arg0->f28 < 0x1F40 || arg0->f28C >= 0x2AF9U) {
            for (n = 4, i = 0, cnt = 0; n != 0; n--, i++) {
                if (!((arg0->f2C4 >> i) & 1) && !((arg0->f2C4 >> (i + 4)) & 1)) {
                    buf[cnt] = i;
                    cnt++;
                }
            }
            if (cnt == 4) {
                ((Work32Hdr *)arg0)->f04_32 = 0x01010000;
                return;
            }
            arg0->f207 = 1;
            arg0->f1F4 = 0xA;
        }
        arg0->f206 = ((func_80033604() & 0xFF) >> (func_80033604() & 3)) & 7;
        if (arg0->f28C < 0x1B58U) {
            arg0->f206 = 0;
        }
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0 && (func_80033604() & 3)) {
            func_80077d18(9, arg0);
        }
        if (!(arg0->f1F4 & 0xF)) {
            if (!(arg0->f207 & 1)) {
                for (n = 4, i = 0, cnt = 0; n != 0; n--, i++) {
                    if (!((arg0->f2C4 >> i) & 1) && !((arg0->f2C4 >> (i + 4)) & 1)) {
                        buf[cnt] = i;
                        cnt++;
                    }
                }
                if (cnt != 0) {
                    if (arg0->f28C < 0x1B58U) {
                        arg0->f206 = 0;
                    }
                    ovl32_801667c0(
                        buf[(func_80033604() & 0xFF) % (u32)cnt],
                        ovl32_D_80166fb8[arg0->f206][((func_80033604() & 0xFF) >> (func_80033604() & 3)) & 1]
                    );
                }
            }
        }
        if (arg0->f1F4 == 0 || --arg0->f1F4 == 0) {
            arg0->f207 |= 1;
            for (n = 4, i = 0, cnt = 0; n != 0; n--, i++) {
                if (!((arg0->f2C4 >> i) & 1) && ((arg0->f2C4 >> (i + 4)) & 1)) {
                    cnt++;
                }
            }
            if (cnt == 0) {
                ((Work32Hdr *)arg0)->f04_32 = 0x01030000;
                if ((func_80033604() & 3) && arg0->f28 < 0x2710) {
                    ((Work32Hdr *)arg0)->f04_32 = 0x01010000;
                }
                if (arg0->f28C >= 0x2711U) {
                    ((Work32Hdr *)arg0)->f04_32 = 0x01010000;
                }
                if (arg0->f28 >= 0x2329 && !(func_80033604() & 1)) {
                    ((Work32Hdr *)arg0)->f04_32 = 0x01030000;
                }
                if (arg0->f28 < 0x1B58 && !(func_80033604() & 1)) {
                    ((Work32Hdr *)arg0)->f04_32 = 0x01010000;
                }
            }
        }
        break;
    }
}
