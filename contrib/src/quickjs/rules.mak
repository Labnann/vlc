# QUICKJS
QUICKJS_VERSION := 2024-01-13
QUICKJS_URL := https://bellard.org/quickjs/quickjs-$(QUICKJS_VERSION).tar.xz

PKGS += quickjs

$(TARBALLS)/quickjs-$(QUICKJS_VERSION).tar.xz:
	$(call download_pkg,$(QUICKJS_URL),quickjs)

.sum-quickjs: quickjs-$(QUICKJS_VERSION).tar.xz

quickjs: quickjs-$(QUICKJS_VERSION).tar.xz .sum-quickjs
	$(UNPACK)
	$(MOVE)

QUICKJS_CONFIG :=
ifdef HAVE_CROSS_COMPILE
QUICKJS_CONFIG += CROSS_PREFIX=$(HOST)-
endif

.quickjs: quickjs
	$(HOSTVARS_PIC) $(MAKE) -C $< $(QUICKJS_CONFIG) libquickjs.a
	install -d "$(PREFIX)/lib" && \
	install $</libquickjs.a "$(PREFIX)/lib"
	install -d "$(PREFIX)/include/quickjs" && \
	install $</quickjs.h $</quickjs-libc.h "$(PREFIX)/include/quickjs"
	touch $@
