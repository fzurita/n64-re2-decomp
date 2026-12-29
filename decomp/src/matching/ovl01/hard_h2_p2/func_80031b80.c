typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef struct { s32 count; u8 pad4[4]; u8 *items; u8 padC[4]; } Group;
typedef struct { u8 pad0[4]; s32 count; Group *groups; } Header;
typedef struct { u8 pad0[0x48]; s32 f48; Header *f4C; } Arg31b80;
s32 func_80031b80(Arg31b80 *arg0, s32 arg1) {
    s32 total = 0;
    s16 off = 0;
    Header *hdr = arg0->f4C;
    s32 n = hdr->count;
    Group *g = hdr->groups;
    for (;;) {
        u8 *it;
        if (--n == -1) break;
        it = g->items;
        if (it != 0) {
            s32 m = g->count;
            m--;
            while (m != -1) {
                s32 v;
                *(s16 *)(it + 0xC) = off;
                v = *(s16 *)(it + 0xE);
                do { it += 0x10; } while (0);
                m--;
                total += v;
                off += v;
            }
        }
        g++;
    }
    if (total > 0) {
        arg1 = (arg1 + 7) & ~7;
        arg0->f48 = arg1;
        arg1 += total * 0x10;
    } else {
        arg0->f48 = 0;
    }
    return arg1;
}