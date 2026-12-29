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
    u8 pad_0[0x1820E];
    u8 f_1820E;
    u8 f_1820F;
    u8 f_18210;
    u8 f_18211;
    u8 pad_18212[0x18232 - 0x18212];
    u8 f_18232;
    u8 f_18233;
    u8 f_18234;
    u8 f_18235;
    u8 pad_18236[0x2148E - 0x18236];
    u8 f_2148E;
} S_800c76b0;

extern void func_8004d030(s32);
extern PadHandle *func_8004d138(s32, u32);
extern void func_8006b380(void);

extern S_800c76b0 D_800c76b0;
extern s32 D_800fe284;
extern s32 D_8010b6d0;
extern s32 D_8010bfa8;
extern s32 D_8010bfcc;
extern s32 D_8010c274;
extern s32 D_8010c278;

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

static __inline__ u16 pad_btn_at(PadHandle *p, u32 back, u16 mask) {
    PadSample *s = ring_get_back(p->ring, back);
    return (s == NULL) ? 0 : (s->buttons & mask);
}

static __inline__ u32 btn_held(PadHandle *p, u16 mask) {
    u32 n = 0;
    while (1) {
        if (pad_btn_at(p, n, mask) == 0) {
            break;
        }
        n++;
    }
    return n;
}

static __inline__ u32 pad_btn_at_u32(PadHandle *p, u32 back, u32 mask) {
    PadSample *s = ring_get_back(p->ring, back);
    return (s == NULL) ? 0 : (s->buttons & mask);
}

static __inline__ u32 btn_held_u32(PadHandle *p, u16 mask) {
    u32 m = mask;
    u32 n = 0;
    while (1) {
        if (pad_btn_at_u32(p, n, m) == 0) {
            break;
        }
        n++;
    }
    return n;
}

static __inline__ s8 get_stick_x(PadHandle *p) {
    PadSample *s = ring_get_back(p->ring, 0);
    if (s != NULL) {
        return s->stick_x;
    }
    return 0;
}

static __inline__ s8 get_stick_y(PadHandle *p) {
    PadSample *s = ring_get_back(p->ring, 0);
    if (s != NULL) {
        return s->stick_y;
    }
    return 0;
}

void func_80051140(void) {
    u16 bits = 0;
    PadHandle *pad;
    s32 stick_bits;

    func_8004d030(D_8010b6d0);
    pad = func_8004d138(D_8010b6d0, 0);
    if (pad == NULL) {
        return;
    }

    if ((D_8010bfa8 & 1) || (D_800fe284 != 0)) {
        if (D_8010bfcc != 0) {
            if (btn_held(pad, 0x200) != 0) {
                bits |= 0x8000;
            }
            if (btn_held(pad, 0x100) != 0) {
                bits |= 0x2000;
            }
            if (btn_held(pad, 0x800) != 0) {
                bits |= 0x1000;
            }
            if (btn_held(pad, 0x400) != 0) {
                bits |= 0x4000;
            }
        }
        if (get_stick_y(pad) > 40) {
            bits |= 0x1000;
        }
        if (get_stick_y(pad) < -40) {
            bits |= 0x4000;
        }
        if (get_stick_x(pad) > 40) {
            bits |= 0x2000;
        }
        if (get_stick_x(pad) < -40) {
            bits |= 0x8000;
        }
        D_800fe284 = 0;
    } else {
        D_800c76b0.f_18210 = get_stick_x(pad);
        D_800c76b0.f_18211 = get_stick_y(pad);
        if (D_8010bfcc != 0) {
            if (btn_held(pad, 0x200) != 0) {
                D_800c76b0.f_18210 = (D_800c76b0.f_2148E < 2U) ? -80 : -40;
            }
            if (btn_held(pad, 0x100) != 0) {
                D_800c76b0.f_18210 = (D_800c76b0.f_2148E < 2U) ? 80 : 40;
            }
            if (btn_held(pad, 0x800) != 0) {
                D_800c76b0.f_18211 = 40;
            }
            if (btn_held(pad, 0x400) != 0) {
                D_800c76b0.f_18211 = -40;
            }
        }
    }

    stick_bits = 0;
    if (get_stick_y(pad) > 40) {
        stick_bits |= 0x1000;
    }
    if (get_stick_y(pad) < -40) {
        stick_bits |= 0x4000;
    }
    if (get_stick_x(pad) > 40) {
        stick_bits |= 0x2000;
    }
    if (get_stick_x(pad) < -40) {
        stick_bits |= 0x8000;
    }
    D_8010c274 = (D_8010c278 ^ stick_bits) & stick_bits;
    D_8010c278 = stick_bits;

    if (btn_held(pad, 0x20) != 0) {
        func_8006b380();
    }
    if (btn_held(pad, 0x1000) != 0) {
        bits |= 0x20;
    }
    if (btn_held(pad, 0x8000) != 0) {
        bits |= 0x40;
    }
    if (btn_held(pad, 0x4000) != 0) {
        bits |= 0x90;
    }
    if (btn_held(pad, 8) != 0) {
        bits |= 0x100;
    }
    if (btn_held(pad, 4) != 0) {
        bits |= 4;
    }
    if (btn_held(pad, 2) != 0) {
        bits |= 2;
    }
    if (btn_held(pad, 0x10) != 0) {
        bits |= 8;
    }
    if (btn_held(pad, 0x20) != 0) {
        bits |= 1;
    }
    if (btn_held(pad, 0x2000) != 0) {
        bits |= 0x40;
    }

    D_800c76b0.f_1820F = ~bits;
    D_800c76b0.f_1820E = ~(bits >> 8);

    pad = func_8004d138(D_8010b6d0, 1);
    if (pad != NULL) {
        bits = 0;
        if (get_stick_y(pad) > 60) {
            bits |= 0x1000;
        }
        if (get_stick_y(pad) < -60) {
            bits |= 0x4000;
        }
        if (get_stick_x(pad) > 60) {
            bits |= 0x2000;
        }
        if (get_stick_x(pad) < -60) {
            bits |= 0x8000;
        }
        if (btn_held(pad, 2) != 0) {
            bits |= 0x80;
        }
        if (btn_held_u32(pad, 1) != 0) {
            bits |= 0x20;
        }
        if (btn_held(pad, 8) != 0) {
            bits |= 0x10;
        }
        if (btn_held(pad, 4) != 0) {
            bits |= 0x40;
        }
        if (btn_held(pad, 0x1000) != 0) {
            bits |= 0x800;
        }
        if (btn_held(pad, 0x4000) != 0) {
            bits |= 0x100;
        }
        if (btn_held(pad, 0x10) != 0) {
            bits |= 8;
        }
        D_800c76b0.f_18233 = ~bits;
        D_800c76b0.f_18232 = ~(bits >> 8);
        D_800c76b0.f_18234 = get_stick_x(pad);
        D_800c76b0.f_18235 = get_stick_y(pad);
    }
}
