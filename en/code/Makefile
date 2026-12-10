# Runs the same target in every module that has a Makefile:
#   make test        build and run all test suites
#   make example     build and run the example programs
#   make clean
MODULES := $(patsubst %/Makefile,%,$(wildcard */Makefile))

.PHONY: all test check example clean

all test check example clean:
	@for m in $(MODULES); do \
		echo "== $$m"; \
		$(MAKE) --no-print-directory -C $$m $@ || exit 1; \
	done
