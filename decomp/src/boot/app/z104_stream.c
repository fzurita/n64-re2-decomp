/* boot/app/z104_stream.c (9 TUs, profile=gcc281_o2_asn64) */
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
extern void *z104_alloc_block(u32);
extern s32 z104_free_block();
extern void arena_free_intsafe();
extern s32 inflateInit_(ZStreamCtx *, u8 *, s32);
extern void task_sleep(s32);
extern u32 inflate(ZStreamCtx *, s32);
extern void inflateEnd(ZStreamCtx *);
extern void *memcpy(void *, const void *, u32);
extern void romdma_read_sync_swapped_args(u32, void *, u32);
u32 z104_refill_input(Z104InputStream *ctx);
s32 z104_advance_output(ZStreamCtx *ctx);

void *z104_stream_open_default(Z104StreamHeader *stream) {
    stream->zalloc = 0;
    stream->zfree = 0;
    stream->opaque = 0;
    if (g_z104_heap_base == 0) {
        g_z104_heap_base = g_gfx_bg_zbuf_scratch_addr;
    }
    z104_alloc_init(g_z104_heap_base);
    stream->in_buf = (s32)z104_alloc_block(0x8000);
    return stream;
}

void *z104_stream_open_at(Z104StreamHeader *stream, s32 heap_base) {
    stream->zalloc = 0;
    stream->zfree = 0;
    stream->opaque = 0;
    z104_alloc_init(heap_base);
    stream->in_buf = (s32)z104_alloc_block(0x8000);
    return stream;
}

void z104_stream_close(Z104StreamHeader *stream, s32 free_self) {
    z104_free_block(stream->in_buf);
    if (free_self & 1) {
        arena_free_intsafe(stream);
    }
}

s32 z104_inflate_buffer(ZStreamCtx *ctx, s32 src_addr, u8 * dst_buf, s32 src_len) {
    
    ctx->src_addr = src_addr;
    ctx->out_cursor = dst_buf;
    ctx->avail_out = 0x8000;
    ctx->z_status = 0;
    ctx->avail_in = 0;
    ctx->eof_flag = 0;
    ctx->total_src_len = src_len;
    ctx->src_rem = src_len;
    ctx->next_out = ctx->out_cursor;
    inflateInit_(ctx, &k_z104_zlib_version_str, 0x38);
    while (1) {
        s32 cond = (g_doortrans_active_flag != 0 && g_n64_sched_si_poll_pending != 0);
        if (cond) {
            task_sleep(1);
            g_n64_sched_si_poll_pending = 0;
        }
        if (ctx->eof_flag != 0) {
            break;
        }
        if (z104_refill_input(ctx) == 0) {
            break;
        }
        ctx->z_status = inflate(ctx, 0);
        z104_advance_output(ctx);
        if (ctx->z_status != 0) {
            break;
        }
    }
    while (ctx->eof_flag == 0) {
        ctx->z_status = inflate(ctx, 4);
        if (z104_advance_output(ctx) == 0) {
            break;
        }
        if (ctx->z_status != 0) {
            break;
        }
    }
    inflateEnd(ctx);
    if (ctx->eof_flag == 0 && ctx->z_status < 2U) {
        ctx->z_status = 0;
    }
    if (ctx->z_status != 0) {
        RE2_BREAK0();
    }
    return ctx->total_out;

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

s32 z104_advance_output(ZStreamCtx *ctx) {
    u8 *next_pos;
    s32 written;

    written = 0x8000 - ctx->avail_out;
    if (written != 0) {
        ctx->avail_out = 0x8000;
        next_pos = ctx->out_cursor + written;
        ctx->out_cursor = next_pos;
        ctx->next_out = next_pos;
    }
    return written;
}

void z104_stream_noop(void) {

}

void *z104_zcalloc(void *opaque, u32 items, u32 size) {
    if ((items << 1) & 1U) {
        items = 0;
    }
    return z104_alloc_block(items * size);
}

void z104_zcfree(s32 opaque, s32 ptr) {
    z104_free_block(ptr);
}
