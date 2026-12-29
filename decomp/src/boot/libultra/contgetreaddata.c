#define _LANGUAGE_C
#define _MIPS_SZLONG 32
#define _FINALROM
#include "PR/os_internal.h"
#include "PRinternal/controller.h"

void osContGetReadData(OSContPad *data) {
    u8 *ptr = (u8 *)__osContPifRam.ramarray;
    __OSContReadFormat readformat;
    int i;
    for (i = 0; i < __osMaxControllers; i++, ptr += sizeof(__OSContReadFormat), data++) {
        readformat = *(__OSContReadFormat *)ptr;
        data->errno = CHNL_ERR(readformat);
        if (data->errno != 0) {
            continue;
        }
        data->button = readformat.button;
        data->stick_x = readformat.stick_x;
        data->stick_y = readformat.stick_y;
    }
}
