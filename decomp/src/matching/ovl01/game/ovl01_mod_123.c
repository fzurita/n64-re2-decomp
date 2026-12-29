typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

extern void func_80009170(void *);
extern s32 D_800efdf0;
extern s32 D_800efe68;
extern u16 D_800effa0;
extern s32 D_80139aa0;

Gfx *func_80046ec4(Gfx *gdl) {
    func_80009170(&D_80139aa0);
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)&D_800efdf0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE200001C;
        _g->w1 = 0x005049D8;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xFA000000;
        _g->w1 = 0xFFFFFF00;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xFC11FE23;
        _g->w1 = 0xFFFFF3F9;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)&D_800efe68;
    }
    D_800effa0 = 100;
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xD9C0F9FA;
        _g->w1 = 0;
    }
    return gdl;
}
