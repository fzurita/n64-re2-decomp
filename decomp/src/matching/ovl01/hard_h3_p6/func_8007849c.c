typedef float f32;
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 f00;
    u8 f01;
} Pair2;

typedef struct {
    u8 f00;             /* 0x00 */
    u8 f01;             /* 0x01 */
    u8 pad02[2];        /* 0x02 */
    s16 f04;            /* 0x04 */
    u8 pad06[0xC];      /* 0x06 */
    s16 f12;            /* 0x12 */
    u32 f14[3];         /* 0x14..0x1F (offset 0x14 from base = 0xDD - 0xD8 = 5*4 = 0x14!) */
    u16 f20;            /* 0x20 (offset 0x20 from base = 0xE0 - 0xD8 - 9? Wait!) */
    u16 pad22;
} S_7849c;

/* Wait: check strides in m2c_func_8007849c.c:
 * var_s3 starts &D_80119f2c + 0xD8 (step -9*4 = -0x24 = -36 bytes!)
 * var_s6 starts &D_80119f2c + 0xDD (offset +0x14 from var_s3!)
 * var_s2 starts &D_80119f2c + 0xE0 - 9 (offset +0x20 from var_s3 after step!)
 * var_s4 starts &D_80119efc + 0xC (step -2 bytes, 0x30/2 = 24? No, 0xC*4 = 0x30 -> 24 elements! 24 * 36 = 864 = 0x360 = 0xD8 * 4!)
 */
typedef struct {
    s32 f00;            /* 0x00 (*var_s3) */
    u8 f01_pad;         /* 0x04? Wait: var_s2 - 0x1F = +0x01 from var_s3!! */
    u8 pad[3];
} _chk;

typedef struct {
    u8 f00;             /* 0x00: wait *var_s3 is s32? No, var_s3 is s32* -> 0x00..0x03? Wait: var_s2 is +0x20, var_s2 - 0x1F = +0x01! So 0x00 is u8, 0x01 is u8, 0x04 is s16! */
    u8 f01;
    u8 pad02[2];
    s16 f04;
    u8 pad06[0xC];
    s16 f12;
    u8 f14[0xC];
    u16 f20;
    u16 pad22;
} Slot24;

extern void func_800774f4(void);
extern s32 func_800aa940(s32, void *, void *, f32, s32, s32, u16, s32, u8);
extern void func_800b1db8(s32, u8);
extern s32 func_800b2298(u16, s32, s32);
extern s32 func_800b230c(s32);
extern void func_800b2344(s32);
extern void func_800b2528(s32, u8);

extern u8 D_80119e4c[4];
extern u8 D_80119e73;
extern Pair2 D_80119efc[24];
extern Slot24 D_80119f2c[24];
extern u16 *D_8011a294[];
extern s32 D_8011a2b0[];

static inline Slot24 *slot_end(Slot24 *base) { return base + 24; }
static inline Pair2 *pair_end(Pair2 *base) { return base + 24; }
void func_8007849c(void) {
    Slot24 *q = slot_end(D_80119f2c);
    s32 i = 24;

    do {
        u8 ch;
        q--;
        i--;
        ch = D_80119efc[i].f01;
        if (q->f00 != 0) {
            if (D_80119e73 != 0) {
                s16 bank = q->f04;
                u16 *tbl = D_8011a294[bank];
                if (tbl != 0) {
                    u8 idx = q->f01;
                    u16 snd = tbl[idx];
                    if (ch < 16) {
                        if (q->f12 != 0) {
                            D_8011a2b0[ch] = func_800aa940(0, q->f14, q->f14, 40000.0f, 0, 0, snd, 0x7F, (D_80119e73 * 0x1F) / 100);
                        } else {
                            D_8011a2b0[ch] = func_800b2298(snd, 0xFF, 0x3F);
                        }
                        if (q->f04 != 0 && q->f04 != 4) {
                            if (D_8011a2b0[ch] != -1 && q->f20 != 0) {
                                func_800b1db8(D_8011a2b0[ch], D_80119e4c[3]);
                            }
                        }
                        q->f00 = 0;
                    } else if (bank == 2 && idx == 0) {
                        func_800b2528(D_8011a2b0[ch], ((u32)((16 - q->f00) * 0x2FA)) / 100U);
                        q->f00++;
                        if (q->f00 == 16) {
                            q->f00 = 0;
                        }
                        D_80119efc[i].f00 = 0;
                    } else {
                        if (func_800b230c(D_8011a2b0[ch]) != -1) {
                            func_800b2344(D_8011a2b0[ch]);
                        }
                        if (q->f12 != 0) {
                            D_8011a2b0[ch] = func_800aa940(0, q->f14, q->f14, 40000.0f, 0, 0, snd, 0x7F, (D_80119e73 * 0x1F) / 100);
                        } else {
                            D_8011a2b0[ch] = func_800b2298(snd, 0xFF, 0x3F);
                        }
                        if (q->f04 != 0 && q->f04 != 4) {
                            if (D_8011a2b0[ch] != -1 && q->f20 != 0) {
                                func_800b1db8(D_8011a2b0[ch], D_80119e4c[3]);
                            }
                        }
                        q->f00 = 0;
                    }
                }
            } else {
                q->f00 = 0;
            }
        }
        if (&D_80119efc[i] < ((Pair2 *)((u32)D_80119efc | (((u32)D_80119efc << 1) & 1U)) + 22) || func_800b230c(D_8011a2b0[ch]) == -1) {
            D_80119efc[i].f00 = 0;
        }
    } while (i != 0);
    func_800774f4();
}
