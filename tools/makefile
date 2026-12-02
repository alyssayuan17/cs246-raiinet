# Deprecated wrapper: use the repo-root Makefile.
#
# Usage:
#   make -f tools/makefile
#
# This forwards targets to the root Makefile so everyone uses one build.

.DEFAULT_GOAL := all

%:
	@$(MAKE) -C .. $@
