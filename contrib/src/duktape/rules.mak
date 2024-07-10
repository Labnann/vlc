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
	$(APPLY) $(SRC)/duktape/duktape-enable-disable-features.patch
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
