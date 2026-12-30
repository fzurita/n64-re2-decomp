/* boot/app/zlib_stream.c (9 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"
#include "re2_types.h"
#include "re2_debug.h"

#define ZLIB_IN_BUF_SIZE_U   0x8000U
#define ZLIB_ROM_ADDR_MASK   0x30000000
#define ZLIB_FLUSH_NONE      0
#define ZLIB_FLUSH_FINISH    4
#define ZLIB_STATUS_OK_LIMIT 2U

extern s32 g_zlib_heap_base;
extern s32 g_gfx_bg_zbuf_scratch_addr;
extern u8 k_zlib_version_str;
extern s32 g_doortrans_active_flag;
extern u32 g_n64_sched_si_poll_pending;

extern void zlib_alloc_init(s32);
extern void *zlib_alloc_block(u32);
extern void zlib_free_block(void *);
extern void arena_free_intsafe(void *);
extern s32 inflateInit_(Re2ZlibStream *, u8 *, s32);
extern void task_sleep(s32);
extern u32 inflate(Re2ZlibStream *, s32);
extern void inflateEnd(Re2ZlibStream *);
#ifdef __SIZE_TYPE__
extern void *memcpy(void *, const void *, __SIZE_TYPE__);
#else
extern void *memcpy(void *, const void *, u32);
#endif
extern void romdma_read_sync_swapped_args(u32, void *, u32);

u32 zlib_refill_input(Re2ZlibStream *ctx);
s32 zlib_advance_output(Re2ZlibStream *ctx);

void *zlib_stream_open_default(Re2ZlibStream *stream) {
    RE2_PTR_SET(stream->zalloc, void, NULL);
    RE2_PTR_SET(stream->zfree, void, NULL);
    RE2_PTR_SET(stream->opaque, void, NULL);
    if (g_zlib_heap_base == 0) {
        g_zlib_heap_base = g_gfx_bg_zbuf_scratch_addr;
    }
    zlib_alloc_init(g_zlib_heap_base);
    RE2_PTR_SET(stream->in_buf, void, zlib_alloc_block(ZLIB_IN_BUF_SIZE));
    return stream;
}

void *zlib_stream_open_at(Re2ZlibStream *stream, s32 heap_base) {
    RE2_PTR_SET(stream->zalloc, void, NULL);
    RE2_PTR_SET(stream->zfree, void, NULL);
    RE2_PTR_SET(stream->opaque, void, NULL);
    zlib_alloc_init(heap_base);
    RE2_PTR_SET(stream->in_buf, void, zlib_alloc_block(ZLIB_IN_BUF_SIZE));
    return stream;
}

void zlib_stream_close(Re2ZlibStream *stream, s32 free_self) {
    zlib_free_block(RE2_PTR_GET(stream->in_buf, void));
    if (free_self & 1) {
        arena_free_intsafe(stream);
    }
}

s32 zlib_inflate_buffer(Re2ZlibStream *ctx, u32 src_addr, u8 *dst_buf, s32 src_len) {
    ctx->src_addr = src_addr;
    RE2_PTR_SET(ctx->out_cursor, u8, dst_buf);
    ctx->avail_out = ZLIB_IN_BUF_SIZE;
    ctx->z_status = 0;
    ctx->avail_in = 0;
    ctx->eof_flag = 0;
    ctx->total_src_len = src_len;
    ctx->src_rem = src_len;
    RE2_PTR_SET(ctx->next_out, u8, RE2_PTR_GET(ctx->out_cursor, u8));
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

u32 zlib_refill_input(Re2ZlibStream *ctx) {
    if (ctx->avail_in == 0) {
        RE2_PTR_SET(ctx->next_in, u8, RE2_PTR_GET(ctx->in_buf, void));
        if (ctx->src_rem > ZLIB_IN_BUF_SIZE_U) {
            if (ctx->src_addr & ZLIB_ROM_ADDR_MASK) {
                romdma_read_sync_swapped_args(ctx->src_addr, RE2_PTR_GET(ctx->in_buf, void), ZLIB_IN_BUF_SIZE);
            } else {
                memcpy(RE2_PTR_GET(ctx->in_buf, void), RE2_PTR(void, ctx->src_addr), ZLIB_IN_BUF_SIZE);
            }
            ctx->avail_in = ZLIB_IN_BUF_SIZE;
            ctx->src_addr += ZLIB_IN_BUF_SIZE;
            ctx->src_rem -= ZLIB_IN_BUF_SIZE;
        } else {
            if (ctx->src_addr & ZLIB_ROM_ADDR_MASK) {
                romdma_read_sync_swapped_args(ctx->src_addr, RE2_PTR_GET(ctx->in_buf, void), ctx->src_rem + (ctx->src_rem & 1));
            } else {
                memcpy(RE2_PTR_GET(ctx->in_buf, void), RE2_PTR(void, ctx->src_addr), ctx->src_rem + (ctx->src_rem & 1));
            }
            ctx->avail_in = ctx->src_rem;
            ctx->src_addr += ctx->src_rem;
            ctx->src_rem = 0;
        }
    }
    return ctx->avail_in;
}

s32 zlib_advance_output(Re2ZlibStream *ctx) {
    u8 *next_pos;
    s32 written;

    written = ZLIB_IN_BUF_SIZE - ctx->avail_out;
    if (written != 0) {
        ctx->avail_out = ZLIB_IN_BUF_SIZE;
        next_pos = RE2_PTR_GET(ctx->out_cursor, u8) + written;
        RE2_PTR_SET(ctx->out_cursor, u8, next_pos);
        RE2_PTR_SET(ctx->next_out, u8, next_pos);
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

void zlib_zcfree(void *opaque, void *ptr) {
    zlib_free_block(ptr);
}
