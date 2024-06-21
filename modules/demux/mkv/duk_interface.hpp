// Copyright (C) 2024 VLC authors and VideoLAN
// SPDX-License-Identifier: LGPL-2.1-or-later
//
// duk_interface.hpp : Duktape interface for VLC.
// duktape.h MUST BE included through this.
//
// Author: Khalid Masum <khalid.masum.92@gmail.com>

#ifndef VLC_DUK_INTERFACE
#define VLC_DUK_INTERFACE


#include "duktape/duktape.h"


//Implement this heap data wrapper for the timeout feature
struct vlc_duk_heap_userdata {
    virtual bool check_timeout () = 0;
};

#endif //VLC_DUK_INTERFACE

