SRC := ./src
TARGET := ./target
CC := gcc
CFLAGS := -Wall -Wextra -O2

MODE := $(firstword $(filter dev prod,$(MAKECMDGOALS)))
MAIN_STEM := $(basename $(strip $(MAIN)))
MAIN_SRC := $(SRC)/$(MAIN_STEM).c
MAIN_BIN := $(TARGET)/$(MAIN_STEM)

# Only expanded when a build recipe runs, so `make clean` etc. don't need MAIN.
define require_main
$(if $(strip $(MAIN)),,$(error MAIN is required. Usage: make build dev MAIN=day01))
$(if $(filter 1,$(words $(MAIN))),,$(error MAIN must be a single filename with no spaces))
$(if $(findstring /,$(MAIN)),$(error MAIN must be a plain filename, no path separators))
$(if $(wildcard $(MAIN_SRC)),,$(error No such source file: $(MAIN_SRC)))
endef

.PHONY: build dev prod run clean

dev prod:
	@:

build:
	$(call require_main)
	$(if $(MODE),,$(error Choose a mode: make build dev MAIN=... or make build prod MAIN=...))
	mkdir -p $(TARGET)
	$(CC) $(if $(filter dev,$(MODE)),$(CFLAGS),) $(MAIN_SRC) -o $(MAIN_BIN)

run:
	$(MAKE) build dev MAIN=$(MAIN)
	$(MAIN_BIN)

clean:
	rm -rf $(TARGET)
