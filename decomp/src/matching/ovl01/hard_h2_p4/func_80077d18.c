typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct {
    s32 f00;
    u8 pad04[0x24];
    s32 f28;
    s32 f2C;
    s32 f30;
} Obj;

typedef union {
    s32 w;
    u8 b[4];
} SndEntry;

typedef struct {
    u8 f00;
    u8 f01;
} SndSlot;

typedef struct {
    u8 f00;
    u8 f01;
    u8 pad02[2];
    s16 f04;
    s16 f06;
    s16 f08;
    u8 pad0A[8];
    s16 f12;
    f32 f14;
    f32 f18;
    f32 f1C;
    s16 f20;
    u8 pad22[2];
} SndCh;

extern u8 func_800787dc(s32, s32);
extern s8 D_80119eab;
extern SndEntry *D_80119ed8;
extern SndSlot D_80119efc[];
extern SndCh D_80119f2c[];
extern u8 D_8011a28e;

void func_80077d18(u8 arg0, Obj *arg1) {
    SndEntry *p;
    s32 ch;
    s32 pri;
    s32 vol;
    u32 pan;
    u32 cnt;
    u32 attr;

    if (arg1->f00 & 0x2000) {
        arg0 += 0x10;
    }
    vol = 3;
    if (D_80119ed8 == 0) {
        return;
    }
    p = &D_80119ed8[arg0];
    if (p->w == -1) {
        return;
    }
    if (D_80119eab == -1) {
        return;
    }
    if (p->b[0] & 0x80) {
        vol = p->b[0] & 0x7F;
    }
    ch = p->b[3] & 0x1F;
    pri = p->b[2] & 0xF;
    if (func_800787dc(ch, pri) != 0) {
        return;
    }
    attr = p->b[1];
    pan = p->b[2];
    cnt = p->b[3];
    D_80119efc[ch].f00 = pri & 7;
    D_80119efc[ch].f01 = ch;
    {
        SndCh *c = (SndCh *)((u32)(ch * 0x24) + (u32)D_80119f2c);
        c->f00 = 1;
        c->f01 = arg0;
        c->f04 = vol;
        pan >>= 4;
        cnt >>= 5;
        attr &= 0x7F;
        c->f06 = attr;
        c->f08 = pan;
        c->f14 = (f32)arg1->f28;
        c->f18 = (f32)arg1->f2C;
        c->f1C = (f32)arg1->f30;
        c->f12 = 1;
        if (D_8011a28e != 0) {
            c->f20 = 1;
        } else {
            c->f20 = 0;
        }
    }
    while (cnt != 0) {
        cnt--;
        ch++;
        D_80119efc[ch].f00 = pri & 7;
        D_80119efc[ch].f01 = ch;
        pan++;
        if (D_8011a28e != 0) {
            D_80119f2c[ch].f20 = 1;
        } else {
            D_80119f2c[ch].f20 = 0;
        }
        D_80119f2c[ch].f01 = arg0;
        D_80119f2c[ch].f00 = 1;
        D_80119f2c[ch].f04 = vol;
        D_80119f2c[ch].f06 = attr;
        D_80119f2c[ch].f08 = pan;
        D_80119f2c[ch].f14 = (f32)arg1->f28;
        D_80119f2c[ch].f18 = (f32)arg1->f2C;
        D_80119f2c[ch].f1C = (f32)arg1->f30;
        D_80119f2c[ch].f12 = 1;
    }
    if (((u32)arg1 << 1) & 1U) {
        ((void (*)(u32, u32, u32))func_800787dc)(pan, cnt, attr);
        pri = arg1->f00;
        arg1->f28 = pri;
    }
}
