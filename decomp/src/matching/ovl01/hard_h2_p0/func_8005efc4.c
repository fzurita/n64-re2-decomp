typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 x, y, z, pad;
} SVEC;

typedef struct {
    u8 pad00[0x1E9];
    u8 f1E9;
    u8 pad1EA[0x4A];
    u8 *f234;
} Obj;

typedef struct {
    u8 pad00[0x19AE6];
    u16 f19AE6;
} GlobalC76B0;

extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, SVEC *);
extern void func_80037c50(s32, s32, void *, SVEC *, SVEC *);
extern void func_8005d700(Obj *);
extern GlobalC76B0 D_800c76b0;

void func_8005efc4(Obj *arg0) {
    SVEC sp18;
    SVEC sp20;
    u8 *p;
    u8 m;

    if ((u8)(arg0->f1E9 % 3) == 1) {
        p = arg0->f234 + 0x1060;
        sp18.x = -200;
        sp18.y = 1230;
        sp18.z = 0;
        sp20.x = 0;
        sp20.y = -200;
        sp20.z = 1024;
        func_80037780(0x01001000, 0, p, &sp18);
        func_80037780(0x030C0A00, 0, p, &sp18);
        sp18.x = -150;
        sp18.y = 1490;
        func_80037c50(0x01075000, 0, p, &sp18, &sp20);
        func_8005d700(arg0);
    }
    m = arg0->f1E9 % 6;
    if (m == 1) {
        u8 *p2 = arg0->f234;
        sp18.x = -200;
        sp18.y = 400;
        sp18.z = 0;
        func_80037780(0x030C1200, 0, p2 + 0x1060, &sp18);
        if ((u8)(arg0->f1E9 % 6) == m) {
            u8 *p3;
            p3 = arg0->f234;
            sp18.y = 130;
            sp18.x = -200;
            sp18.z = 20;
            {
                u32 rnd = (u8)func_80033604();
                u16 v = D_800c76b0.f19AE6;
                u32 off = (u8)(rnd % 10) * 20 + 0xA00;
                func_80037780(0x02010A00, (s16)(v + off), p3 + 0x1060, &sp18);
            }
        }
    }
}
