#include "duk_interface.hpp"

duk_bool_t duk_check_timeout(void *udata) {
  if (udata == nullptr) return false;
  auto data = static_cast<vlc_duk_heap_userdata*>(udata);
  return data->check_timeout();
}
