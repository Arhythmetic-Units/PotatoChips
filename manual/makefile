# Manual directories and release filenames match the module source basenames.
.DEFAULT_GOAL := all
MODULES := Contour Echo Facets Gaussian Octal163 Operator2151 Operator2612 PocketAPU Polynomial PulseFME7 RampVRC6 Staircase2A03 Tone76489 TrioAY Voice2151 Voice2612 Voice262 Operator262
.PHONY: all manual clean $(MODULES)
all: manual
manual: $(MODULES)
$(MODULES):
	@mkdir -p .build
	rm -f ".build/$@.pdf"
	$(MAKE) -C "$@"
	cp "$@/.build/manual.pdf" ".build/$@.pdf"
clean:
	@set -e; for module in $(MODULES); do $(MAKE) -C "$$module" clean; done
	rm -f $(addprefix .build/,$(addsuffix .pdf,$(MODULES)))
