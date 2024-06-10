# DUKTAPE
DUKTAPE_VERSION := 2.7.0
DUKTAPE_URL := https://duktape.org/duktape-$(DUKTAPE_VERSION).tar.xz

PKGS += duktape

$(TARBALLS)/duktape-$(DUKTAPE_VERSION).tar.xz:
	$(call download_pkg,$(DUKTAPE_URL),duktape)

.sum-duktape: duktape-$(DUKTAPE_VERSION).tar.xz

duktape: duktape-$(DUKTAPE_VERSION).tar.xz .sum-duktape
	$(UNPACK)
	$(MOVE)

DUKTAPE_CONFIG := INSTALL_PREFIX=$(PREFIX)

.duktape: duktape
	$(HOSTVARS_PIC) $(MAKE) -f Makefile.sharedlibrary  -C $< $(DUKTAPE_CONFIG)
	$(HOSTVARS_PIC) $(MAKE) -f Makefile.sharedlibrary install -C $< $(DUKTAPE_CONFIG)
	touch $@

