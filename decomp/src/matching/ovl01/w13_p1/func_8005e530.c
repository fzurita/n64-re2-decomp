typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x19C70];
    u16 f19C70;
} GlobalC76B0;

typedef struct {
    u8 pad0[8];
    s8 f08;
    u8 pad09[3];
    s16 f0C;
    s16 f0E;
    s16 f10;
    u8 pad12[0x6A];
} Eff7C;

typedef struct {
    u8 pad0[6];
    u16 f06;
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x34];
    s32 f1E0;
    s16 f1E4;
    u8 pad1E6[2];
    u8 f1E8;
    u8 f1E9;
    u8 pad1EA[0x2A];
    u32 *f214;
    u8 pad218[0x1C];
    u8 *f234;
} Obj5e530;

extern u8 func_80037780(u32, s32, void *, SVECTOR *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_8005c264(Obj5e530 *);
extern void func_80077adc(u32, void *);
extern s32 func_8008cce4(s32);

extern GlobalC76B0 D_800c76b0;
extern Eff7C D_800ebda8[];

void func_8005e530(Obj5e530 *arg0) {
    SVECTOR sv;
    s16 tbl[2][3] = { { 0, -120, -240 }, { 250, 200, 150 } };
    u8 idx;
    u8 mode;
    u8 *part;
    s32 end_frame;
    u32 flags;

    if (arg0->f1E9 == 1) {
        part = arg0->f234 + 0x1060;
        sv.vx = 0x78;
        mode = D_800c76b0.f19C70 >> 15;
        sv.vy = 0x4B0;
        sv.vz = 0;
        func_80037780(0x01002000, 0, part, &sv);

        idx = func_80037780(0x020C0A00, arg0->f66, part, &sv);
        if (idx < 0xFF) {
            s16 v;
            D_800ebda8[idx].f08 = -10;
            v = tbl[mode][0];
            D_800ebda8[idx].f0E = 600;
            D_800ebda8[idx].f10 = 0;
            D_800ebda8[idx].f0C = v;
        }
        idx = func_80037780(0x020C0A00, arg0->f66, part, &sv);
        if (idx < 0xFF) {
            s16 v;
            D_800ebda8[idx].f08 = -20;
            v = tbl[mode][1];
            D_800ebda8[idx].f0E = 400;
            D_800ebda8[idx].f10 = 100;
            D_800ebda8[idx].f0C = v;
        }
        idx = func_80037780(0x020C0A00, arg0->f66, part, &sv);
        if (idx < 0xFF) {
            s16 v;
            D_800ebda8[idx].f08 = -20;
            v = tbl[mode][1];
            D_800ebda8[idx].f0E = 400;
            D_800ebda8[idx].f10 = -100;
            D_800ebda8[idx].f0C = v;
        }
        idx = func_80037780(0x020C0A00, arg0->f66, part, &sv);
        if (idx < 0xFF) {
            s16 v;
            D_800ebda8[idx].f08 = -40;
            v = tbl[mode][2];
            D_800ebda8[idx].f0E = 250;
            D_800ebda8[idx].f10 = 50;
            D_800ebda8[idx].f0C = v;
        }
        idx = func_80037780(0x020C0A00, arg0->f66, part, &sv);
        if (idx < 0xFF) {
            s16 v;
            D_800ebda8[idx].f08 = -40;
            v = tbl[mode][2];
            D_800ebda8[idx].f0E = 250;
            D_800ebda8[idx].f10 = -50;
            D_800ebda8[idx].f0C = v;
        }
    }

    if (arg0->f1E9 == 8 && func_8008cce4(arg0->f1AA & 0xFFF) == 0) {
        arg0->f06 = 0x100;
        arg0->f1E0 = 0;
        arg0->f1E4 = 0;
    }

    end_frame = 10;
    if (arg0->f1E8 == 12) {
        end_frame = 9;
    }
    if (arg0->f1E9 == end_frame) {
        func_8005c264(arg0);
        func_80052bd0(3, 0);
        func_80052c6c(5, 150, 17);
    }

    flags = *arg0->f214;
    if (flags & 0x100000) {
        func_80077adc((flags & 0xF0000) | 0x01000001, (u8 *)arg0 + 0x28);
    }
}
