# DUKTAPE
DUKTAPE_VERSION := 2.7.0
DUKTAPE_URL := https://duktape.org/duktape-$(DUKTAPE_VERSION).tar.xz

PKGS += duktape

$(TARBALLS)/duktape-$(DUKTAPE_VERSION).tar.xz:
	$(call download_pkg,$(DUKTAPE_URL),duktape)

.sum-duktape: duktape-$(DUKTAPE_VERSION).tar.xz

duktape: duktape-$(DUKTAPE_VERSION).tar.xz .sum-duktape
	$(UNPACK)
	install -p $(SRC)/duktape/CMakeLists.txt $(UNPACK_DIR)
	# enable some features
	sed -i.orig -e "s,#undef DUK_USE_INTERRUPT_COUNTER,#define DUK_USE_INTERRUPT_COUNTER,g"           "$(UNPACK_DIR)/src-noline/duk_config.h"
	sed -i.orig -e "s,#undef DUK_USE_EXEC_TIMEOUT_CHECK,extern duk_bool_t duk_check_timeout\(void *udata\)\;\n#define DUK_USE_EXEC_TIMEOUT_CHECK duk_check_timeout,g"         "$(UNPACK_DIR)/src-noline/duk_config.h"
	sed -i.orig -e "s,#undef DUK_USE_PARANOID_ERRORS,#define DUK_USE_PARANOID_ERRORS,g"               "$(UNPACK_DIR)/src-noline/duk_config.h"
	sed -i.orig -e "s,#undef DUK_USE_CPP_EXCEPTIONS,#define DUK_USE_CPP_EXCEPTIONS,g"                 "$(UNPACK_DIR)/src-noline/duk_config.h"
	# disable some features
	sed -i.orig -e "s,#define DUK_USE_BYTECODE_DUMP_SUPPORT,#undef DUK_USE_BYTECODE_DUMP_SUPPORT,g"   "$(UNPACK_DIR)/src-noline/duk_config.h"
	sed -i.orig -e "s,#define DUK_USE_CBOR_SUPPORT,#undef DUK_USE_CBOR_SUPPORT,g"                     "$(UNPACK_DIR)/src-noline/duk_config.h"
	sed -i.orig -e "s,#define DUK_USE_TRACEBACKS,#undef DUK_USE_TRACEBACKS,g"                         "$(UNPACK_DIR)/src-noline/duk_config.h"
	sed -i.orig -e "s,#define DUK_USE_BASE64_SUPPORT,#undef DUK_USE_BASE64_SUPPORT,g"                 "$(UNPACK_DIR)/src-noline/duk_config.h"
	sed -i.orig -e "s,#define DUK_USE_ES7,#undef DUK_USE_ES7,g"                                       "$(UNPACK_DIR)/src-noline/duk_config.h"
	sed -i.orig -e "s,#define DUK_USE_ES9,#undef DUK_USE_ES9,g"                                       "$(UNPACK_DIR)/src-noline/duk_config.h"
	sed -i.orig -e "s,#define DUK_USE_SHEBANG_COMMENTS,#undef DUK_USE_SHEBANG_COMMENTS,g"             "$(UNPACK_DIR)/src-noline/duk_config.h"
	sed -i.orig -e "s,#define DUK_USE_PC2LINE,#undef DUK_USE_PC2LINE,g"                               "$(UNPACK_DIR)/src-noline/duk_config.h"
	sed -i.orig -e "s,#define DUK_USE_JX,#undef DUK_USE_JX,g"                                         "$(UNPACK_DIR)/src-noline/duk_config.h"
	sed -i.orig -e "s,#define DUK_USE_JC,#undef DUK_USE_JC,g"                                         "$(UNPACK_DIR)/src-noline/duk_config.h"
	sed -i.orig -e "s,#define DUK_USE_FUNC_FILENAME_PROPERTY,#undef DUK_USE_FUNC_FILENAME_PROPERTY,g" "$(UNPACK_DIR)/src-noline/duk_config.h"
	sed -i.orig -e "s,#define DUK_USE_REGEXP_CANON_BITMAP,#undef DUK_USE_REGEXP_CANON_BITMAP,g"       "$(UNPACK_DIR)/src-noline/duk_config.h"
	# sed -i.orig -e "s,#define DUK_USE_ES8,#undef DUK_USE_ES8,g"                                       "$(UNPACK_DIR)/src-noline/duk_config.h"
	# sed -i.orig -e "s,#define DUK_USE_ES6_PROXY,#undef DUK_USE_ES6_PROXY,g"                           "$(UNPACK_DIR)/src-noline/duk_config.h"
	# sed -i.orig -e "s,#define DUK_USE_FINALIZER_SUPPORT,#undef DUK_USE_FINALIZER_SUPPORT,g"           "$(UNPACK_DIR)/src-noline/duk_config.h"
	# sed -i.orig -e "s,#define DUK_USE_REFLECT_BUILTIN,#undef DUK_USE_REFLECT_BUILTIN,g"               "$(UNPACK_DIR)/src-noline/duk_config.h"

	#mark duktape.c as cpp since we are enabling cpp exceptions
	mv "$(UNPACK_DIR)/src-noline/duktape.c" "$(UNPACK_DIR)/src-noline/duktape.cpp"
	$(MOVE)

DUKTAPE_CONFIG :=

.duktape: duktape toolchain.cmake
	$(CMAKECLEAN)
	$(HOSTVARS_CMAKE) $(CMAKE) $(DUKTAPE_CONFIG)
	+$(CMAKEBUILD)
	$(CMAKEINSTALL)
	touch $@
