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
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A3C];
        u32 f1A3C;
    } s18000;
} GameState;

extern PadHandle *func_8004d138(s32, u32);
extern s32 D_800c4eac;
extern s32 D_800c4f64;
extern GameState D_800c76b0;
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
