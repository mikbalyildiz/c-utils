# Makefile'ı olan her modülde aynı hedefi çalıştırır:
#   make test        tüm test takımlarını derler ve çalıştırır
#   make example     örnek programları derler ve çalıştırır
#   make clean
MODULES := $(patsubst %/Makefile,%,$(wildcard */Makefile))

.PHONY: all test check example clean

all test check example clean:
	@for m in $(MODULES); do \
		echo "== $$m"; \
		$(MAKE) --no-print-directory -C $$m $@ || exit 1; \
	done
