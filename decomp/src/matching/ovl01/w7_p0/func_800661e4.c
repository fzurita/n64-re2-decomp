typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct { u8 pad0[4]; s32 count; } Sub_C4;
typedef struct {
    u8 pad0[0xC4]; Sub_C4 *fC4; u8 padC8[0x16C];
    u8 *f234; u8 pad238[0x20]; u32 *f258;
} Obj_661e4;
typedef struct { s32 f0; s32 f4; s32 count; } Chunk_661e4;
void func_800661e4(Obj_661e4 *arg0, u32 *arg1) {
    u32 *hdr = arg1;
    arg0->f258 = arg1;
    if (arg1 != NULL && *arg1 != 0) {
        void **slot;
        s32 n;
        s32 bit = 0;
        arg1 += 3;
        slot = (void **)(arg0->f234 + 0x120);
        n = arg0->fC4->count;
        do {
            u32 mask = 1U << bit;
            *slot = NULL;
            if (*hdr & mask) {
                s32 cnt;
                s32 j;
                u16 *p0;
                u16 *p1;
                *slot = arg1;
                cnt = ((Chunk_661e4 *)arg1)->count;
                p0 = (u16 *)((u8 *)arg1 + 0xC);
                p1 = (u16 *)((u8 *)arg1 + 0xE);
                j = cnt;
                while (1) {
                    u16 tmp;
                    j--;
                    if (j == -1) break;
                    tmp = *p0;
                    *p0 = *p1;
                    *p1 = tmp;
                    p1 += 2;
                    p0 += 2;
                }
                arg1 = (u32 *)((u8 *)arg1 + (cnt * 4 + 0xC));
            }
            slot += 0x5E;
            n--;
            bit++;
        } while (n != 0);
    }
}
