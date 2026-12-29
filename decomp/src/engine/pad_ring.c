/* engine/pad_ring.c (6 TUs, profile=gcc281_o2_asn64) */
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
extern RingWrap *g_pad_ring_ports[4];

extern s32 arena_alloc_intsafe();
extern s32 arena_malloc_wrap();
void pad_ring_clear(Ring *ring);
void pad_btn_zero(s16 *buttons);

RingWrap *pad_ring_create(RingWrap *wrap) {
    Evt4 *buf;
    s32 i;
    Evt4 *cur;
    Ring *ring;

    ring = (Ring *)arena_alloc_intsafe(0x10);
    ring->cap = 0x12C;
    buf = (Evt4 *)arena_malloc_wrap(0x4B0);
    cur = buf;
    i = 0x12B;
    do {
        pad_btn_zero((s16 *)&cur->buttons);
        i -= 1;
        cur++;
    } while (i != -1);
    ring->buf = buf;
    pad_ring_clear(ring);
    wrap->ring = ring;
    return wrap;
}

s32 pad_ring_init_all(s32 mgr) {
    RingWrap **port_slot;
    s32 port_idx;

    port_idx = 0;
    port_slot = g_pad_ring_ports;
    do {
        *port_slot = pad_ring_create((RingWrap *)arena_alloc_intsafe(4));
        port_idx += 1;
        port_slot += 1;
    } while (port_idx < 4);
    return mgr;
}

void pad_ring_poll_all(void) {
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

s32 pad_ring_get_port(s32 mgr, u32 port_idx) {
    if (port_idx >= 5U) {
ret0:
        return 0;
    }
    if (!(((s32)g_sipak_cont_pattern >> port_idx) & 1)) {
        goto ret0;
    }
    return (s32)g_pad_ring_ports[port_idx];
}

void pad_ring_clear(Ring *ring) {
    ring->head = 0;
    ring->tail = 0;
}

void pad_btn_zero(s16 *buttons) {
    *buttons = 0;
}
