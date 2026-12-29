/* boot/app/zlib_stream.c (9 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"
#include "re2_debug.h"

#define ZLIB_IN_BUF_SIZE_U   0x8000U
#define ZLIB_ROM_ADDR_MASK   0x30000000
#define ZLIB_FLUSH_NONE      0
#define ZLIB_FLUSH_FINISH    4
#define ZLIB_STATUS_OK_LIMIT 2U

typedef struct ZlibStreamHeader { u8 pad_0[0x20]; s32 zalloc; s32 zfree; s32 opaque; u8 pad_1[0x20]; s32 in_buf; } ZlibStreamHeader;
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
} ZlibInputStream;

extern s32 g_zlib_heap_base;
extern s32 g_gfx_bg_zbuf_scratch_addr;
extern u8 k_zlib_version_str;
extern s32 g_doortrans_active_flag;
extern u32 g_n64_sched_si_poll_pending;

extern s32 zlib_alloc_init();
extern void *zlib_alloc_block(u32);
extern s32 zlib_free_block();
extern void arena_free_intsafe();
extern s32 inflateInit_(ZStreamCtx *, u8 *, s32);
extern void task_sleep(s32);
extern u32 inflate(ZStreamCtx *, s32);
extern void inflateEnd(ZStreamCtx *);
extern void *memcpy(void *, const void *, u32);
extern void romdma_read_sync_swapped_args(u32, void *, u32);
u32 zlib_refill_input(ZlibInputStream *ctx);
s32 zlib_advance_output(ZStreamCtx *ctx);

void *zlib_stream_open_default(ZlibStreamHeader *stream) {
    stream->zalloc = 0;
    stream->zfree = 0;
    stream->opaque = 0;
    if (g_zlib_heap_base == 0) {
        g_zlib_heap_base = g_gfx_bg_zbuf_scratch_addr;
    }
    zlib_alloc_init(g_zlib_heap_base);
    stream->in_buf = (s32)zlib_alloc_block(ZLIB_IN_BUF_SIZE);
    return stream;
}

void *zlib_stream_open_at(ZlibStreamHeader *stream, s32 heap_base) {
    stream->zalloc = 0;
    stream->zfree = 0;
    stream->opaque = 0;
    zlib_alloc_init(heap_base);
    stream->in_buf = (s32)zlib_alloc_block(ZLIB_IN_BUF_SIZE);
    return stream;
}

void zlib_stream_close(ZlibStreamHeader *stream, s32 free_self) {
    zlib_free_block(stream->in_buf);
    if (free_self & 1) {
        arena_free_intsafe(stream);
    }
}

s32 zlib_inflate_buffer(ZStreamCtx *ctx, s32 src_addr, u8 * dst_buf, s32 src_len) {
    
    ctx->src_addr = src_addr;
    ctx->out_cursor = dst_buf;
    ctx->avail_out = ZLIB_IN_BUF_SIZE;
    ctx->z_status = 0;
    ctx->avail_in = 0;
    ctx->eof_flag = 0;
    ctx->total_src_len = src_len;
    ctx->src_rem = src_len;
    ctx->next_out = ctx->out_cursor;
    inflateInit_(ctx, &k_zlib_version_str, ZLIB_ZSTREAM_SIZE);
    while (1) {
        s32 cond = (g_doortrans_active_flag != 0 && g_n64_sched_si_poll_pending != 0);
        if (cond) {
            task_sleep(1);
            g_n64_sched_si_poll_pending = 0;
        }
        if (ctx->eof_flag != 0) {
            break;
        }
        if (zlib_refill_input(ctx) == 0) {
            break;
        }
        ctx->z_status = inflate(ctx, ZLIB_FLUSH_NONE);
        zlib_advance_output(ctx);
        if (ctx->z_status != 0) {
            break;
        }
    }
    while (ctx->eof_flag == 0) {
        ctx->z_status = inflate(ctx, ZLIB_FLUSH_FINISH);
        if (zlib_advance_output(ctx) == 0) {
            break;
        }
        if (ctx->z_status != 0) {
            break;
        }
    }
    inflateEnd(ctx);
    if (ctx->eof_flag == 0 && ctx->z_status < ZLIB_STATUS_OK_LIMIT) {
        ctx->z_status = 0;
    }
    if (ctx->z_status != 0) {
        RE2_BREAK0();
    }
    return ctx->total_out;

}

u32 zlib_refill_input(ZlibInputStream *ctx) {
    if (ctx->avail_in == 0) {
        ctx->next_in = ctx->buf;
        if (ctx->rem > ZLIB_IN_BUF_SIZE_U) {
            if (ctx->src & ZLIB_ROM_ADDR_MASK) {
                romdma_read_sync_swapped_args(ctx->src, ctx->buf, ZLIB_IN_BUF_SIZE);
            } else {
                memcpy(ctx->buf, (void *)ctx->src, ZLIB_IN_BUF_SIZE);
            }
            ctx->avail_in = ZLIB_IN_BUF_SIZE;
            ctx->src += ZLIB_IN_BUF_SIZE;
            ctx->rem -= ZLIB_IN_BUF_SIZE;
        } else {
            if (ctx->src & ZLIB_ROM_ADDR_MASK) {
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

s32 zlib_advance_output(ZStreamCtx *ctx) {
    u8 *next_pos;
    s32 written;

    written = ZLIB_IN_BUF_SIZE - ctx->avail_out;
    if (written != 0) {
        ctx->avail_out = ZLIB_IN_BUF_SIZE;
        next_pos = ctx->out_cursor + written;
        ctx->out_cursor = next_pos;
        ctx->next_out = next_pos;
    }
    return written;
}

void zlib_stream_noop(void) {

}

void *zlib_zcalloc(void *opaque, u32 items, u32 size) {
    if ((items << 1) & 1U) {
        items = 0;
    }
    return zlib_alloc_block(items * size);
}

void zlib_zcfree(s32 opaque, s32 ptr) {
    zlib_free_block(ptr);
}
