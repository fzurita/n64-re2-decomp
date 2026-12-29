typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 a[0x2800];
    u8 b[0xA000];
    u8 *p0;
    u8 *p1;
    u8 buf[0x800];
    u8 *p2;
    u8 flags;
} Work4afbc;

extern void func_8004b0a8(Work4afbc *);
extern void func_8004c4a0(Work4afbc *);
extern void func_8004c910(u8 *);

extern Work4afbc D_800fe288;
extern u32 D_800fe278;
extern u32 D_800fe27c;
extern u32 D_800fe280;

void func_8004afbc(void) {
    Work4afbc *w = &D_800fe288;
    u32 cnt;
    u8 *p;
    u8 *end;
    u32 sz;

    if (w->flags & 0x80) {
        func_8004b0a8(w);
    }
    func_8004c4a0(w);
    sz = 20;
    p = w->a;
    end = w->p0;
    cnt = (u32)(end - p) / sz;
    if (D_800fe27c < cnt) {
        D_800fe27c = cnt;
    }
    p = w->b;
    end = w->p1;
    cnt = (u32)(end - p) / sz;
    if (D_800fe280 < cnt) {
        D_800fe280 = cnt;
    }
    p = w->buf;
    end = w->p2;
    cnt = (u32)(end - p);
    if (D_800fe278 < cnt) {
        D_800fe278 = cnt;
    }
    func_8004c910(p);
}
