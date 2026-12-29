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
} SVECTOR6;

typedef struct {
    u32 f00;
    u8 pad04[0x12C];
    u32 f130;
    u32 f134;
} ModelPart;

typedef struct {
    u8 pad0[4];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } rno;
    u8 pad8[0x20];
    s32 f28;
    u8 pad2C[0x3A];
    u16 f66;
    u8 pad68[0x180];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u16 f1F4;
    u8 pad1F6[0x11];
    s8 f207;
    u8 pad208[0x2C];
    s32 f234;
    u8 pad238[0x24];
    u8 f25C;
} Work11b;

extern void func_8003331c(Work11b *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(s32, s32, s32, SVECTOR6 *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_80077adc(s32, s32 *);
extern s32 func_80089d54(Work11b *, s32, s32, s32);

void ovl11_8016cb84(Work11b *arg0, s32 arg1, s32 arg2) {
    SVECTOR6 vec;
    u8 tbl[2] = { 0xD, 0xF };

    switch (arg0->rno.b.b2) {
    case 0:
        {
            u8 t = tbl[arg0->rno.b.b1];
            arg0->rno.b.b2 = 1;
            arg0->f1F4 = 0x800;
            arg0->f1E8.w = (t << 24) + 0xF00;
        }
        if (arg0->rno.b.b1 & 1) {
            arg0->f1F4 = 0;
        }
        arg0->f25C |= 1;
        func_80077adc(0x04030001, &arg0->f28);
        arg0->f25C |= 0x12;
        func_80052d10(0x21, 0x32, 0x96, 0);
        func_80052c6c(8, 0xFA, 0x21);
        func_80052bd0(0x32, 0x41);
        func_80052c6c(6, 0xFA, 0x4B);
        func_80052c6c(6, 0xFA, 0x56);
        func_80052c6c(6, 0xFA, 0x73);
        func_80052d10(0x5A, 0xFA, 0, 0x79);
    case 1:
        arg0->f66 += arg0->f1F4;
        func_8003331c(arg0, arg1, arg2, 0);
        arg0->f66 -= arg0->f1F4;
        arg0->rno.b.b2 += func_80089d54(arg0, arg1, arg2, 0x100);
        if (arg0->f1E8.b.b1 >= 0x29 && arg0->f1E8.b.b1 < 0x63 && !(arg0->f1E8.b.b1 & 1)) {
            s32 p = arg0->f234;
            s32 a0;
            vec.vx = 0;
            vec.vy = 0;
            vec.vz = 0;
            a0 = ((func_80033604() & 0xFF) << 3) + 0xBD0;
            func_80037780(a0, (func_80033604() & 0xFF) << 4, p + 0xBF8, &vec);
        }
        if (arg0->f1E8.b.b1 >= 0x64 && arg0->f1E8.b.b1 < 0x69) {
            s32 p = arg0->f234;
            ModelPart *mp;
            vec.vx = 0;
            vec.vy = 0;
            vec.vz = 0;
            func_80037780(0x17D0, (func_80033604() & 0xFF) << 4, p + 0xBF8, &vec);
            p = arg0->f234;
            vec.vx = 0;
            vec.vy = 0;
            vec.vz = 0;
            func_80037780(0x1BD0, (func_80033604() & 0xFF) << 4, p + 0xBF8, &vec);
            mp = (ModelPart *)((u8 *)arg0->f234 + 0xBC0);
            mp->f00 |= 0x80;
            mp->f130 = 0x40;
            mp->f134 = 0x00202030;
            mp = (ModelPart *)arg0->f234;
            mp->f130 = 0x80;
            mp->f134 = 0x00101030;
            mp->f00 |= 0x80;
        }
        break;
    case 2:
        arg0->rno.b.b2 = 3;
        arg0->f1E8.b.b1 = 0;
        arg0->f1F2 = -0x8000;
        arg0->f1E8.b.b0++;
    case 3:
        arg0->f1E8.b.b2 = 10;
        arg0->rno.b.b2 += func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    case 4:
        arg0->rno.b.b2 = 5;
        arg0->f207 = (func_80033604() & 0x1F) + 3;
    case 5:
        arg0->f207--;
        if (arg0->f207 == -1) {
            arg0->rno.b.b2 = 3;
        }
        break;
    case 6:
        arg0->rno.w = 0x07000000;
        break;
    }
}
