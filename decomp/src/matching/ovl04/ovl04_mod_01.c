/* Merged Pure-C TU: ovl04/ovl04_mod_01 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 stick_x;
    u8 stick_y;
    u16 buttons;
} PadSample;
typedef struct {
    u32 capacity;
    PadSample *buf;
    u32 head;
    u32 tail;
} PadRing;
typedef struct {
    PadRing *ring;
} PadHandle;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A3C];
        u32 f1A3C;
    } s18000;
} GameState;
typedef struct {
    u8 name[16];
    u8 ext[4];
    u8 pad[2];
} PfsEntry;
typedef struct {
    PfsEntry entries[15];
    u8 count;
    u8 pad14B[1];
    s32 total_size;
    s32 sizes[16];
} PfsList;
typedef struct {
    u8 b[21];
} Name21;
typedef struct {
    u32 w[0x6EC / 4];
} SaveData;
typedef struct {
    u8 pad0[0x80];
} SaveSlot;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    s8 f03;
    u8 f04[0x10];
    u8 f14;
    u8 f15;
    u8 f16;
    u8 f17;
    s16 f18;
    s16 f1A;
    u8 f1C;
    u8 f1D;
    u8 f1E;
    u8 f1F;
    u32 f20;
    s16 f24;
    s16 f26;
    s16 f28;
    s16 f2A;
    PfsList pfs;
    u8 pad1BC[0x38];
    SaveData save_data;
    u8 pad8E0[0x114];
    SaveSlot slots[15];
} Work04;
typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
} InvSlot;
typedef struct {
    u8 pad0[0x18258];
    u32 f18258;
    u16 f1825C;
    u16 f1825E;
    u8 pad18260[8];
    u32 f18268;
    u8 pad1826C[0x17D0];
    u32 f19A3C;
    u8 pad19A40[8];
    u8 f19A48;
    u8 pad19A49[0x7A41];
    u8 f2148A;
    u8 pad2148B[0xE];
    u8 f21499;
    u8 pad2149A[6];
    u16 f214A0;
    u8 pad214A2[0x376];
    InvSlot f21818[16];
} GameState_u1;
typedef struct {
    u8 pad00[0x15];
    s8 f15;
    s8 f16;
    s8 f17;
    s16 f18;
    s16 f1A;
    u8 pad1C[8];
    s16 f24;
    s16 f26;
    s16 f28;
    s16 f2A;
} Work;
typedef struct {
    s16 x, y, w, h;
} Rect;
typedef struct {
    u8 pad[0x19A3C];
    s32 f19A3C;
} S_800c76b0;
typedef struct {
    u8 pad[0xE];
    s8 fE;
    s8 fF;
} S_800e9174;

extern s32 D_800e911c;
extern s32 D_800e9120;
extern s32 D_800e924c;
extern s32 D_8010bfa8;
extern s32 ovl04_D_80181eec;
extern s32 ovl04_D_80181ef0;
extern s8 D_800f9ec0[];
extern u8 ovl04_D_801803f0[];
extern u16 ovl04_D_801806dc[];
extern u8 ovl04_D_80180980[];
extern s32 D_800c4eac;
extern s32 D_800c4f64;
extern s32 D_8010b6d0;
extern s32 D_8010dc34;
extern s32 D_8012bebc;
extern s32 D_80131f10;
extern u32 ovl04_D_80180988[];
extern u32 ovl04_D_801809c4[];
extern u32 ovl04_D_80180a00[];
extern u32 ovl04_D_80180a3c[];
extern u32 ovl04_D_80180a78[];
extern s32 ovl04_D_80180abc;
extern s32 ovl04_D_80180ac0;
extern s32 ovl04_D_80180ac4;
extern s32 ovl04_D_80180ac8;
extern s32 ovl04_D_80180acc;
extern SaveData D_800e8930;
extern u8 D_800e8b30[];
extern u8 D_800e8ec8[];
extern u8 ovl04_D_8018074c[];
extern s32 ovl04_D_80180ad0;
extern s32 ovl04_D_80180ad4;
extern u8 ovl04_D_80181ef4[];
extern u8 ovl04_D_80181f94[];
extern s32 ovl04_D_80181fac;
extern u8 D_800e9182;
extern S_800e9174 D_800e9174;

extern s32 func_80025b0c();
extern s32 func_80026980();
extern s32 func_80026a88();
extern s32 func_8004cdd4();
extern s32 func_8004ce90();
extern s32 func_8004cec4();
extern PadHandle *func_8004d138(s32, u32);
extern void func_80006d30(void *, void *, s32);
extern void func_8004c21c(s32, s32, u8 *, s32);
extern void func_80077adc(s32, s32);
extern void func_800823b0(void *, void *);
extern void func_80082474(void *, void *, s32);
extern s32 func_8008c51c(s32);
extern void func_8008c568(void);
extern void ovl04_8017e31c(s32, s32, s32, s32);
extern s32 ovl04_8017f210(u8 *);
extern s32 ovl04_8017f3b4(s32);
extern s32 ovl04_8017f3bc(void);
extern void ovl04_8017f430(u8 *, void *, u8);
extern void ovl04_8017f61c(void);
extern void ovl04_8017f770(void);
extern s32 ovl04_8017f85c(void *, s32, void *, u16, u32, void *, s32);
extern u8 ovl04_8017facc(void *, void *, u16, u32, s32, s32);
extern void ovl04_8017fc34(s32, PfsList *, u16, u32);
extern s32 ovl04_8017fdbc(s32);
extern s32 ovl04_8017fe54(s32);
extern s32 ovl04_8017feb8(s32);
extern void func_800274e4(s32, s32);
extern void func_80082498(void *, s32);
extern s32 func_80027650();
void ovl04_8017cf0c(void);
void ovl04_8017e0cc(void);
void ovl04_8017e248(s32 arg0);

void ovl04_8017b410(void) {
    extern s32 func_80026910();

    D_8010bfa8 = (D_8010bfa8 * 2) | 1;
    *(s32 *)((s32)&ovl04_D_80181eec) = func_80025b0c();
    *(s32 *)((s32)&ovl04_D_80181ef0) = D_800e924c;
    func_8004ce90(0);
    ovl04_8017cf0c();
    func_8004cec4(0);
    D_800e9120 = -1;
    D_800e911c = -1;
    D_8010bfa8 = (s32) ((u32) D_8010bfa8 >> 1);
    func_80026980(*(s32 *)((s32)&ovl04_D_80181eec), -1);
    func_80026910(*(s32 *)((s32)&ovl04_D_80181ef0));
    func_80026a88();
    func_8004cdd4();
}

u32 ovl04_8017b4c8(s32 arg0) {
    s32 sum;
    u32 i;
    u8 *p;

    sum = 0;
    p = ovl04_D_801803f0 + ovl04_D_801806dc[arg0];
    while (1) {
        if (*p >= 0xEEU) {
            for (i = 0; i < 6U; i++) {
                if (*p == ovl04_D_80180980[i]) {
                    if (i == 0) {
                        return (u32)(0x140 - sum) >> 1;
                    }
                    p++;
                    break;
                }
            }
            p++;
        } else {
            if (*p < 0x57U) {
                sum += D_800f9ec0[*p * 2 + 1];
            } else {
                sum += 0xE;
            }
            p++;
        }
    }
}

s32 ovl04_8017b580(s32 arg0) {
    s32 sum;
    u8 *p;
    u32 i;

    sum = 0;
    p = &ovl04_D_801803f0[ovl04_D_801806dc[arg0]];
    while (1) {
        if (*p >= 0xEE) {
            for (i = 0; i < 6; i++) {
                if (*p == ovl04_D_80180980[i]) {
                    if (i == 0) {
                        return sum;
                    }
                    p++;
                    break;
                }
            }
        } else {
            if (*p < 0x57) {
                sum += D_800f9ec0[*p * 2 + 1];
            } else {
                sum += 0xE;
            }
        }
        p++;
    }
}

static __inline__ u32 ring_count(PadRing *r) {
    u32 t = r->tail;
    u32 h = r->head;
    if (t == h) {
        return 0;
    } else if (h < t) {
        return t - h;
    } else {
        return r->capacity - (h - t);
    }
}

static __inline__ PadSample *ring_get_back(PadRing *r, u32 back) {
    u32 count = ring_count(r);
    if (count < back) {
        return NULL;
    }
    {
        u32 idx = back + 1;
        u32 pos;
        if (r->tail < idx) {
            pos = r->capacity - (idx - r->tail);
        } else {
            pos = r->tail - idx;
        }
        return &r->buf[pos];
    }
}

static __inline__ u16 pad_btn_at_u16(PadHandle *p, u32 back, u16 mask) {
    PadSample *s = ring_get_back(p->ring, back);
    return (s == NULL) ? 0 : (s->buttons & mask);
}

static __inline__ u32 pad_btn_at_u32(PadHandle *p, u32 back, u32 mask) {
    PadSample *s = ring_get_back(p->ring, back);
    return (s == NULL) ? 0 : (s->buttons & mask);
}

static __inline__ int btn_pressed_u16(PadHandle *p, u16 mask) {
    int res = 0;
    if (pad_btn_at_u16(p, 1, mask) == 0 && pad_btn_at_u16(p, 0, mask) != 0) {
        res = 1;
    }
    return res != 0;
}

static __inline__ int btn_pressed_u32(PadHandle *p, u32 mask) {
    int res = 0;
    if (pad_btn_at_u32(p, 1, mask) == 0 && pad_btn_at_u32(p, 0, mask) != 0) {
        res = 1;
    }
    return res != 0;
}

static __inline__ int btn_pressed_c_right(PadHandle *p) {
    int res = 0;
    u32 mask = 1;
    if (pad_btn_at_u32(p, 1, mask) == 0 && pad_btn_at_u32(p, 0, mask) != 0) {
        res = 1;
    }
    return res != 0;
}

static __inline__ int any_btn_pressed(PadHandle *p) {
    int res = 0;
    if (btn_pressed_u16(p, 0x800) ||
        btn_pressed_u16(p, 0x400) ||
        btn_pressed_u16(p, 0x200) ||
        btn_pressed_u16(p, 0x100) ||
        btn_pressed_u16(p, 0x20)  ||
        btn_pressed_u16(p, 0x10)  ||
        btn_pressed_u16(p, 0x8)   ||
        btn_pressed_c_right(p)    ||
        btn_pressed_u16(p, 0x2)   ||
        btn_pressed_u16(p, 0x4)) {
        res = 1;
    }
    return res;
}

s32 ovl04_8017b630(void) {
    extern GameState D_800c76b0;

    PadHandle *pad;
    s32 any;

    pad = func_8004d138(D_8010b6d0, 0);
    any = 0;
    if (any_btn_pressed(pad)) {
        any = 1;
    }

    if (btn_pressed_u32(pad, ovl04_D_80180988[ovl04_D_80180ac0])) {
        ovl04_D_80180ac0++;
        if (ovl04_D_80180988[ovl04_D_80180ac0] == 0) {
            D_800c76b0.s18000.f1A3C |= 9;
            return 1;
        }
    } else if (any) {
        ovl04_D_80180ac0 = 0;
    }

    if (btn_pressed_u32(pad, ovl04_D_801809c4[ovl04_D_80180abc])) {
        ovl04_D_80180abc++;
        if (ovl04_D_801809c4[ovl04_D_80180abc] == 0) {
            D_800c76b0.s18000.f1A3C = (D_800c76b0.s18000.f1A3C | 8) & ~1;
            return 1;
        }
    } else if (any) {
        ovl04_D_80180abc = 0;
    }

    if (btn_pressed_u32(pad, ovl04_D_80180a00[ovl04_D_80180ac8])) {
        ovl04_D_80180ac8++;
        if (ovl04_D_80180a00[ovl04_D_80180ac8] == 0) {
            D_8010dc34 = 1;
            return 1;
        }
    } else if (any) {
        ovl04_D_80180ac8 = 0;
    }

    if (btn_pressed_u32(pad, ovl04_D_80180a3c[ovl04_D_80180acc])) {
        ovl04_D_80180acc++;
        if (ovl04_D_80180a3c[ovl04_D_80180acc] == 0) {
            D_8012bebc = 1;
            return 1;
        }
    } else if (any) {
        ovl04_D_80180acc = 0;
    }

    pad = func_8004d138(D_8010b6d0, 3);
    any = 0;
    if (pad != NULL && any_btn_pressed(pad)) {
        any = 1;
    }

    if (pad != NULL && btn_pressed_u32(pad, ovl04_D_80180a78[ovl04_D_80180ac4])) {
        ovl04_D_80180ac4++;
        if (ovl04_D_80180a78[ovl04_D_80180ac4] == 0) {
            D_800c4f64 = 1;
            D_800c4eac = 1;
            D_80131f10 = 1;
            return 1;
        }
    } else if (any) {
        ovl04_D_80180ac4 = 0;
    }

    return 0;
}

static const Name21 default_name = { {
    0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21,
    0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29,
    0x2A, 0x2B, 0x1A, 0x1A, 0x00
} };

void ovl04_8017cf0c(void) {
    extern void func_80026910(s32);
    extern void func_8004cd88(s32);
    extern GameState_u1 D_800c76b0;
    extern Work04 *ovl04_D_80180770;

    PfsList pfs;
    u8 icon_buf[0x48];
    u8 item_bak[0x2C];
    u8 name_bak[0x16];
    u8 rep_timer;
    u8 blink_cnt;
    u8 prev_cur;
    u8 f1499_bak;
    u8 is_load;
    u8 saved_cur;
    u8 state = 0;
    u8 cur = 0;
    u8 max_cur;
    u8 err;
    Work04 *p = ovl04_D_80180770;

    blink_cnt = 0;
    func_80006d30(ovl04_D_80181f94, ovl04_D_80181ef4, 0x1E);
    ovl04_D_80181fac = D_800e924c;
    func_80026910(0xFDA);
    {
        s32 flags = D_800c76b0.f19A3C;
        D_800c76b0.f19A3C = flags & ~0x400;
        if (flags & 0x400) {
            is_load = 1;
        } else {
            is_load = 0;
        }
    }
    func_8004cd88(1);
    ovl04_8017e0cc();
    p->f17 = 1;
    p->f1C = 0;
    p->f1E = 0;

    while (1) {
        if (is_load != 0 && ovl04_8017b630() != 0) {
            err = 1;
            goto exit_loop;
        }
        p->f1D = 0;
        if (p->f17 == 0) {
            if (D_800c76b0.f1825E & 0x5000) {
                rep_timer = 6;
                goto do_input;
            }
            if (rep_timer == 0) {
                rep_timer = 2;
            do_input:
                if (state == 2) {
                    if (D_800c76b0.f1825C & 0x1000) {
                        blink_cnt = 0;
                        cur--;
                        func_80077adc(0x04040000, 0);
                    }
                    if (D_800c76b0.f1825C & 0x4000) {
                        blink_cnt = 0;
                        cur++;
                        func_80077adc(0x04040000, 0);
                    }
                    if ((s8)cur < 0) {
                        cur = max_cur;
                    }
                    if (cur > max_cur) {
                        cur = 0;
                    }
                } else {
                    if (state == 6) {
                        if ((D_800c76b0.f1825C & 0x1000) && cur == 0) {
                            if (p->f15 != 0) {
                                state = 16;
                                p->f15--;
                                blink_cnt = 0;
                                p->f1A = -20;
                                func_80077adc(0x04040000, 0);
                                goto clamp_cur;
                            }
                            if (D_800c76b0.f1825E & 0x1000) {
                                state = 18;
                                cur = 4;
                                blink_cnt = 0;
                                p->f15 = 10;
                                p->f17 = 1;
                                func_80077adc(0x04040000, 0);
                                goto clamp_cur;
                            }
                        }
                        if ((D_800c76b0.f1825C & 0x4000) && cur == 4) {
                            if (p->f15 < 10) {
                                state = 17;
                                p->f15++;
                                blink_cnt = 0;
                                func_80077adc(0x04040000, 0);
                                goto clamp_cur;
                            }
                            if (D_800c76b0.f1825E & 0x4000) {
                                state = 18;
                                cur = 0;
                                blink_cnt = 0;
                                p->f15 = 0;
                                p->f17 = 1;
                                func_80077adc(0x04040000, 0);
                                goto clamp_cur;
                            }
                        }
                    }
                    if ((D_800c76b0.f1825C & 0x1000) && cur != 0) {
                        blink_cnt = 0;
                        cur--;
                        func_80077adc(0x04040000, 0);
                    }
                    if ((D_800c76b0.f1825C & 0x4000) && cur < max_cur) {
                        blink_cnt = 0;
                        cur++;
                        func_80077adc(0x04040000, 0);
                    }
                }
            clamp_cur:
                if (max_cur != 0 && cur > max_cur) {
                    cur = max_cur;
                }
                p->f01 = 0;
            } else {
                rep_timer--;
            }
        }
        if (cur != prev_cur) {
            blink_cnt = 0;
        }
        blink_cnt = (blink_cnt + 1) & 0x1F;
        p->f01 = blink_cnt >> 4;
        ovl04_D_80180ad0 = state;
        prev_cur = cur;

        switch (state) {
        case 0:
            {
                s32 r = ovl04_8017f3bc();
                if (r == 1 || r == 2) {
                    p->f00 = r & 1;
                    state = 4;
                } else if (r == 3) {
                    p->f00 = 0;
                    state = 3;
                    err = 4;
                } else {
                    state = 2;
                    p->f17 = 0;
                    cur = 0;
                }
            }
            break;
        case 1:
            max_cur = 1;
            if ((D_800c76b0.f18268 & 0x1000) || (D_800c76b0.f18258 & 0x800)) {
                if (cur == 1) {
                    goto cancel_exit;
                }
                func_80077adc(0x04060000, 0);
                state = 0;
                p->f17 = 1;
                cur = 0;
            } else if (D_800c76b0.f18268 & 0x2000) {
                goto cancel_exit;
            }
            break;
        case 2:
            max_cur = 2;
            if ((D_800c76b0.f18268 & 0x1000) || (D_800c76b0.f18258 & 0x800)) {
                if (cur == 2) {
                    goto cancel_exit;
                }
                func_80077adc(0x04060000, 0);
                state = 4;
                p->f00 = cur;
                p->f17 = 1;
            } else if (D_800c76b0.f18268 & 0x2000) {
                goto cancel_exit;
            }
            break;
        case 3:
            max_cur = 0;
            cur = 0;
            if ((D_800c76b0.f18268 & 0x3000) || (D_800c76b0.f18258 & 0x800)) {
                func_80077adc(0x04050000, 0);
                state = 1;
                p->f17 = 0;
                p->f1A = 0;
                p->f15 = 0;
            }
            break;
        case 4:
            func_8004c21c((s16)ovl04_8017b4c8(7), 0xC0, &ovl04_D_801803f0[ovl04_D_801806dc[7]], 0x4002);
            state = 5;
            func_8004cd88(1);
            break;
        case 5:
            ovl04_D_80180ad4 = 0;
            p->f17 = 0;
            ovl04_D_80180ad4 = 1;
            max_cur = 5;
            err = ovl04_8017fdbc(p->f00);
            ovl04_D_80180ad4 = 2;
            if (err != 0) {
                switch (err) {
                case 1:
                case 2:
                    state = 3;
                    err = 4;
                    break;
                case 3:
                    state = 3;
                    err = 1;
                    break;
                }
                break;
            }
            ovl04_D_80180ad4 = 3;
            err = ovl04_8017fe54(p->f00);
            if (err == 0) {
                ovl04_D_80180ad4 = 4;
                err = ovl04_8017f210(p->f04);
                ovl04_D_80180ad4 = 5;
                ovl04_8017fc34(p->f00, &pfs, 0, 0);
                p->f20 = pfs.total_size;
            }
            ovl04_D_80180ad4 = 6;
            switch (err) {
            case 0:
                if (is_load == 1 && p->pfs.count == 0) {
                    err = 3;
                    state = 3;
                } else if (is_load == 0 && p->pfs.count == 0 && p->f20 == 0x1E000) {
                    err = 2;
                    state = 3;
                } else {
                    state = 6;
                    cur = D_800c76b0.f19A48 & 0xF;
                    p->f15 = D_800c76b0.f19A48 >> 4;
                }
                break;
            case 1:
                state = 3;
                err = 4;
                break;
            case 2:
                if (is_load == 1) {
                    state = 3;
                    err = 9;
                } else {
                    cur = 1;
                    state = 12;
                }
                break;
            case 3:
                state = 3;
                err = 1;
                break;
            }
            break;
        case 6:
            max_cur = 4;
            D_800c76b0.f19A48 = (p->f15 << 4) | cur;
            if ((D_800c76b0.f18268 & 0x1000) || (D_800c76b0.f18258 & 0x800)) {
                func_80077adc(0x04060000, 0);
                ovl04_8017fc34(p->f00, &pfs, 0xFEED, 0xDEADBEEF);
                saved_cur = cur;
                if (pfs.count == 0) {
                    err = ovl04_8017fdbc(p->f00);
                    if (err != 0) {
                        state = 3;
                        err = 4;
                        break;
                    }
                }
                p->f17 = 1;
                state = 7;
            } else if (D_800c76b0.f18268 & 0x2000) {
                func_80077adc(0x04050000, 0);
                state = 19;
            } else {
                goto check_card_removed;
            }
            break;
        case 7:
            cur = saved_cur;
            if (is_load == 0) {
                u8 idx;
                func_800823b0(name_bak, pfs.entries[cur + p->f15].name);
                for (idx = 0; idx < 0x16; idx++) {
                    pfs.entries[cur + p->f15].name[idx] = 0;
                }
                *(Name21 *)&pfs.entries[cur + p->f15] = default_name;
                pfs.entries[cur + p->f15].ext[2] += (cur + p->f15) / 10;
                pfs.entries[cur + p->f15].ext[3] += (cur + p->f15) % 10;
                pfs.entries[cur + p->f15].pad[0] = 0;
                if (p->f04[cur + p->f15] < 15U) {
                    state = 15;
                    p->f1F = cur;
                    cur = 1;
                    p->f17 = 0;
                } else if (p->f20 == 0x1E000) {
                    err = 2;
                    state = 14;
                    p->f1F = cur;
                } else {
                    state = 8;
                }
            } else {
                if (p->f04[cur + p->f15] == 15) {
                    state = 14;
                    err = 3;
                    p->f17 = 0;
                    p->f1F = cur;
                } else {
                    func_8004c21c((s16)ovl04_8017b4c8(16), 0xCA, &ovl04_D_801803f0[ovl04_D_801806dc[16]], 0x4002);
                    state = 10;
                }
            }
            break;
        case 8:
            func_80082474(item_bak, D_800e8ec8, 0x2C);
            f1499_bak = D_800c76b0.f21499;
            {
                s32 slot_idx = func_8008c51c(0x1E);
                cur = saved_cur;
                D_800c76b0.f21818[slot_idx].b1--;
                if (D_800c76b0.f21818[slot_idx].b1 == 0) {
                    D_800c76b0.f21818[slot_idx].b0 = 0;
                    D_800c76b0.f21818[slot_idx].b2 = 0;
                    func_8008c568();
                }
            }
            D_800c76b0.f214A0++;
            ovl04_8017f61c();
            {
                u8 *sbuf = D_800e8b30;
                func_80082474(&p->slots[cur + p->f15], sbuf, 0x80);
                ovl04_8017f430(icon_buf, sbuf - 0x200, cur + p->f15);
                err = ovl04_8017f85c(sbuf - 0x200, p->f00, &pfs.entries[cur + p->f15], 0xFEED, 0xDEADBEEF, icon_buf, 0x800);
            }
            if (err != 0) {
                D_800c76b0.f214A0--;
                func_80082474(D_800e8ec8, item_bak, 0x2C);
                err = 5;
                D_800c76b0.f21499 = f1499_bak;
                state = 3;
                p->f17 = 0;
                break;
            }
            p->f04[cur + p->f15] = 0;
            p->f03 = -1;
            p->f14 = 0;
            state = 9;
            p->f02 = ovl04_D_8018074c[0] >> 1;
        case 9:
            p->f02--;
            if (p->f02 == 0) {
                p->f03++;
                if (p->f03 < 0) {
                    goto finish_exit;
                }
                p->f14++;
                p->f02 = ovl04_D_8018074c[p->f14] >> 1;
            }
            break;
        case 10:
            state = 11;
            break;
        case 11:
            cur = saved_cur;
            if (ovl04_8017facc(&p->save_data, &p->pfs.entries[p->f04[cur + p->f15]], 0xFEED, 0xDEADBEEF, 0x800, 0) != 0) {
                err = 6;
                state = 14;
                p->f1F = cur;
                p->f17 = 0;
                break;
            }
            D_800e8930 = p->save_data;
            if (D_800c76b0.f2148A == 12 || D_800c76b0.f2148A == 13) {
                D_800c76b0.f19A3C = (D_800c76b0.f19A3C & ~1) | 8;
                if (D_800c76b0.f2148A == 13) {
                    D_800c76b0.f19A3C |= 1;
                }
                err = 1;
                goto exit_loop;
            }
            ovl04_8017f770();
            goto finish_exit;
        case 12:
            max_cur = 1;
            if ((D_800c76b0.f18268 & 0x1000) || (D_800c76b0.f18258 & 0x800)) {
                if (cur != 0) {
                    func_80077adc(0x04050000, 0);
                    cur = 0;
                    state = 1;
                } else {
                    func_80077adc(0x04060000, 0);
                    state = 13;
                }
                break;
            } else if (D_800c76b0.f18268 & 0x2000) {
                func_80077adc(0x04050000, 0);
                state = 0;
                p->f17 = 1;
                cur = 0;
            }
            goto check_card_removed;
        case 13:
            {
                u8 r = ovl04_8017fdbc(p->f00);
                if (r == 0) {
                    err = ovl04_8017fe54(p->f00);
                    if (err == 2 && ovl04_8017feb8(p->f00) == 0) {
                        state = 4;
                        D_800c76b0.f19A48 = 0;
                        p->f17 = 1;
                    } else {
                        err = 0;
                        state = 3;
                    }
                } else {
                    err = (r == 1) ? 4 : 0;
                    cur = 0;
                    state = 3;
                }
            }
            break;
        case 14:
            max_cur = 0;
            cur = 0;
            if ((D_800c76b0.f18268 & 0x3000) || (D_800c76b0.f18258 & 0x800)) {
                p->f17 = 0;
                func_80077adc(0x04040000, 0);
                if (err == 2) {
                    state = 1;
                    p->f1A = 0;
                    p->f15 = 0;
                } else {
                    state = 6;
                    cur = p->f1F;
                    max_cur = cur;
                }
            }
            {
                s32 idx = err + 20;
                s16 x = ovl04_8017b4c8(idx);
                u16 *tbl = ovl04_D_801806dc;
                u16 *ptr = tbl + idx;
                u8 *base = ovl04_D_801803f0;
                func_8004c21c(x, 0xC4, base + *ptr, 0x4012);
            }
            goto check_card_removed;
        case 15:
            max_cur = 1;
            if ((D_800c76b0.f18268 & 0x1000) || (D_800c76b0.f18258 & 0x800)) {
                if (cur == 0) {
                    func_80077adc(0x04060000, 0);
                    state = 8;
                    blink_cnt = 0;
                    p->f17 = 1;
                } else {
                    func_80077adc(0x04050000, 0);
                    state = 6;
                }
                cur = p->f1F;
                max_cur = cur;
                break;
            } else if (D_800c76b0.f18268 & 0x2000) {
                func_80077adc(0x04050000, 0);
                cur = p->f1F;
                state = 6;
                max_cur = cur;
            }
        check_card_removed:
            if (ovl04_8017f3b4(p->f00) != 0) {
                p->f00 = 0;
                state = 3;
                err = 4;
            }
            break;
        case 16:
            p->f1A += 20;
            if (p->f1A == 0) {
                state = 6;
            }
            break;
        case 17:
            p->f1A -= 20;
            if (p->f1A == -20) {
                p->f1A = 0;
                state = 6;
            }
            break;
        case 18:
            state = 6;
            p->f17 = 0;
            break;
        case 19:
            if (ovl04_8017fdbc(p->f00 ^ 1) != 0) {
                p->f1C = 1;
                goto cancel_exit;
            }
            cur = 0;
            state = 0;
            break;
        case 20:
            max_cur = 1;
            if (D_800c76b0.f18268 & 0x1000) {
                if (cur == 0) {
                    func_80077adc(0x04050000, 0);
                    goto finish_exit;
                }
                cur = 0;
                func_80077adc(0x04060000, 0);
                state = cur;
            }
            if (D_800c76b0.f18268 & 0x2000) {
                func_80077adc(0x04060000, 0);
                state = 0;
            }
            break;
        }
    render_frame:
        ovl04_8017e31c(state, is_load, cur, err);
        p->f1E = 0;
        func_8004cd88(1);
    }

cancel_exit:
    if (p->f1C == 0) {
        func_80077adc(0x04050000, 0);
    }
exit_loop:
    if (is_load == 0 && (D_800c76b0.f19A3C & 0x200000)) {
        state = 20;
        cur = 1;
        goto render_frame;
    }
    if (is_load == 1) {
        D_800c76b0.f19A3C |= 0x400;
    }
finish_exit:
    ovl04_8017e248(is_load);
}

void ovl04_8017e0cc(void) {
    extern void func_800274f8(s32, s32, s32, s32);
    extern void func_800275c0(s32, s32, s32, s32);
    extern s32 func_8002767c(s32);
    extern void func_8004cd88(s32);
    extern Work *ovl04_D_80180770;

    Rect r;

    func_800274f8(0x103, 0, 7, 1);
    func_800275c0(3, 0, 0, 0);
    func_80082498(ovl04_D_80180770, 0x45D);
    D_800e9182 = 2;
    func_800274e4(0, 1);
    func_800274f8(0x200, -0x1800, 7, 1);
    while (func_8002767c(0) == 0) {
        func_8004cd88(1);
    }
    r.x = (0x68 - (s16)ovl04_8017b580(0x21)) / 2;
    r.w = 0x140 - ((0x68 - (s16)ovl04_8017b580(0x21)) / 2) * 2;
    ovl04_D_80180770->f18 = 0;
    ovl04_D_80180770->f24 = ((0x68 - (s16)ovl04_8017b580(0x21)) / 2) - 4;
    ovl04_D_80180770->f26 = 0x32;
    ovl04_D_80180770->f28 = (s16)ovl04_8017b580(0x21) + 0xE2;
    ovl04_D_80180770->f2A = 0x6A;
    ovl04_D_80180770->f15 = 0;
    ovl04_D_80180770->f1A = 0;
    ovl04_D_80180770->f16 = 0;
    ovl04_D_80180770->f17 = 0;
    func_8004cd88(2);
}

void ovl04_8017e248(s32 arg0) {
    extern s32 func_80026910();
    extern s32 func_800274f8();
    extern s32 func_800275c0();
    extern s32 func_8002767c();
    extern s32 func_8004cd88();
    extern S_800c76b0 D_800c76b0;

    func_80027650(3);
    func_800274f8(0x200, 0x1800, 7, 1);
    while (func_8002767c(0) == 0) {
        func_8004cd88(1);
    }
    func_80026910(ovl04_D_80181fac);
    func_800274f8(0x200, 0, 7, 1);
    func_800275c0(0, 0x7FFF, 0xFFFF, 0);
    func_8004cd88(1);
    if (arg0 == 0 && !(D_800c76b0.f19A3C & 0x200000)) {
        D_800e9174.fE = 2;
        D_800e9174.fF = 2;
    }
}
