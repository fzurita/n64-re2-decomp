typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef union {
    s32 w;
    u8 b[4];
} SndEntry;

typedef struct {
    s8 f_0x0;
    s8 f_0x1;
} SndSlot2;

typedef struct {
    s8 f_0x0;
    s8 f_0x1;
    u8 pad_2[2];
    s16 f_0x4;
    s16 f_0x6;
    s16 f_0x8;
    u8 pad_A[8];
    s16 f_0x12;
    f32 f_0x14;
    f32 f_0x18;
    f32 f_0x1C;
    s16 f_0x20;
    u8 pad_22[2];
} SndChan;

extern u8 func_800787dc(s32, s32);
extern s8 D_80119ea8[];
extern SndEntry *D_80119ecc[];
extern SndSlot2 D_80119efc[];
extern SndChan D_80119f2c[];
extern u8 D_8011a28e;

void func_80077adc(u32 arg0, s32 *arg1) {
    u32 bank;
    u32 idx;
    u32 vol;
    SndEntry *ent;
    u32 ch;
    u32 cnt;
    u32 pri;
    u32 flag;
    u32 extra;
    u32 b0 = arg0 >> 24;

    if (D_80119ea8[b0] != -1) {
        bank = b0;
        ent = D_80119ecc[bank];
        idx = (arg0 >> 16) & 0xFF;
        ent += idx;
        vol = arg0 & 0xFF;
        if (ent->w != -1) {
            if (ent->b[0] & 0x80) {
                bank = ent->b[0] & 0x7F;
            }
            ch = ent->b[3] & 0x1F;
            extra = ent->b[2] >> 4;
            cnt = ent->b[3] >> 5;
            flag = ent->b[1] & 0x7F;
            pri = ent->b[2] & 0xF;
            if (!func_800787dc(ch, pri)) {
                SndChan *sc;
                D_80119efc[ch].f_0x0 = pri & 7;
                D_80119efc[ch].f_0x1 = ch;
                sc = (SndChan *)((u32)(ch * sizeof(SndChan)) + (u32)D_80119f2c);
                sc->f_0x1 = idx;
                sc->f_0x0 = 1;
                sc->f_0x4 = bank;
                sc->f_0x6 = flag;
                sc->f_0x8 = extra;
                if (arg1 != 0) {
                    sc->f_0x14 = (f32)arg1[0];
                    sc->f_0x18 = (f32)arg1[1];
                    sc->f_0x1C = (f32)arg1[2];
                }
                sc->f_0x12 = vol;
                if (D_8011a28e != 0) {
                    sc->f_0x20 = 1;
                } else {
                    sc->f_0x20 = 0;
                }
                while (cnt != 0) {
                    cnt--;
                    ch++;
                    D_80119efc[ch].f_0x0 = pri & 7;
                    D_80119efc[ch].f_0x1 = ch;
                    D_80119f2c[ch].f_0x1 = idx;
                    D_80119f2c[ch].f_0x0 = 1;
                    extra++;
                    D_80119f2c[ch].f_0x4 = bank;
                    D_80119f2c[ch].f_0x6 = flag;
                    D_80119f2c[ch].f_0x8 = extra;
                    if (D_8011a28e != 0) {
                        D_80119f2c[ch].f_0x20 = 1;
                    } else {
                        D_80119f2c[ch].f_0x20 = 0;
                    }
                    if (arg1 != 0) {
                        D_80119f2c[ch].f_0x14 = (f32)arg1[0];
                        D_80119f2c[ch].f_0x18 = (f32)arg1[1];
                        D_80119f2c[ch].f_0x1C = (f32)arg1[2];
                    }
                    D_80119f2c[ch].f_0x12 = vol;
                }
            }
        }
    }
}
