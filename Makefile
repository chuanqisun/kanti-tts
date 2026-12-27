# make say TEXT="..."   build, write kanti.wav and play it
# make test             speak 50 sentences and check every sample
CC ?= cc
TEXT ?= Hello, I am Kanti, a tiny voice that lives on a chip.
SRC = kanti.c engine/kt.c engine/g2p.c
CFLAGS_KANTI = -O3 -std=c99 -ffp-contract=off -Iengine '-DKT_WEIGHTS="kt_weights.h"'

.PHONY: say test clean
kanti: $(SRC) $(wildcard engine/*.h engine/*.inc)
	$(CC) $(CFLAGS_KANTI) $(SRC) -o $@ -lm

say: kanti
	@./kanti "$(TEXT)" kanti.wav
	@if command -v afplay >/dev/null 2>&1; then afplay kanti.wav; \
	elif command -v aplay >/dev/null 2>&1; then aplay -q kanti.wav; else echo "Open kanti.wav to hear it."; fi || echo "Open kanti.wav to hear it."

test: kanti
	@./kanti --lines test/sentences.txt > test/got.txt
	@cmp test/got.txt test/expected.txt && echo "50 of 50 sentences match, sample for sample"

clean:
	rm -f kanti kanti.wav test/got.txt
