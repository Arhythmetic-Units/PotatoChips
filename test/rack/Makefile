# Focused spec 006/007 entry points reuse the production Rack harness and renderer.
RACK_DIR ?= ../../../..
RACK_DIR := $(abspath $(RACK_DIR))
.PHONY: super-echo inspect-super-echo
super-echo:
	$(MAKE) -C ../.. test-super-echo RACK_DIR="$(RACK_DIR)"
inspect-super-echo:
	$(MAKE) -C ../../tools/capture capture MODULE=SuperEcho RACK_DIR="$(RACK_DIR)"

.PHONY: super-adsr
super-adsr:
	$(MAKE) -C ../.. test-super-adsr RACK_DIR="$(RACK_DIR)"

.PHONY: ym2612-ssg
ym2612-ssg:
	$(MAKE) -C ../.. test-ym2612-ssg RACK_DIR="$(RACK_DIR)"

.PHONY: ym2151 benchmark-ym2151
ym2151:
	$(MAKE) -C ../.. test-ym2151 RACK_DIR="$(RACK_DIR)"
benchmark-ym2151:
	$(MAKE) -C ../.. benchmark-ym2151 RACK_DIR="$(RACK_DIR)"

.PHONY: ymf262 ymf262-operator benchmark-ymf262
ymf262 ymf262-operator:
	$(MAKE) -C ../.. test-ymf262 RACK_DIR="$(RACK_DIR)"
benchmark-ymf262:
	$(MAKE) -C ../.. benchmark-ymf262 RACK_DIR="$(RACK_DIR)"
.PHONY: ym2151-operator benchmark-ym2151-operator
ym2151-operator:
	$(MAKE) -C ../.. test-ym2151-operator RACK_DIR="$(RACK_DIR)"
benchmark-ym2151-operator:
	$(MAKE) -C ../.. benchmark-ym2151-operator RACK_DIR="$(RACK_DIR)"
