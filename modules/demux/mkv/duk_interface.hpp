#ifndef VLC_DUK_INTERFACE
#define VLC_DUK_INTERFACE


#include "duktape/duktape.h"

struct vlc_duk_heap_userdata {
    void *udata;
    virtual bool check_timeout () = 0;
};

#endif //VLC_DUK_INTERFACE

