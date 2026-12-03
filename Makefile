CC ?= cc
CFLAGS ?= -O2 -Wall -Wextra -Wpedantic

programs := romanize cbranah ctaleh cverify
binaries := $(addprefix build/,$(programs))

.PHONY: all clean $(programs)
all: $(binaries)

$(programs): %: build/%

$(binaries): build/%: %.c | build
	$(CC) $(CPPFLAGS) -std=c11 $(CFLAGS) $(LDFLAGS) -o $@ $< $(LDLIBS)

build/romanize: hanja_reading.h cbranah_data.h romanize_names.h
build/cbranah: hanja_reading.h cbranah_data.h hanja_annotation.h
build/ctaleh: ctaleh_data.h hanja_annotation.h
build/cverify: cbranah_data.h ctaleh_data.h

build:
	mkdir -p $@

clean:
	$(RM) $(binaries)
