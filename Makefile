.DEFAULT_GOAL := all
# Native PlayStation 2 EE build using the standard PS2SDK sample makefiles.
# Host-side gameplay tests remain available when PS2DEV/PS2SDK are absent.

PS2SDK ?= $(if $(PS2DEV),$(PS2DEV)/ps2sdk,)
GSKIT ?= $(if $(PS2DEV),$(PS2DEV)/gsKit,)

EE_BIN = build/HKPS2.ELF
EE_OBJS = build/main.o build/game.o build/renderer.o
EE_INCS += -Isrc -I$(GSKIT)/include -I$(GSKIT)/ee/gs/include \
           -I$(GSKIT)/ee/dma/include -I$(GSKIT)/ee/graph/include
EE_LDFLAGS += -L$(GSKIT)/lib -Wl,-Map=build/HKPS2.map
EE_LIBS += -lgskit -ldmakit -lpad

.PHONY: all clean test test-sanitize iso size-report ee-memory-report check-ps2-env

build:
	mkdir -p build

ifeq ($(strip $(PS2SDK)),)
all iso check-ps2-env:
	@echo "PS2SDK not found. Set PS2DEV and PS2SDK, then install gsKit." >&2
	@echo "For a container build, run: sh tools/build_ps2_docker.sh" >&2
	@false
else
include $(PS2SDK)/samples/Makefile.pref
include $(PS2SDK)/samples/Makefile.eeglobal

# Treat project warnings as errors in the real PS2 cross-compile too.
EE_CFLAGS += -Wextra -Werror

all: check-ps2-env $(EE_BIN)

check-ps2-env:
	@test -f "$(PS2SDK)/samples/Makefile.pref" || { echo "Missing PS2SDK sample makefiles under $(PS2SDK)" >&2; exit 1; }
	@test -f "$(GSKIT)/include/gsKit.h" || { echo "Missing gsKit headers under $(GSKIT)" >&2; exit 1; }

build/%.o: src/%.c | build
	$(EE_CC) $(EE_CFLAGS) $(EE_INCS) -c $< -o $@

iso: $(EE_BIN)
	sh ./tools/make_iso.sh $(EE_BIN)

ee-memory-report: $(EE_BIN)
	sh ./tools/ee_size_report.sh $(EE_BIN)
endif

clean:
	rm -rf build

# Compile the deterministic game simulation on the host.
test: build
	$(CC) -std=c99 -Wall -Wextra -Werror -pedantic -Isrc src/game.c tests/game_test.c -o build/game_test
	./build/game_test

test-sanitize: build
	$(CC) -std=c99 -Wall -Wextra -Werror -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -Isrc src/game.c tests/game_test.c -o build/game_test_sanitize
	./build/game_test_sanitize

size-report: build
	$(CC) -std=c99 -Wall -Wextra -Werror -pedantic -Isrc src/game.c tools/host_size_report.c -o build/host_size_report
	./build/host_size_report
