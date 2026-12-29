typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 col;                 /* 0x000 */
    u8 row;                 /* 0x001 */
    u8 pad02[2];            /* 0x002 */
    u8 chars[360];          /* 0x004 */
    u8 colors[360];         /* 0x16C */
    u8 pad2D4;              /* 0x2D4 */
    s8 f2D5;                /* 0x2D5 */
    u8 delay;               /* 0x2D6 */
    u8 color;               /* 0x2D7 */
    u8 pad2D8[0x20];        /* 0x2D8 */
    u8 *str_start;          /* 0x2F8 */
    u8 *str_ptr;            /* 0x2FC */
} WorkD940;

extern void func_80053c78(void);
extern void func_80077adc(u32, s32);
extern WorkD940 *D_8010d940;

s32 func_800539a0(s32 arg0, u8 *arg1, s32 *arg2) {
    WorkD940 *w = D_8010d940;
    u8 printed;

    if (*arg2 != 0) {
        return 0;
    }

    if (w->str_start != arg1) {
        w->str_start = arg1;
        w->str_ptr = arg1;
        w->delay = 1;
    }

    w->delay--;
    if (w->delay != 0) {
        return 0;
    }

    w->delay = arg0;
    printed = 0;
    while (*w->str_ptr != 0) {
        switch (*w->str_ptr) {
            case ']':
                w->col = 0;
                w->row++;
                break;
            case '[':
                w->delay = (*++w->str_ptr - '0') * 100;
                w->delay += (*++w->str_ptr - '0') * 10;
                w->delay += *++w->str_ptr - '0';
                w->str_ptr++;
                return 0;
            case '^':
                w->str_ptr++;
                {
                    u8 n = (*w->str_ptr - '0') * 10;
                    w->str_ptr++;
                    n += *w->str_ptr - '0';
                    w->col -= n;
                }
                break;
            case '|':
                w->str_ptr++;
                w->color = *w->str_ptr - '0';
                break;
            default:
                printed = 1;
                {
                    s32 off = w->row * 30 + 4;
                    ((u8 *)w + off)[w->col] = *w->str_ptr;
                    off = w->row * 30 + 0x16C;
                    ((u8 *)w + off)[w->col] = w->color;
                }
                w->f2D5 = 0x10;
                w->col++;
                break;
        }
        if (w->col >= 30) {
            w->col = 0;
            w->row++;
        }
        if (w->row >= 12) {
            w->row--;
            func_80053c78();
        }
        func_80077adc(0x02100000, 0);
        w->str_ptr++;
        if (arg0 != 0 && printed != 0) {
            return 0;
        }
    }

    w->str_start = 0;
    *arg2 = 1;
    return 1;
}
