# Runs the same target in both copies of the code:
#   en/code     comments in English
#   tr/kodlar   the same code, comments in Turkish
#
#   make test        build and run all test suites
#   make example     build and run the example programs
#   make clean
TREES := en/code tr/kodlar

.PHONY: all test check example clean

all test check example clean:
	@for t in $(TREES); do \
		echo "=== $$t"; \
		$(MAKE) --no-print-directory -C $$t $@ || exit 1; \
	done
