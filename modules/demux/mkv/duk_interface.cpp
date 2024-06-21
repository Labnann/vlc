// Copyright (C) 2024 VLC authors and VideoLAN
// SPDX-License-Identifier: LGPL-2.1-or-later
//
// duk_interface.cpp : Implements the mandatory
// duk_check_timeout function for Duktape.
// Duktape will use thie function at the end of
// eventloop to check whether it is appropriate
// to terminate the script execution.
//
// Author: Khalid Masum <khalid.masum.92@gmail.com>

#include "duk_interface.hpp"

duk_bool_t duk_check_timeout(void *udata) {
  if (udata == nullptr) return false;
  auto data = static_cast<vlc_duk_heap_userdata*>(udata);
  return data->check_timeout();
}
