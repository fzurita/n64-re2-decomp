typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 id;
    u8 num;
    u8 size;
    u8 pad;
} ItemSlot;

typedef struct {
    u8 pad0[0x1825C];
    u16 f1825C;
    u8 pad1825E[0xA];
    s32 f18268;
    u8 pad1826C[0x17D0];
    s32 f19A3C;
    u8 pad19A40[0x7A48];
    u8 f21488;
    u8 pad21489[0x38F];
    ItemSlot items[12];
} Sys8E278;

typedef struct {
    u8 pad0[0xD00C];
    u8 fD00C;
} Fe8E278;

typedef struct {
    u8 pad0[2];
    s8 f02;
    s8 f03;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 f0B;
    u8 f0C;
    u8 f0D;
    u8 pad0E[8];
    s8 f16;
    u8 pad17[5];
    u8 f1C;
    u8 f1D;
    u8 f1E;
    u8 f1F;
    u8 f20;
    u8 f21;
    u8 f22;
    u8 f23;
    u8 pad24[2];
    u8 f26;
    u8 f27;
} Menu8E278;

typedef struct {
    u8 max;
    u8 pad[7];
} ItemInfo8E278;

extern void func_80004cfc(s32, s32, s32, void *);
extern void func_8004ac04(s32, s32, s32, s32);
extern void func_80077adc(s32, s32);
extern void func_8008c25c(s32, s32, s32, s32);
extern void func_8008c314(s32, s32, s32, s32);
extern void func_8008c33c(s32, s32);
extern u8 func_8008c414(void);
extern s32 func_8008c4b8(s32);
extern void func_8008c970(s32, s32);
extern void func_8008cb48(s32, s32);
extern void func_8008cc1c(s32);
extern void func_8008d160(s32);
extern void func_800965e4(s32);

extern s32 D_800b9f60;
extern s32 D_800c52dc;
extern Sys8E278 D_800c76b0;
extern Fe8E278 D_800fe288;
extern Menu8E278 D_8012bf98;
extern ItemInfo8E278 D_8012ffa8[];

void func_8008e278(void) {
    Menu8E278 *m = &D_8012bf98;
    Sys8E278 *sys = &D_800c76b0;
    u32 id_c = sys->items[m->f0C].id;
    u32 id_d = sys->items[m->f0D].id;
    u32 sum = sys->items[m->f0C].num + sys->items[m->f0D].num;
    s32 prev;
    u8 tmp;

    m->f16 = 0;
    switch (m->f04) {
    case 0:
        prev = m->f0D;
        if (D_800c76b0.f19A3C < 0) {
            if ((sys->f1825C & 0x2000) && (m->f0D < sys->f21488 - 1)) {
                if (sys->items[m->f0D].size == 1) {
                    m->f0D++;
                }
                m->f0D++;
            }
            if (sys->f1825C & 0x8000) {
                if ((m->f0D != 0) && (m->f0D != 10)) {
                    if (sys->items[m->f0D].size == 2) {
                        if (m->f0D == 1) {
                            m->f0D++;
                        } else {
                            m->f0D--;
                        }
                    }
                    m->f0D--;
                }
            }
            if (sys->f1825C & 0x4000) {
                if (m->f0D < sys->f21488 - 2) {
                    m->f0D += 2;
                } else if (m->f0D == 10) {
                    m->f0D = 1;
                }
            }
            if (sys->f1825C & 0x1000) {
                if (m->f0D != 10) {
                    if (m->f0D >= 2) {
                        m->f0D -= 2;
                    } else {
                        m->f0D = 10;
                    }
                }
            }
            if (prev != m->f0D) {
                func_80077adc(0x04040000, 0);
            }
        }
        if (sys->f18268 & 0x1000) {
            m->f04 = func_8008c414();
            if (m->f04 != 0) {
                func_80077adc(0x04060000, 0);
            } else {
                func_80077adc(0x04070000, 0);
            }
        } else if (sys->f18268 & 0x2000) {
            func_80077adc(0x04050000, 0);
            m->f02 = 1;
            m->f03 = 0;
            m->f04 = 0;
        }
        func_800965e4(sys->items[m->f0D].size);
        func_8008c25c(0x10, 0xAF, 2, sys->items[m->f0D].id);
        break;
    case 1:
        if (m->f05++ < 10) {
            m->f1E += m->f1C;
            m->f1F += m->f1D;
            m->f22 += m->f20;
            m->f23 += m->f21;
            func_800965e4(sys->items[m->f0D].size);
            break;
        }
        if (m->f06 != 0) {
            m->f0C = m->f0D;
        }
        m->f23 = 0;
        m->f22 = 0;
        m->f1F = 0;
        m->f1E = 0;
        m->f21 = 0;
        m->f20 = 0;
        m->f1D = 0;
        m->f1C = 0;
        m->f05 = 0;
        m->f06 = 0;
        m->f04++;
        break;
    case 2:
        m->f05++;
        if (m->f05 >= 4) {
            s32 idx = func_8008c4b8(0);
            if ((u32)idx < 9) {
                if (idx < sys->f21488 - func_8008c4b8(1)) {
                    s32 next = idx + 1;
                    s32 t = (next / 2) + 1;
                    s32 slot = t + idx;
                    func_8008cb48(slot, (idx / 2) + idx);
                    sys->items[idx].id = sys->items[next].id;
                    sys->items[idx].num = sys->items[next].num;
                    sys->items[idx].size = sys->items[next].size;
                    m->f05 = 0;
                    if (m->f08 == next) {
                        m->f08 = idx;
                    }
                    func_8008cc1c(slot);
                    func_8008c314(next, 0, 0, 0);
                    goto check_f06;
                }
            }
            goto done_case2;
        }
    check_f06:
        if (m->f06 != 0) {
        done_case2:
            m->f02 = 4;
            m->f06 = 0;
            m->f05 = 0;
            m->f04 = 0;
            m->f03 = 0;
        }
        break;
    case 3:
        m->f05++;
        if (m->f05 == 1) {
            func_8004ac04(0xAF0010, 0xE400, 2, 0);
            break;
        }
        if (!(D_800fe288.fD00C & 0x80)) {
            m->f05 = 0;
            m->f04 = 0;
            m->f03 = 0;
            m->f02 = 0;
        }
        break;
    case 4:
        func_80004cfc(0x14D6, D_800c52dc + 0x44800, 0, &D_800b9f60);
        func_8008c970((m->f0C / 2) + m->f0C, D_800c52dc + 0x44800 + (m->f27 * 0x4B0));
        sys->items[m->f0C].id = m->f26;
        sys->items[m->f0C].num = D_8012ffa8[m->f26].max;
        if (m->f0C == m->f08) {
            m->f0A = m->f26;
        }
        if (m->f0D == m->f08) {
            m->f08 = m->f0C;
            m->f0A = m->f26;
        }
        func_8008c314(m->f0D, 0, 0, 0);
        func_8008cc1c((m->f0D / 2) + m->f0D);
        m->f04 = 1;
        m->f06 = 0;
        m->f05 = 0;
        func_8008d160(0);
        break;
    case 5:
        if (sys->items[m->f0C].num == D_8012ffa8[id_c].max && sys->items[m->f0C].id < 0x14) {
            m->f04 = 3;
            m->f05 = 0;
            break;
        }
        if (sys->items[m->f0C].id == 0xF && sys->items[m->f0C].num == 0xFF) {
            m->f04 = 3;
            m->f05 = 0;
            break;
        }
        if (D_8012ffa8[id_c].max >= sum) {
            func_8008c33c(m->f0C, sum);
            func_8008c314(m->f0D, 0, 0, 0);
            func_8008cc1c((m->f0D / 2) + m->f0D);
        } else {
            func_8008c33c(m->f0C, D_8012ffa8[id_c].max);
            sys->items[m->f0D].num = sum - D_8012ffa8[id_c].max;
        }
        m->f04 = 1;
        m->f06 = 0;
        m->f05 = 0;
        func_8008d160(0);
        break;
    case 6:
        if (sys->items[m->f0D].num == D_8012ffa8[id_d].max && sys->items[m->f0D].id < 0x14) {
            m->f04 = 3;
            m->f05 = 0;
            break;
        }
        if (sys->items[m->f0D].id == 0xF && sys->items[m->f0D].num == 0xFF) {
            m->f04 = 3;
            m->f05 = 0;
            break;
        }
        if (D_8012ffa8[id_d].max >= sum) {
            func_8008c33c(m->f0D, sum);
            func_8008c314(m->f0C, 0, 0, 0);
            func_8008cc1c((m->f0C / 2) + m->f0C);
        } else {
            func_8008c33c(m->f0D, D_8012ffa8[id_d].max);
            sys->items[m->f0C].num = sum - D_8012ffa8[id_d].max;
        }
        m->f04 = 1;
        m->f05 = 0;
        m->f06 = 1;
        func_8008d160(1);
        break;
    case 7:
        func_80004cfc(0x14D6, D_800c52dc + 0x44800, 0, &D_800b9f60);
        tmp = sys->items[m->f0C].id;
        sys->items[m->f0C].id = sys->items[m->f0D].id - 0xF;
        if (m->f08 == m->f0C) {
            m->f0A = sys->items[m->f0C].id;
        }
        sys->items[m->f0D].id = tmp + 0xF;
        tmp = sys->items[m->f0C].num;
        sys->items[m->f0C].num = sys->items[m->f0D].num;
        sys->items[m->f0D].num = tmp;
        if (sys->items[m->f0D].num != 0) {
            func_8008c970((m->f0D / 2) + m->f0D, D_800c52dc + 0x44800 + (m->f27 * 0x4B0));
        } else {
            func_8008c314(m->f0D, 0, 0, 0);
            func_8008cc1c((m->f0D / 2) + m->f0D);
        }
        m->f04 = 1;
        m->f06 = 0;
        m->f05 = 0;
        func_8008d160(0);
        break;
    case 8:
        func_80004cfc(0x14D6, D_800c52dc + 0x44800, 0, &D_800b9f60);
        func_8008c970((m->f0C / 2) + m->f0C, D_800c52dc + 0x44800 + (m->f27 * 0x4B0));
        tmp = sys->items[m->f0D].id;
        sys->items[m->f0D].id = sys->items[m->f0C].id - 0xF;
        if (m->f08 == m->f0D) {
            m->f0A = sys->items[m->f0D].id;
        }
        sys->items[m->f0C].id = tmp + 0xF;
        tmp = sys->items[m->f0C].num;
        sys->items[m->f0C].num = sys->items[m->f0D].num;
        sys->items[m->f0D].num = tmp;
        if (sys->items[m->f0C].num != 0) {
            func_8008c970((m->f0C / 2) + m->f0C, D_800c52dc + 0x44800 + (m->f27 * 0x4B0));
        } else {
            func_8008c314(m->f0C, 0, 0, 0);
            func_8008cc1c((m->f0C / 2) + m->f0C);
        }
        m->f04 = 1;
        m->f06 = 0;
        m->f05 = 0;
        func_8008d160(1);
        break;
    case 9:
        func_80004cfc(0x14D6, D_800c52dc + 0x44800, 0, &D_800b9f60);
        if (sys->items[m->f0D].id == 0x24) {
            tmp = 0x19;
        }
        if (sys->items[m->f0D].id == 0x25) {
            tmp = 0x1A;
        }
        if (sys->items[m->f0C].num < 7) {
            sys->items[m->f0C].id = tmp;
            func_8008c970((m->f0C / 2) + m->f0C, D_800c52dc + 0x44800 + (m->f27 * 0x4B0));
            func_8008c314(m->f0D, 0, 0, 0);
            func_8008cc1c((m->f0D / 2) + m->f0D);
        } else {
            sys->items[m->f0C].num -= 6;
            sys->items[m->f0D].id = tmp;
            sys->items[m->f0D].num = 6;
            func_8008c970((m->f0D / 2) + m->f0D, D_800c52dc + 0x44800 + (m->f27 * 0x4B0));
        }
        func_8008d160(0);
        m->f04 = 1;
        m->f06 = 0;
        m->f05 = 0;
        break;
    case 10:
        func_80004cfc(0x14D6, D_800c52dc + 0x44800, 0, &D_800b9f60);
        if (sys->items[m->f0C].id == 0x24) {
            tmp = 0x19;
        }
        if (sys->items[m->f0C].id == 0x25) {
            tmp = 0x1A;
        }
        if (sys->items[m->f0D].num < 7) {
            sys->items[m->f0D].id = tmp;
            func_8008c970((m->f0D / 2) + m->f0D, D_800c52dc + 0x44800 + (m->f27 * 0x4B0));
            func_8008c314(m->f0C, 0, 0, 0);
            func_8008cc1c((m->f0C / 2) + m->f0C);
        } else {
            sys->items[m->f0D].num -= 6;
            sys->items[m->f0C].id = tmp;
            sys->items[m->f0C].num = 6;
            func_8008c970((m->f0C / 2) + m->f0C, D_800c52dc + 0x44800 + (m->f27 * 0x4B0));
        }
        func_8008d160(0);
        m->f04 = 1;
        m->f06 = 0;
        m->f05 = 0;
        break;
    case 11:
        if (m->f05 == 0) {
            func_8004ac04(0xAF0010, 0xE400, 0xB, 0);
            m->f05++;
        } else if (!(D_800fe288.fD00C & 0x80)) {
            if (!(D_800fe288.fD00C & 1)) {
                m->f04 = 4;
            } else {
                m->f06 = 0;
                m->f05 = 0;
                m->f04 = 0;
            }
        }
        func_800965e4(sys->items[m->f0D].size);
        break;
    }
}
