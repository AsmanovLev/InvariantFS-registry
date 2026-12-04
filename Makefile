# InvariantFS-registry — WP60 Makefile
#
#   make            build the manager + static helpers + refresh index
#   make manager    build tools/invfs-pack (host C11)
#   make helpers    build the C packs statically (musl preferred)
#   make index      regenerate per-pack sha256 + codecpacks/index.json
#   make check      gen-index --check (validate required fields)
#   make test       run tools/test-invf-pack.sh (file:// repo, no VM)
#   make ivpacks    build + verify dist/ivpack/*.ivpack (WP609r2)
#   make clean      remove built helpers + manager

CC      ?= cc
CFLAGS  ?= -std=gnu11 -O2 -Wall -Wextra
BIN     ?= build

.PHONY: all manager signer helpers index check test ivpacks check-ivpacks clean

all: manager signer helpers index check

manager: $(BIN)/invfs-pack

signer: $(BIN)/ivpack-sign

$(BIN)/invfs-pack: tools/invfs-pack.c
	@mkdir -p $(BIN)
	$(CC) $(CFLAGS) -o $@ $<

SIG_CFLAGS := -std=gnu11 -O2 -Wall -Itools/sig \
              -DBLAKE3_NO_SSE2 -DBLAKE3_NO_SSE41 -DBLAKE3_NO_AVX2 -DBLAKE3_NO_AVX512
SIG_SRCS   := tools/ivpack-sign.c tools/sig/pack_sig.c tools/sig/ed25519.c \
              tools/sig/blake3.c tools/sig/blake3_portable.c tools/sig/blake3_dispatch.c

$(BIN)/ivpack-sign: $(SIG_SRCS)
	@mkdir -p $(BIN)
	$(CC) $(SIG_CFLAGS) -o $@ $(SIG_SRCS)

helpers:
	@command -v musl-gcc >/dev/null 2>&1 && echo "musl-gcc: present" || echo "musl-gcc: absent (will try -static)"
	CFLAGS="$(CFLAGS)" bash tools/build-helpers.sh

index:
	python3 tools/gen-index.py --root . --platform "$${INVFS_PACK_PLATFORM:-$$(uname -m)-linux-musl}"

check:
	python3 tools/gen-index.py --root . --platform "$${INVFS_PACK_PLATFORM:-$$(uname -m)-linux-musl}" --check

test: $(BIN)/invfs-pack
	bash tools/test-invf-pack.sh

ivpacks: helpers signer
	bash tools/package-ivpack.sh
	bash tools/verify-ivpacks.sh

check-ivpacks:
	bash tools/verify-ivpacks.sh

clean:
	rm -rf $(BIN)
	find codecpacks -type d -name bin -prune -exec rm -rf {} +
