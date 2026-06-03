CC ?= cc
AR ?= ar
CFLAGS ?= -std=c11 -g -fno-common -Wall -Wno-switch
CPPFLAGS ?= -Iinclude
LDFLAGS ?=
PREFIX ?= /usr
DESTDIR ?=
RESOURCE_DIR ?= $(PREFIX)/lib/x86_64-linux-mcc

BUILD_DIR ?= build
BIN ?= mcc
RTLIB_STATIC ?= libmcc.a
RTLIB_SHARED ?= libmcc.so
RTLIB_LEGACY ?= libmccrt.a

SRC := $(shell find src -name '*.c' | sort)
OBJ := $(SRC:%.c=$(BUILD_DIR)/%.o)
RT_SRC := $(shell find lib/compiler-rt -name '*.c' | sort)
RT_OBJ := $(RT_SRC:%.c=$(BUILD_DIR)/%.o)
RT_PIC_OBJ := $(RT_SRC:%.c=$(BUILD_DIR)/pic/%.o)

.PHONY: all clean test runtime stage2 check ci smoke dist install uninstall

all: $(BIN) runtime

$(BIN): $(OBJ)
	@mkdir -p $(@D)
	$(CC) $(LDFLAGS) -o $@ $^

runtime: $(RTLIB_STATIC) $(RTLIB_SHARED) $(RTLIB_LEGACY)

$(RTLIB_STATIC): $(RT_OBJ)
	$(AR) rcs $@ $^

$(RTLIB_LEGACY): $(RTLIB_STATIC)
	cp $(RTLIB_STATIC) $(RTLIB_LEGACY)

$(RTLIB_SHARED): $(RT_PIC_OBJ)
	$(CC) -shared -o $@ $^

$(BUILD_DIR)/%.o: %.c include/mcc/common.h
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

$(BUILD_DIR)/pic/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -fPIC -c -o $@ $<

test: $(BIN) runtime
	tools/run-tests.sh ./$(BIN)
	@echo OK

stage2: $(BIN) runtime
	rm -rf stage2
	$(MAKE) BUILD_DIR=stage2/build BIN=stage2/mcc RTLIB_STATIC=stage2/libmcc.a RTLIB_SHARED=stage2/libmcc.so RTLIB_LEGACY=stage2/libmccrt.a CC=$(CURDIR)/$(BIN) all
	stage2/mcc --version

check:
	ci/scripts/check-tree.sh
	ci/scripts/check-style.sh

smoke: $(BIN)
	ci/scripts/smoke-cli.sh

ci:
	ci/scripts/all.sh

dist: $(BIN) runtime
	ci/scripts/dist.sh

install: all
	install -d $(DESTDIR)$(PREFIX)/bin
	install -m 755 $(BIN) $(DESTDIR)$(PREFIX)/bin/$(BIN)
	install -d $(DESTDIR)$(RESOURCE_DIR)/include
	cp -R lib/include/. $(DESTDIR)$(RESOURCE_DIR)/include/
	install -m 644 $(RTLIB_STATIC) $(DESTDIR)$(RESOURCE_DIR)/$(RTLIB_STATIC)
	install -m 755 $(RTLIB_SHARED) $(DESTDIR)$(RESOURCE_DIR)/$(RTLIB_SHARED)
	install -m 644 runtime/mccrt.h $(DESTDIR)$(RESOURCE_DIR)/mccrt.h

uninstall:
	rm -f $(DESTDIR)$(PREFIX)/bin/$(BIN)
	rm -rf $(DESTDIR)$(RESOURCE_DIR)

clean:
	rm -rf $(BUILD_DIR) mcc libmcc.a libmcc.so libmccrt.a tmp* tests/c11/*.s tests/c11/*.exe tests/c11/*.o stage2
