# MUJS
MUJS_VERSION := 1.3.4
MUJS_URL := https://mujs.com/downloads/mujs-$(MUJS_VERSION).tar.gz

PKGS += mujs

$(TARBALLS)/mujs-$(MUJS_VERSION).tar.gz:
	$(call download_pkg,$(MUJS_URL),mujs)

.sum-mujs: mujs-$(MUJS_VERSION).tar.gz

mujs: mujs-$(MUJS_VERSION).tar.gz .sum-mujs
	$(UNPACK)
	$(APPLY) $(SRC)/mujs/make-cflags-accepting.patch
	$(MOVE)

MUJS_CONFIG := HAVE_READLINE=no prefix=$(PREFIX)

.mujs: mujs
	$(info HOSTVARS_PIC is ::  $(HOSTVARS_PIC))
	$(HOSTVARS_PIC) $(MAKE) release -C $< $(MUJS_CONFIG)
	$(HOSTVARS_PIC) $(MAKE) install -C $< $(MUJS_CONFIG)
	touch $@

