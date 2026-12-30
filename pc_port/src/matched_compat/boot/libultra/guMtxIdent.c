/* Minimal PC compat copy of boot/libultra/guMtxIdent.c:
 * avoids static-inline redeclaration clash with libultra_os.h extern guMtxIdentF/guMtxF2L. */
#include "libultra_os.h"

void guMtxIdent(Mtx *m) {
    float mf[4][4];
    guMtxIdentF(mf);
    guMtxF2L(mf, m);
}
