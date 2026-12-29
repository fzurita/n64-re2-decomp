typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 f0;
    u8 pad[3];
} Slot8F0A8;

typedef struct {
    u8 pad0[0x21818];
    Slot8F0A8 f21818[32];
} Sys8F0A8;

typedef struct {
    u8 pad0[0xD00C];
    u8 fD00C;
} Fe8F0A8;

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 f04;
    u8 f05;
    u8 pad06[0x6];
    u8 f0C;
    u8 pad0D[0x9];
    s8 f16;
    u8 pad17[0x21];
    u16 f38;
    u16 f3A;
    u8 pad3C[0x4];
    u16 f40;
    u8 pad42[0x6];
    u16 f48;
    u8 pad4A[0x4];
    u16 f4E;
} Menu8F0A8;

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad[6];
} Entry8F0A8;

extern void func_800479c8(s32, void *, s32, s32);
extern void func_8004ac04(s32, s32, s32, s32);
extern void func_80077adc(s32, s32);
extern void func_800824b0(s32);
extern void func_80083758(void *, u32);
extern void func_80096e74(s32);
extern void func_80096f68(s32);
extern void func_800986a4(s32);
extern void func_800988a4(s32);

extern s32 D_800c52dc;
extern Sys8F0A8 D_800c76b0;
extern u16 D_800e1124;
extern s32 D_800e8d78;
extern Fe8F0A8 D_800fe288;
extern Menu8F0A8 D_8012bf98;
extern u16 D_8012f5e0[];
extern s32 D_8012fa38;
extern Entry8F0A8 D_8012ffa8[];

void func_8008f0a8(void) {
    Menu8F0A8 *m = &D_8012bf98;
    s32 item;
    s32 item16;

    item = D_800c76b0.f21818[m->f0C].f0;
    m->f16 = 0;
    item16 = item + 0x10;
    switch (m->f04) {
    case 0:
        func_800479c8(D_800c52dc + 0x44800, &D_8012fa38, D_8012f5e0[item], 1);
        D_800e1124 = 0x817;
        func_800824b0(D_800c52dc + 0x44800);
        func_80096e74(0);
        func_800986a4(0);
        m->f4E = 0x102;
        m->f05 = 0;
        m->f04++;

    case 1:
        m->f38 -= 0xC;

    case 2:
        if (++m->f05 >= 5) {
            m->f05 = 0;
            m->f04++;
        }
        m->f38 += 6;
        m->f3A += 8;
        m->f48 += 8;
        m->f40 -= 6;
        break;

    case 3:
        if (++m->f05 >= 7) {
            m->f05 = 0;
            m->f04++;
        }
        m->f4E -= 0xF;
        break;

    case 4:
        m->f4E -= 0xF;
        m->f38 -= 0xC;

    case 5:
        if (++m->f05 >= 5) {
            m->f05 = 0;
            m->f04++;
        }
        m->f38 += 6;
        m->f3A -= 8;
        break;

    case 6:
        if (++m->f05 >= 9) {
            func_8004ac04(0xAF0010, 0xE400, item16, 0);
            m->f04++;
        }
        break;

    case 7:
        if (!(D_800fe288.fD00C & 0x80)) {
            func_80077adc(0x04050000, 0);
            func_80083758(&D_800e8d78, D_8012ffa8[item].f1);
            m->f04 = 8;
            m->f05 = 0;
        }
        break;

    case 8:
        m->f38 -= 0xC;

    case 9:
        if (++m->f05 >= 5) {
            m->f05 = 0;
            m->f04++;
        }
        m->f38 += 6;
        m->f3A += 8;
        break;

    case 10:
        if (++m->f05 >= 7) {
            m->f05 = 0;
            m->f04++;
        }
        m->f4E += 0xF;
        break;

    case 11:
        m->f4E += 0xF;
        m->f38 -= 0xC;

    case 12:
        if (++m->f05 >= 5) {
            m->f05 = 0;
            m->f04++;
        }
        m->f38 += 6;
        m->f3A -= 8;
        m->f40 += 6;
        break;

    case 13:
        m->f04 = 0;
        m->f03 = 0;
        m->f02 = 0;
        m->f05 = 0;
        break;
    }
    func_800988a4(0);
    func_80096f68(0);
}
