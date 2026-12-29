typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect90704;

typedef struct {
    u8 pad0[0x1825C];
    u16 f1825C;
    u8 pad1825E[0xA];
    s32 f18268;
    u8 pad1826C[0x17D0];
    s32 f19A3C;
    u8 pad19A40[0x7BB8];
    s16 f215F8;
    s16 f215FA;
} Sys90704;

typedef struct {
    u8 f00;
    s8 f01;
    u8 f02;
    u8 f03;
    u8 pad04[0x12];
    s8 f16;
    u8 pad17[0x3];
    u8 f1A;
    u8 pad1B[0xD];
    u8 f28;
    u8 f29;
    u8 pad2A[0xA];
    u16 f34;
    u8 pad36[0x4];
    u16 f3A;
    u16 f3C;
    u8 pad3E[0x8];
    u16 f46;
    u8 pad48[0x10];
    s16 f58;
    s16 f5A;
} Menu90704;

typedef struct {
    u8 pad[6];
    u16 f6;
} Map90704;

extern void func_800479c8(s32, void *, s32, s32);
extern void func_8006c070(s32);
extern void func_80077adc(s32, s32);
extern s32 func_800837ac(void *, s32);
extern void func_80090e10(void);
extern void func_8009109c(void);
extern u8 func_80091738(s32, s32);
extern s32 func_80097fd0(void);

extern s32 D_800c52dc;
extern Sys90704 D_800c76b0;
extern s32 D_800e8d94;
extern s32 D_80112784;
extern Menu90704 D_8012bf98;
extern s32 D_8012f5a0;
extern u16 D_8012f8ec[];
extern u8 D_8012f970[];
extern u8 D_8012f988[];
extern Map90704 D_80130cb4[];
extern s32 D_8013a388;

s32 func_80090704(void) {
    Menu90704 *m = &D_8012bf98;
    Sys90704 *sys = &D_800c76b0;
    Rect90704 rect;
    s32 prev;

    m->f16 = 0;
    switch (m->f02) {
    case 0:
        D_8013a388 = D_80112784;
        func_8006c070(0);
        m->f1A = func_80091738(D_800c76b0.f215F8, D_800c76b0.f215FA);
        { s32 a2 = D_8012f8ec[D_80130cb4[m->f1A].f6]; func_800479c8((D_800c52dc + 0x44807) & ~7, &D_8012f5a0, a2, 1); }
        rect.x = 0x1C0;
        rect.y = 0x100;
        rect.w = 0x40;
        rect.h = 0x100;
        m->f02 = 1;
        m->f03 = 0;
        m->f58 = 0;
        m->f5A = 0;
        func_80090e10();
        break;

    case 1:
        if (m->f03++ >= 13) {
            m->f02 = 3;
            m->f03 = 0;
            func_80077adc(0x04090000, 0);
        }
        m->f3C -= 0x16;
        m->f46 -= 0x13;
        m->f34 += 0x15;
        m->f3A += 0x15;
        break;

    case 2:
        if (m->f03++ >= 13) {
            m->f01 = 2;
            m->f02 = 0;
            m->f03 = 0;
        }
        m->f3C += 0x16;
        m->f46 += 0x13;
        m->f34 -= 0x15;
        m->f3A -= 0x15;
        break;

    case 3:
        prev = m->f1A;
        if (m->f29 != 0) {
            if (m->f28 < 10) {
                m->f29 = 0;
            }
            m->f28 -= 4;
        } else {
            if (m->f28 >= 81) {
                m->f29 = 1;
            }
            m->f28 += 4;
        }
        if ((D_800c76b0.f19A3C < 0) && (m->f1A >= 2)) {
            if (sys->f1825C & 0x1000) {
                if ((D_8012f970[m->f1A] >= 2) && (func_800837ac(&D_800e8d94, D_8012f970[m->f1A]) != 0)) {
                    m->f1A = D_8012f970[m->f1A];
                }
            }
            if (sys->f1825C & 0x4000) {
                if ((D_8012f988[m->f1A] >= 2) && (func_800837ac(&D_800e8d94, D_8012f988[m->f1A]) != 0)) {
                    m->f1A = D_8012f988[m->f1A];
                }
            }
            if (prev != m->f1A) {
                m->f02 = 4;
                func_80077adc(0x04040000, 0);
            }
        }
        if (sys->f18268 & 0x2000) {
            m->f02 = 2;
            func_80077adc(0x04050000, 0);
            func_8006c070(D_8013a388);
        }
        if (m->f02 == 3) {
            func_8009109c();
        }
        break;

    case 4:
        { s32 a2 = D_8012f8ec[D_80130cb4[m->f1A].f6]; func_800479c8((D_800c52dc + 0x44807) & ~7, &D_8012f5a0, a2, 1); }
        rect.x = 0x1C0;
        rect.y = 0x100;
        rect.w = 0x40;
        rect.h = 0x100;
        func_80090e10();
        m->f28 = 4;
        m->f29 = 0;
        m->f02 = 3;
        break;
    }
    return func_80097fd0();
}
