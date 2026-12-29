/* Merged Pure-C TU: ovl01/game/ovl01_mod_146 (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
} Evt4;
typedef struct {
    u16 f0;
    u8 f2;
    u8 f3;
    u16 f4;
} Src6;
typedef struct {
    Evt4 evt;
    u16 pad1[4];
    Evt4 e;
    u16 pad2[4];
    u16 tmp;
    u16 pad3[2];
} Frame4d030;
typedef struct {
    u32 cap;
    Evt4 *buf;
    u32 head;
    u32 tail;
} Ring;
typedef struct {
    Ring *ring;
} RingWrap;

extern Src6 D_80113460[4];
extern u8 D_80129e90;

extern s32 func_8008b048();
extern s32 func_8008b0ec();
void func_8004d178(void *arg0);
void func_8004d184(s16 *arg0);

s32 func_8004cf30(s32 arg0) {
    s32 temp_v0_2;
    s32 var_s0;
    s32 var_s1;
    void *temp_v0;

    temp_v0 = func_8008b048(0x10);
    (*(s32 *)(temp_v0)) = 0x12C;
    temp_v0_2 = func_8008b0ec(0x4B0);
    var_s1 = temp_v0_2;
    var_s0 = 0x12B;
    do {
        func_8004d184(var_s1 + 2);
        var_s0 -= 1;
        var_s1 += 4;
    } while (var_s0 != -1);
    (*(s32 *)((s8 *)(temp_v0) + (4))) = temp_v0_2;
    func_8004d178((s32) temp_v0);
    (*(s32 **)(arg0)) = temp_v0;
    return arg0;
}

s32 func_8004cfcc(s32 arg0) {
    extern s32 D_8010b6c0;

    s32 *var_s0;
    s32 var_s1;

    var_s1 = 0;
    var_s0 = &D_8010b6c0;
    do {
        *var_s0 = func_8004cf30(func_8008b048(4));
        var_s1 += 1;
        var_s0 += 1;
    } while (var_s1 < 4);
    return arg0;
}

void func_8004d030(void) {
    extern RingWrap *D_8010b6c0[4];

    s32 i = 0;

    while (1) {
        Frame4d030 st;
        Ring *r;
        RingWrap *w;
        if (i >= 4) {
            break;
        }
        w = D_8010b6c0[i];
        func_8004d184(&st.evt.f2);
        st.evt.f0 = D_80113460[i].f2;
        st.evt.f1 = D_80113460[i].f3;
        st.tmp = D_80113460[i].f0;
        st.evt.f2 = st.tmp;
        r = w->ring;
        st.e = st.evt;
        {
            u32 next = (r->tail + 1) % r->cap;
            if (next == r->head) {
                r->head = (next + 1) % r->cap;
            }
            r->buf[r->tail] = st.e;
            r->tail = next;
        }
        i++;
    }
}

s32 func_8004d138(s32 arg0, u32 arg1) {
    extern s32 D_8010b6c0[];

    if (arg1 >= 5U) {
ret0:
        return 0;
    }
    if (!(((s32)D_80129e90 >> arg1) & 1)) {
        goto ret0;
    }
    return D_8010b6c0[arg1];
}

void func_8004d178(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (8))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0xC))) = 0;
}

void func_8004d184(s16 *arg0) {
    *arg0 = 0;
}
