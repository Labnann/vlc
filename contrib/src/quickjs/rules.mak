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

.quickjs: quickjs
	$(HOSTVARS_PIC) $(MAKE) -C quickjs
	$(HOSTVARS_PIC) $(MAKE) -C quickjs install PREFIX=$(PREFIX)
	touch $@
