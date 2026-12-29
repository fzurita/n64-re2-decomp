#include "types.h"

typedef struct {
    void *next_in;
    u32 avail_in;
    u8 pad[0x3c];
    u32 src;
    u32 rem;
    void *buf;
} ZCtx472c;

extern void *memcpy(void *, const void *, u32);
extern void func_800888ec(u32, void *, u32);

u32 func_8000472c(ZCtx472c *ctx) {
    if (ctx->avail_in == 0) {
        ctx->next_in = ctx->buf;
        if (ctx->rem > 0x8000U) {
            if (ctx->src & 0x30000000) {
                func_800888ec(ctx->src, ctx->buf, 0x8000);
            } else {
                memcpy(ctx->buf, (void *)ctx->src, 0x8000);
            }
            ctx->avail_in = 0x8000;
            ctx->src += 0x8000;
            ctx->rem -= 0x8000;
        } else {
            if (ctx->src & 0x30000000) {
                func_800888ec(ctx->src, ctx->buf, ctx->rem + (ctx->rem & 1));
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
