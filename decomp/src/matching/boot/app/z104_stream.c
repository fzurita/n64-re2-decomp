/* Merged Pure-C TU: boot/app/boot_app_04 (9 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_debug.h"

typedef struct Z104StreamHeader { u8 pad_0[0x20]; s32 zalloc; s32 zfree; s32 opaque; u8 pad_1[0x20]; s32 in_buf; } Z104StreamHeader;
typedef struct ZStreamCtx {
    s32 next_in;
    s32 avail_in;
    s32 total_in;
    u8 * next_out;
    s32 avail_out;
    s32 total_out;
    u8 pad_18[0x20];
    s32 eof_flag;
    s32 total_src_len;
    u32 z_status;
    s32 src_addr;
    s32 src_rem;
    s32 in_buf;
    u8 * out_cursor;
} ZStreamCtx;
typedef struct {
    void *next_in;
    u32 avail_in;
    u8 pad[0x3c];
    u32 src;
    u32 rem;
    void *buf;
} Z104InputStream;

extern s32 g_z104_heap_base;
extern s32 g_gfx_bg_zbuf_scratch_addr;
extern u8 k_z104_zlib_version_str;
extern s32 g_doortrans_active_flag;
extern u32 g_n64_sched_si_poll_pending;

extern s32 z104_alloc_init();
extern s32 z104_free_block();
extern void arena_free_intsafe();
extern s32 inflateInit_(ZStreamCtx *, u8 *, s32);
extern void task_sleep(s32);
extern u32 inflate(ZStreamCtx *, s32);
extern void inflateEnd(ZStreamCtx *);
extern void *memcpy(void *, const void *, u32);
extern void romdma_read_sync_swapped_args(u32, void *, u32);
u32 z104_refill_input(Z104InputStream *ctx);
s32 z104_advance_output(void *arg0);

void *z104_stream_open_default(Z104StreamHeader *arg0) {
    extern s32 z104_alloc_block();

    arg0->zalloc = 0;
    arg0->zfree = 0;
    arg0->opaque = 0;
    if (g_z104_heap_base == 0) {
        g_z104_heap_base = g_gfx_bg_zbuf_scratch_addr;
    }
    z104_alloc_init(g_z104_heap_base);
    arg0->in_buf = z104_alloc_block(0x8000);
    return arg0;
}

void *z104_stream_open_at(void *arg0, s32 arg1) {
    extern s32 z104_alloc_block();

    (*(s32 *)((s8 *)(arg0) + (0x20))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x24))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x28))) = 0;
    z104_alloc_init(arg1);
    (*(s32 *)((s8 *)(arg0) + (0x4C))) = z104_alloc_block(0x8000);
    return arg0;
}

void z104_stream_close(void *arg0, s32 arg1) {
    z104_free_block((*(s32 *)((s8 *)(arg0) + (0x4C))));
    if (arg1 & 1) {
        arena_free_intsafe(arg0);
    }
}

s32 z104_inflate_buffer(ZStreamCtx *arg0, s32 arg1, u8 * arg2, s32 arg3) {
    
    arg0->src_addr = arg1;
    arg0->out_cursor = arg2;
    arg0->avail_out = 0x8000;
    arg0->z_status = 0;
    arg0->avail_in = 0;
    arg0->eof_flag = 0;
    arg0->total_src_len = arg3;
    arg0->src_rem = arg3;
    arg0->next_out = arg0->out_cursor;
    inflateInit_(arg0, &k_z104_zlib_version_str, 0x38);
    while (1) {
        s32 cond = (g_doortrans_active_flag != 0 && g_n64_sched_si_poll_pending != 0);
        if (cond) {
            task_sleep(1);
            g_n64_sched_si_poll_pending = 0;
        }
        if (arg0->eof_flag != 0) {
            break;
        }
        if (z104_refill_input(arg0) == 0) {
            break;
        }
        arg0->z_status = inflate(arg0, 0);
        z104_advance_output(arg0);
        if (arg0->z_status != 0) {
            break;
        }
    }
    while (arg0->eof_flag == 0) {
        arg0->z_status = inflate(arg0, 4);
        if (z104_advance_output(arg0) == 0) {
            break;
        }
        if (arg0->z_status != 0) {
            break;
        }
    }
    inflateEnd(arg0);
    if (arg0->eof_flag == 0 && arg0->z_status < 2U) {
        arg0->z_status = 0;
    }
    if (arg0->z_status != 0) {
        RE2_BREAK0();
    }
    return arg0->total_out;

}

u32 z104_refill_input(Z104InputStream *ctx) {
    if (ctx->avail_in == 0) {
        ctx->next_in = ctx->buf;
        if (ctx->rem > 0x8000U) {
            if (ctx->src & 0x30000000) {
                romdma_read_sync_swapped_args(ctx->src, ctx->buf, 0x8000);
            } else {
                memcpy(ctx->buf, (void *)ctx->src, 0x8000);
            }
            ctx->avail_in = 0x8000;
            ctx->src += 0x8000;
            ctx->rem -= 0x8000;
        } else {
            if (ctx->src & 0x30000000) {
                romdma_read_sync_swapped_args(ctx->src, ctx->buf, ctx->rem + (ctx->rem & 1));
            } else {
                memcpy(ctx->buf, (void *)ctx->src, ctx->rem + (ctx->rem & 1));
            }
            ctx->avail_in = ctx->rem;
            ctx->src += ctx->rem;
            ctx->rem = 0;
        }
    }
    return ctx->avail_in;
}

s32 z104_advance_output(void *arg0) {
    s32 temp_v0;
    s32 temp_v1;

    temp_v1 = 0x8000 - (*(s32 *)((s8 *)(arg0) + (0x10)));
    if (temp_v1 != 0) {
        (*(s32 *)((s8 *)(arg0) + (0x10))) = 0x8000;
        temp_v0 = (*(s32 *)((s8 *)(arg0) + (0x50))) + temp_v1;
        (*(s32 *)((s8 *)(arg0) + (0x50))) = temp_v0;
        (*(s32 *)((s8 *)(arg0) + (0xC))) = temp_v0;
    }
    return temp_v1;
}

void z104_stream_noop(void) {

}

void *z104_zcalloc(void *opaque, u32 items, u32 size) {
    extern void *z104_alloc_block(u32);

    if ((items << 1) & 1U) {
        items = 0;
    }
    return z104_alloc_block(items * size);
}

void z104_zcfree(s32 arg0, s32 arg1) {
    z104_free_block(arg1);
}
