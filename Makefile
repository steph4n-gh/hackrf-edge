CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -pedantic
CPPFLAGS ?=
LDFLAGS ?=

BUILD_DIR ?= build/reference-tests
TEST_SOURCES := \
	reference/tests/test_layout.c \
	reference/tests/test_precision_rx_layout.c \
	reference/tests/test_precision_rx_v2_layout.c
TEST_BINS := $(patsubst reference/tests/%.c,$(BUILD_DIR)/%,$(TEST_SOURCES))

.PHONY: all test clean

all: test

test: $(TEST_BINS)
	@set -e; for test_binary in $(TEST_BINS); do "$$test_binary"; done

$(BUILD_DIR)/%: reference/tests/%.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) -Ireference/include $(CFLAGS) $< -o $@ $(LDFLAGS)

$(BUILD_DIR):
	mkdir -p "$@"

clean:
	$(RM) -r "$(BUILD_DIR)"
