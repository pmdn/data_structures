# =========================
#  Universal Makefile
# =========================
ifeq ($(OS),Windows_NT)
  ifeq ($(shell uname -s),)
    CLEANUP = del /F /Q
    MKDIR = mkdir
  else
    CLEANUP = rm -f
    MKDIR = mkdir -p
  endif
  TARGET_EXTENSION=exe
else
  CLEANUP = rm -f
  MKDIR = mkdir -p
  TARGET_EXTENSION=out
endif

.PHONY: clean test demo run all debug release

# -----------------------------
#  Paths
# -----------------------------

PATHU = test/unity/
PATHS = src/
PATHL = lib/
PATHI = include/
PATHT = test/
PATHB = build/
PATHD = build/depends/
PATHO = build/objs/
PATHR = build/results/

BUILD_PATHS = $(PATHB) $(PATHD) $(PATHO) $(PATHR)
SOURCE_PATHS = $(PATHU) $(PATHS) $(PATHL) $(PATHT)
INCLUDE_PATHS = $(PATHU) $(PATHS) $(PATHI) $(PATHL)
VPATH = $(SOURCE_PATHS)

# -----------------------------
#  Sources and Objects
# -----------------------------
SRCT      = $(wildcard $(PATHT)*.c)
SOURCES   = $(foreach dir,$(SOURCE_PATHS),$(wildcard $(dir)/*.c))
SRCS      = $(notdir $(filter %.c,$(SOURCES)))
OBJS      = $(patsubst %.c,%.o,$(SRCS))
OBJECTS   = $(addprefix $(PATHO),$(OBJS))
INCDIR    = $(addprefix -I,$(INCLUDE_PATHS))
DEPFILES  := $(SRCS:%.c=$(PATHD)%.d)

# -----------------------------
# Build Mode (debug/release)
# -----------------------------

BUILD ?= release
BUILD_FILE := $(PATHB).build_mode

# Load mode from file *unless* user explicitly sets BUILD=...
ifeq ($(origin BUILD), default)
ifneq ("$(wildcard $(BUILD_FILE))","")
    BUILD := $(shell cat $(BUILD_FILE))
endif
endif

ifeq ($(BUILD),debug)
    OPT = -O0
    CFLAGS_MODE = -g -DDEBUG
else
    OPT = -O2
    CFLAGS_MODE = -DNDEBUG
endif

# -----------------------------
#  Compiler and Flags
# -----------------------------
CC       = gcc
COMPILE  = $(CC) -c
LINK     = $(CC)

DEPFLAGS = -MP -MD -MF $(PATHD)$*.d
CFLAGS   = -Wall -Wextra -Werror -std=c11 -I. $(INCDIR) \
           $(OPT) $(CFLAGS_MODE) $(DEPFLAGS) -DUNITY_OUTPUT_COLOR

# -----------------------------
#  Auto-detect demo entry point
# -----------------------------
PROJECT_SRC := $(firstword $(wildcard $(PATHS)*.c))
PROJECT_NAME := $(basename $(notdir $(PROJECT_SRC)))
DEMO_BIN := $(PATHB)$(PROJECT_NAME).$(TARGET_EXTENSION)

# -----------------------------
#  Default target
# -----------------------------
all: demo test
	@echo "✅ All targets built and tested successfully."


# -----------------------------
# Build mode targets
# -----------------------------

debug: clean
	@echo debug > $(BUILD_FILE)
	@$(MAKE) BUILD=debug all

release: clean
	@echo release > $(BUILD_FILE)
	@$(MAKE) BUILD=release all

# -----------------------------
#  Demo rules
# -----------------------------
demo: $(BUILD_PATHS) $(DEMO_BIN)
	@echo "🎯 Built demo successfully."

run: demo
	@echo "🚀 Running demo (mode: $(BUILD))..."
	@./$(DEMO_BIN)

# -----------------------------
#  Test rules
# -----------------------------
RESULTS = $(patsubst $(PATHT)test_%.c,$(PATHR)test_%.txt,$(SRCT))

PASSED  = `grep -s PASS $(PATHR)*.txt || true`
FAIL    = `grep -s FAIL $(PATHR)*.txt || true`
IGNORE  = `grep -s IGNORE $(PATHR)*.txt || true`
SUMMARY = `grep -A2 "\-\-" $(PATHR)*.txt || true`

test: $(BUILD_PATHS) $(RESULTS)
	@echo "=============\nRUNNING TESTS:\n============="
	@echo "-----------------------\nIGNORES:\n-----------------------"; echo "$(IGNORE)"
	@echo "-----------------------\nFAILURES:\n-----------------------"; echo "$(FAIL)"
	@echo "-----------------------\nPASSED:\n-----------------------"; echo "$(PASSED)"
	@echo "-----------------------\nSUMMARY:\n-----------------------"; echo "$(SUMMARY)"
	@echo "\n✅ Tests finished."

# Pattern rule: build/test_xxx.out depends on its own test_xxx.o + all non-test app objects + unity.o
$(PATHB)test_%.$(TARGET_EXTENSION): $(PATHO)test_%.o $(PATHO)unity.o $(filter-out $(PATHO)main.o $(PATHO)test_%.o $(PATHO)unity.o,$(OBJECTS))
	$(LINK) -o $@ $^

$(PATHR)test_%.txt: $(PATHB)test_%.$(TARGET_EXTENSION)
	-./$< > $@ 2>&1

# -----------------------------
#  Demo build rule (exclude tests + Unity)
# -----------------------------
# Filter out test_*.o and unity.o from the demo link
$(DEMO_BIN): $(filter-out $(PATHO)test_%.o $(PATHO)unity.o,$(OBJECTS))
	$(LINK) -o $@ $^

# -----------------------------
#  Object compilation and deps
# -----------------------------
$(PATHO)%.o: %.c $(PATHD)%.d
	$(COMPILE) $(CFLAGS) $< -o $@

$(PATHD)%.d: ;

# -----------------------------
#  Directory creation
# -----------------------------
$(BUILD_PATHS):
	$(MKDIR) $(BUILD_PATHS)

# -----------------------------
#  Cleanup
# -----------------------------
clean:
	$(CLEANUP) $(PATHO)*.o
	$(CLEANUP) $(PATHD)*.d
	$(CLEANUP) $(PATHB)*.$(TARGET_EXTENSION)
	$(CLEANUP) $(PATHR)*.txt
	$(CLEANUP) $(BUILD_FILE)

.PRECIOUS: $(PATHB)test_%.$(TARGET_EXTENSION) $(PATHD)%.d $(PATHO)%.o $(PATHR)%.txt
-include $(DEPFILES)

