/* engine/pad_ring.c (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"

#define PAD_MAX_PORTS         4
#define PAD_PORT_LIMIT_U      5U
#define PAD_RING_CAPACITY     300
#define PAD_RING_BUF_BYTES    (PAD_RING_CAPACITY * 4)
#define PAD_RING_STRUCT_BYTES 0x10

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
    RE2_PTR_CELL(Evt4) buf;
    u32 head;
    u32 tail;
} Ring;
typedef struct {
    RE2_PTR_CELL(Ring) ring;
} RingWrap;

extern Src6 g_n64_sched_cont_pad_data[4];
extern u8 g_sipak_cont_pattern;
extern RE2_PTR_CELL(RingWrap) g_pad_ring_ports[4];

extern void *arena_alloc_intsafe(s32);
extern void *arena_malloc_wrap(s32);
void pad_ring_clear(Ring *ring);
void pad_btn_zero(s16 *buttons);

RingWrap *pad_ring_create(RingWrap *wrap) {
    Evt4 *buf;
    s32 i;
    Evt4 *cur;
    Ring *ring;

    ring = (Ring *)arena_alloc_intsafe(PAD_RING_STRUCT_BYTES);
    ring->cap = PAD_RING_CAPACITY;
    buf = (Evt4 *)arena_malloc_wrap(PAD_RING_BUF_BYTES);
    cur = buf;
    i = PAD_RING_CAPACITY - 1;
    do {
        pad_btn_zero((s16 *)&cur->buttons);
        i -= 1;
        cur++;
    } while (i != -1);
    RE2_PTR_SET(ring->buf, Evt4, buf);
    pad_ring_clear(ring);
    RE2_PTR_SET(wrap->ring, Ring, ring);
    return wrap;
}

s32 pad_ring_init_all(s32 mgr) {
    RE2_PTR_CELL(RingWrap) *port_slot;
    s32 port_idx;

    port_idx = 0;
    port_slot = g_pad_ring_ports;
    do {
        RE2_PTR_SET(*port_slot, RingWrap, pad_ring_create((RingWrap *)arena_alloc_intsafe(sizeof(RingWrap))));
        port_idx += 1;
        port_slot += 1;
    } while (port_idx < PAD_MAX_PORTS);
    return mgr;
}

void pad_ring_poll_all(void *mgr) {
    s32 i = 0;

    while (1) {
        Frame4d030 st;
        Ring *r;
        RingWrap *w;
        if (i >= PAD_MAX_PORTS) {
            break;
        }
        w = RE2_PTR_GET(g_pad_ring_ports[i], RingWrap);
        pad_btn_zero(&st.evt.buttons);
        st.evt.stick_x = g_n64_sched_cont_pad_data[i].stick_x;
        st.evt.stick_y = g_n64_sched_cont_pad_data[i].stick_y;
        st.tmp = g_n64_sched_cont_pad_data[i].buttons;
        st.evt.buttons = st.tmp;
        r = RE2_PTR_GET(w->ring, Ring);
        st.e = st.evt;
        {
            u32 next = (r->tail + 1) % r->cap;
            if (next == r->head) {
                r->head = (next + 1) % r->cap;
            }
            RE2_PTR_GET(r->buf, Evt4)[r->tail] = st.e;
            r->tail = next;
        }
        i++;
    }
}

RingWrap *pad_ring_get_port(void *mgr, u32 port_idx) {
    if (port_idx >= PAD_PORT_LIMIT_U) {
ret0:
        return NULL;
    }
    if (!(((s32)g_sipak_cont_pattern >> port_idx) & 1)) {
        goto ret0;
    }
    return RE2_PTR_GET(g_pad_ring_ports[port_idx], RingWrap);
}

void pad_ring_clear(Ring *ring) {
    ring->head = 0;
    ring->tail = 0;
}

void pad_btn_zero(s16 *buttons) {
    *buttons = 0;
}
