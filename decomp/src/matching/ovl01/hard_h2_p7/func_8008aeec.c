typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad0[0x1E8];
    u8 f1e8;
    u8 f1e9;
    u8 pad1[0x214 - 0x1EA];
    void *f214;
} S8aeec;

s32 func_8008aeec(S8aeec *arg0, u8 *arg1) {
    u8 *ent = arg1;
    u32 v;
    u32 cnt;
    u8 *base;
    u8 old;

    ent += arg0->f1e8 * 4;
    v = *(u32 *)ent;
    cnt = v & 0xFFFF;
    base = arg1 + (v >> 16);
    old = arg0->f1e9;
    ent = base + old * 4;
    arg0->f214 = ent;
    if (++arg0->f1e9 >= cnt) {
        arg0->f1e9 = 0;
        return 1;
    }
    return 0;
}
