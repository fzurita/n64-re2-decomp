typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef union {
    s32 w;
    struct { s16 hi, lo; } h;
} WordHalf;

typedef struct {
    u8 pad0[0x19AA8];
    WordHalf f19AA8;
    s32 f19AAC;
    WordHalf f19AB0;
    u8 pad19AB4[0x7EAE];
    u8 f21962;
} GlobalC76B0;

extern void func_80032b5c();
extern s16 func_80032d14();
extern void func_80032dbc();
extern void func_800334c8();
extern u32 func_80033604(void);
extern void func_80033680();
extern void func_80035b84();
extern void func_80037780();
extern void func_80038e98();
extern void func_80077d18();
extern s32 func_80089d54();
extern GlobalC76B0 D_800c76b0;

void ovl11_8016aa90(u8 *arg0, s32 arg1, s32 arg2) {
    u8 sp10[2] = { 1, 2 };
    u8 *p;
    SVECTOR sp18;
    SVECTOR *sp18p;
    u8 one;

    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        s16 dir;

        *(s8 *)(arg0 + 0x206) = func_80033604() & 1;
        *(u16 *)(arg0 + 0x2B6) &= 0xFFFB;
        if (*(s8 *)(arg0 + 0x206) != 0) {
            *(u16 *)(arg0 + 0x2B6) |= 4;
        }
        p = *(u8 **)(arg0 + 0x234) + 0xBC0;
        *(s32 *)(arg0 + 0x1E8) = (sp10[*(s8 *)(arg0 + 0x206)] << 24) + (*(s8 *)(arg0 + 0x206) * 0xA0000) + 0x300;
        one = 1;
        *(u8 *)(arg0 + 6) = one;
        *(u8 *)(arg0 + 0x26F) |= 0x80;
        sp18.vx = *(s16 *)(p + 0x1E);
        sp18.vy = *(s16 *)(p + 0x22) + 0x12C;
        sp18.vz = *(s16 *)(p + 0x26);
        p = *(u8 **)(arg0 + 0x234);
        p += 0x38;
        sp18p = &sp18;
        func_80037780(0x1F40, *(s16 *)(arg0 + 0x66), p, sp18p);
        dir = func_80032d14(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32), D_800c76b0.f19AA8.h.lo, D_800c76b0.f19AB0.h.lo);
        sp18.vy -= 0x190;
        func_80037780(0x08001B58, dir, p, sp18p);
        func_80037780(0x00021F40, *(s16 *)(arg0 + 0x66), p, sp18p);
        *(u8 *)(arg0 + 0x25C) = one;
        {
            u8 *base = *(u8 **)(arg0 + 0x234);
            u32 flags = *(u32 *)(base + 0xBC0);
            p = base + 0xBC0;
            if (D_800c76b0.f21962 & 8) {
                flags |= 0x4A;
            }
            *(u32 *)(base + 0xBC0) = flags;
            *(s16 *)(p + 0x130) = dir + 0x800;
            *(s16 *)(p + 0x134) = 0x190;
            *(s16 *)(p + 0x132) = -0x64;
            *(s16 *)(p + 0x136) = 0xA;
            *(s16 *)(p + 0x138) = 0;
            *(s16 *)(p + 0x13C) = -0x32;
            *(s32 *)(p + 0x60) = 0x00101040;
            func_80038e98(5, 3, base + 0xBF8);
        }
        p = *(u8 **)(arg0 + 0x234);
        *(s32 *)(p + 0x130) = 0x40;
        *(s32 *)(p + 0x134) = 0x00101010;
        *(u32 *)(p + 0) |= 0x80;
        func_80077d18(2, arg0);
        func_80035b84(arg0);
        *(s16 *)(arg0 + 0x1E0) = 0xB;
        if (func_80033604() & 1) {
            *(u8 *)(arg0 + 6) = 3;
            if (((u32)arg0 << 1) & 1U) { ((void **)p)[0] = sp18p; ((void **)p)[1] = sp18p; ((void **)p)[2] = sp18p; ((void **)p)[3] = sp18p; ((void **)p)[4] = sp18p; ((void **)p)[5] = sp18p; ((void **)p)[6] = sp18p; ((void **)p)[7] = sp18p; ((void **)p)[8] = sp18p; ((void **)p)[9] = sp18p; ((void **)p)[10] = sp18p; ((void **)p)[11] = sp18p; ((void **)p)[12] = sp18p; ((void **)p)[13] = sp18p; ((void **)p)[14] = sp18p; ((void **)p)[15] = sp18p; ((void **)p)[16] = sp18p; ((void **)p)[17] = sp18p; ((void **)p)[18] = sp18p; ((void **)p)[19] = sp18p; ((void **)p)[20] = sp18p; ((void **)p)[21] = sp18p; ((void **)p)[22] = sp18p; ((void **)p)[23] = sp18p; ((void **)p)[24] = sp18p; ((void **)p)[25] = sp18p; ((void **)p)[26] = sp18p; ((void **)p)[27] = sp18p; ((void **)p)[28] = sp18p; ((void **)p)[29] = sp18p; ((void **)p)[30] = sp18p; ((void **)p)[31] = sp18p; ((void **)p)[32] = sp18p; ((void **)p)[33] = sp18p; ((void **)p)[34] = sp18p; p[256] = one; p[257] = one; p[258] = one; p[259] = one; p[260] = one; p[261] = one; p[262] = one; p[263] = one; p[264] = one; p[265] = one; p[266] = one; p[267] = one; p[268] = one; p[269] = one; p[270] = one; p[271] = one; p[272] = one; p[273] = one; p[274] = one; p[275] = one; p[276] = one; p[277] = one; p[278] = one; p[279] = one; p[280] = one; p[281] = one; p[282] = one; p[283] = one; p[284] = one; p[285] = one; p[286] = one; p[287] = one; p[288] = one; p[289] = one; p[290] = one; p[291] = one; p[292] = one; p[293] = one; p[294] = one; p[295] = one; p[296] = one; p[297] = one; p[298] = one; p[299] = one; p[300] = one; p[301] = one; p[302] = one; p[303] = one; p[304] = one; p[305] = one; p[306] = one; p[307] = one; p[308] = one; p[309] = one; p[310] = one; p[311] = one; p[312] = one; p[313] = one; p[314] = one; p[315] = one; p[316] = one; p[317] = one; p[318] = one; p[319] = one; p[320] = one; one = 2; }
            break;
        }
    }
    case 1:
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x100);
        if (*(u8 *)(arg0 + 0x1EA) == 0) {
            func_80033680(arg0, 0, 1);
        }
        break;
    case 2:
        *(s32 *)(arg0 + 4) = 0x07000000;
        break;
    case 3:
        *(u8 *)(arg0 + 6) = 4;
        *(s32 *)(arg0 + 0x1E8) = (*(u8 *)(arg0 + 0x2B4) << 24) + 0xF00;
        *(s16 *)(arg0 + 0x1F4) = (func_80033604() & 0x3F) + 0x1E;
    case 4:
        if (--*(s16 *)(arg0 + 0x1F4) == -1) {
            *(u8 *)(arg0 + 6) = 1;
            *(s32 *)(arg0 + 0x1E8) = 0x01000F00;
            *(u16 *)(arg0 + 0x2B6) &= 0xFFFB;
        }
        func_80032dbc(arg0, *(s16 *)(arg0 + 0x260), *(s16 *)(arg0 + 0x262), 8);
        func_800334c8(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0);
        func_80089d54(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0x100);
        func_80032b5c(arg0, 0);
        break;
    }
}
