.DEFAULT_GOAL := typeset
INPUT = target/input
HILEN_TEST_COMPILER ?= hl
hb_url = https://github.com/harfbuzz/harfbuzz/releases/download/15.2.0/harfbuzz-15.2.0.tar.xz
hb_hash = e2ec49090744383cdbe7df808c1cedaafba06a97be8dc4211fe546ba585f12cb
ub_url = https://codeload.github.com/adah1972/libunibreak/tar.gz/ff24f284a567a006c183b3507b6c650d6ec68b94
ub_hash = af0578a41869495401fa65d7071216af969cc40005f8c599ef97ed8c9828b578
bidi_url = https://codeload.github.com/Tehreer/SheenBidi/tar.gz/ad1e91b4fc0f70480bd817931c05699837b1b7fb
bidi_hash = 411a7a6dbaa6ac7b13aeedbafbb54d286d8a391fb22c004921cf9e5d2be42b2b
ucd = https://www.unicode.org/Public/17.0.0/ucd
DerivedCoreProperties_hash = 24c7fed1195c482faaefd5c1e7eb821c5ee1fb6de07ecdbaa64b56a99da22c08
emoji-data_hash = 2cb2bb9455cda83e8481541ecf5b6dfda66a3bb89efa3fa7c5297eccf607b72b
PropList_hash = 130dcddcaadaf071008bdfce1e7743e04fdfbc910886f017d9f9ac931d8c64dd

$(INPUT)/%.tar:
	mkdir -p $(@D)
	curl -fsSL --retry 2 "$($*_url)" -o $@.part
	printf '%s  %s\n' "$($*_hash)" $@.part | shasum -a 256 -c -
	mv $@.part $@

$(INPUT)/%/.ready: $(INPUT)/%.tar
	mkdir -p $(@D)
	printf '%s  %s\n' "$($*_hash)" $< | shasum -a 256 -c -
	tar xf $< -C $(@D) --strip-components=1
	touch $@

$(INPUT)/%.txt:
	mkdir -p $(@D)
	curl -fsSL --retry 2 "$(ucd)/$(if $(filter emoji-data,$*),emoji/)$*.txt" -o $@.part
	printf '%s  %s\n' "$($*_hash)" $@.part | shasum -a 256 -c -
	mv $@.part $@

.PHONY: typeset test
typeset: native/engine.cpp native/unicode.c
	mkdir -p target/licenses
	cp $(INPUT)/hb/COPYING target/licenses/harfbuzz
	cp $(INPUT)/ub/LICENCE target/licenses/unibreak
	cp $(INPUT)/bidi/LICENSE target/licenses/sheenbidi
	cp $(INPUT)/bidi/NOTICE target/licenses/NOTICE

native/engine.cpp: native/portable.hh native/shaper.cpp native/layer.hh native/layer.sed native/headers.sh $(INPUT)/hb/.ready Makefile
	sh native/headers.sh
	sed -f native/layer.sed $(INPUT)/hb/src/hb-raster-paint.cc > target/headers/hb-raster-paint.cc
	set -e; for pair in "aarch64-linux-gnu 64" "wasm32-wasip1-threads 32"; do \
	    set -- $$pair; clang++ --target=$$1 -E -P -ffreestanding -U__aarch64__ -std=c++20 -nostdinc++ -nostdlibinc -w \
	    -Itarget/headers -I$(INPUT)/hb/src native/shaper.cpp -o target/shaper$$2.cpp; done
	{ echo '#if __SIZEOF_POINTER__ == 4'; cat target/shaper32.cpp; echo '#else'; cat target/shaper64.cpp; echo '#endif'; } > $@.part
	mv $@.part $@

native/unicode.c: native/text.c native/sort.h native/headers.sh native/properties.awk Makefile $(INPUT)/ub/.ready $(INPUT)/bidi/.ready $(addprefix $(INPUT)/,DerivedCoreProperties.txt emoji-data.txt PropList.txt)
	sh native/headers.sh
	awk -f native/properties.awk $(INPUT)/DerivedCoreProperties.txt $(INPUT)/emoji-data.txt $(INPUT)/PropList.txt > target/headers/ranges.h
	clang -E -P -undef -nostdinc -Itarget/c-headers -Itarget/headers -I$(INPUT)/ub/src -I$(INPUT)/bidi/Headers -I$(INPUT)/bidi/Source -DNDEBUG '-Dassert(x)=((void)0)' native/text.c -o target/breaks.c
	printf '%s\n' '#include "../std/core.h"' '#include <stdatomic.h>' '#include <limits.h>' > $@.part
	cat target/breaks.c >> $@.part
	mv $@.part $@

test: typeset
	"$(HILEN_TEST_COMPILER)" test .
	cd tests && "$(HILEN_TEST_COMPILER)" test .
