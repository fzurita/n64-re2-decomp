/* Merged Pure-C TU: ovl01/game/ovl01_mod_146 (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 stick_x;
    u8 stick_y;
    u16 buttons;
} Evt4;
typedef struct {
    u16 buttons;
    u8 stick_x;
    u8 stick_y;
    u16 err_status;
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

extern Src6 g_n64_sched_cont_pad_data[4];
extern u8 g_sipak_cont_pattern;

extern s32 arena_alloc_intsafe();
extern s32 arena_malloc_wrap();
void pad_ring_clear(void *arg0);
void pad_btn_zero(s16 *arg0);

s32 pad_ring_create(s32 arg0) {
    s32 temp_v0_2;
    s32 var_s0;
    s32 var_s1;
    void *temp_v0;

    temp_v0 = arena_alloc_intsafe(0x10);
    (*(s32 *)(temp_v0)) = 0x12C;
    temp_v0_2 = arena_malloc_wrap(0x4B0);
    var_s1 = temp_v0_2;
    var_s0 = 0x12B;
    do {
        pad_btn_zero(var_s1 + 2);
        var_s0 -= 1;
        var_s1 += 4;
    } while (var_s0 != -1);
    (*(s32 *)((s8 *)(temp_v0) + (4))) = temp_v0_2;
    pad_ring_clear((s32) temp_v0);
    (*(s32 **)(arg0)) = temp_v0;
    return arg0;
}

s32 pad_ring_init_all(s32 arg0) {
    extern s32 g_pad_ring_ports;

    s32 *var_s0;
    s32 var_s1;

    var_s1 = 0;
    var_s0 = &g_pad_ring_ports;
    do {
        *var_s0 = pad_ring_create(arena_alloc_intsafe(4));
        var_s1 += 1;
        var_s0 += 1;
    } while (var_s1 < 4);
    return arg0;
}

void pad_ring_poll_all(void) {
    extern RingWrap *g_pad_ring_ports[4];

    s32 i = 0;

    while (1) {
        Frame4d030 st;
        Ring *r;
        RingWrap *w;
        if (i >= 4) {
            break;
        }
        w = g_pad_ring_ports[i];
        pad_btn_zero(&st.evt.buttons);
        st.evt.stick_x = g_n64_sched_cont_pad_data[i].stick_x;
        st.evt.stick_y = g_n64_sched_cont_pad_data[i].stick_y;
        st.tmp = g_n64_sched_cont_pad_data[i].buttons;
        st.evt.buttons = st.tmp;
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

s32 pad_ring_get_port(s32 arg0, u32 arg1) {
    extern s32 g_pad_ring_ports[];

    if (arg1 >= 5U) {
ret0:
        return 0;
    }
    if (!(((s32)g_sipak_cont_pattern >> arg1) & 1)) {
        goto ret0;
    }
    return g_pad_ring_ports[arg1];
}

void pad_ring_clear(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (8))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0xC))) = 0;
}

void pad_btn_zero(s16 *arg0) {
    *arg0 = 0;
}
