typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct { s16 x, y, z; } SVEC3;
typedef struct { u8 pad0[6]; u16 f06; } Sub1A4;
typedef struct { u8 pad0[4]; s32 f04; s32 f08; } Sub258;
typedef struct { u8 pad0[0x1C]; s32 x, y, z; u8 pad28[0x178 - 0x28]; } Part178;
typedef struct { u8 pad0[0x1A4]; Sub1A4 *f1A4; u8 pad1A8[0x234 - 0x1A8]; Part178 *f234; u8 pad238[0x258 - 0x238]; Sub258 *f258; } Obj66554;
typedef struct { s16 w; s16 frame; } BlendEnt;
typedef struct { u8 pad0[8]; s16 pad8; u16 count; BlendEnt ent[1]; } BlendHdr;
typedef struct { u8 pad0[0x110]; u8 f110; u8 pad111[0xF]; BlendHdr *f120; } Arg1_66554;

void func_80066554(Obj66554 *arg0, Arg1_66554 *arg1) {
    Sub258 *s258 = arg0->f258;
    Part178 *parts = arg0->f234;
    u32 num = arg0->f1A4->f06;
    u8 *anim = (u8 *)((u32)s258->f04 + (u32)s258);
    BlendHdr *hdr = arg1->f120;
    s32 i;
    s32 cnt;
    s32 bidx = 1;
    s32 stride;
    s32 pad[2];

    if ((u32)(arg1->f110 + 1) < num) {
        SVEC3 *src = (SVEC3 *)anim;
        Part178 *dst = &parts[1];
        s32 j = 1;
        i = num - 1;
        while (--i != -1) {
            dst->x = src[j].x;
            dst->y = src[j].y;
            dst->z = src[j].z;
            dst++;
            j++;
        }
    }

    cnt = hdr->count;
    stride = s258->f08;
    do {
        BlendEnt *be = (BlendEnt *)((u8 *)hdr + (bidx << 2) + 8);
        s32 w = be->w;
        s32 invw = 0x1000 - w;
        s16 *frame_data = (s16 *)(anim + stride * be->frame);
        Part178 *dst = &parts[1];
        s32 idx;
        i = num - 1;
        idx = 3;
        while (1) {
                        s16 *fp;
            s32 px, py, pz, bx, by, bz;
            s16 vx, vy, vz;
            if (--i == -1) break;
            fp = &frame_data[idx];
            px = dst->x * invw;
            vx = *fp++;
            bx = vx * w;
            py = dst->y * invw;
            vy = *fp++;
            by = vy * w;
            pz = dst->z * invw;
            vz = *fp;
            idx += 3;
            dst->x = (px + bx) >> 12;
            bz = vz * w;
            dst->y = (py + by) >> 12;
            dst->z = (pz + bz) >> 12;
            dst++;
        }
        bidx++;
    } while (--cnt != 0);
}
