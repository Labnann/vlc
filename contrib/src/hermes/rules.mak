# HERMES
HERMES_VERSION := 0.12.0
HERMES_URL := https://github.com/facebook/hermes/archive/refs/tags/v$(HERMES_VERSION).tar.gz

PKGS += hermes

$(TARBALLS)/hermes-$(HERMES_VERSION).tar.gz:
	$(call download_pkg,$(HERMES_URL),hermes)

.sum-hermes: hermes-$(HERMES_VERSION).tar.gz

hermes: hermes-$(HERMES_VERSION).tar.gz .sum-hermes
	$(UNPACK)
	$(APPLY) $(SRC)/hermes/fix-hermes-missing-cstdint.patch
	$(MOVE)


.hermes: hermes toolchain.cmake
	$(CMAKECLEAN)
	$(HOSTVARS_CMAKE) $(CMAKE) -DCMAKE_CROSSCOMPILING=FALSE
	+$(CMAKEBUILD)
	$(CMAKEINSTALL)
	touch $@

