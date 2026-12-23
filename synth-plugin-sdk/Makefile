# Polyend Community Edition Synth Plugin SDK (.psyn) Makefile
# Builds standalone relocatable SD-card synth plugins (/Synths/*.psyn)

SDK_DIR       := $(abspath $(dir $(lastword $(MAKEFILE_LIST))))
REPO_ROOT     := $(abspath $(SDK_DIR)/..)

ifneq ($(wildcard $(REPO_ROOT)/agt/10.3/bin/arm-none-eabi-g++),)
  TOOLCHAIN   ?= $(REPO_ROOT)/agt/10.3/bin/arm-none-eabi-
else ifneq ($(wildcard $(REPO_ROOT)/../tracker-ce/agt/10.3/bin/arm-none-eabi-g++),)
  TOOLCHAIN   ?= $(REPO_ROOT)/../tracker-ce/agt/10.3/bin/arm-none-eabi-
else
  TOOLCHAIN   ?= arm-none-eabi-
endif

CXX           := $(TOOLCHAIN)g++
PYTHON        ?= python3
BUILD_DIR     ?= $(SDK_DIR)/build

CXXFLAGS      := -std=c++20 -includecstdint -felide-constructors -Wno-psabi \
                 -fno-exceptions -fno-rtti -fno-use-cxa-atexit -fno-threadsafe-statics \
                 -fcheck-new -Wall -Wextra -fno-builtin -fno-common \
                 -ffunction-sections -fdata-sections -ffreestanding \
                 -fsingle-precision-constant -ffast-math -O3 -DNDEBUG \
                 -mcpu=cortex-m7 -mthumb -mfloat-abi=hard -mfpu=fpv5-sp-d16 \
                 -mfp16-format=ieee -mword-relocations \
                 -DPRODUCT=WAVE -DPRODUCT_WAVE \
                 -I$(SDK_DIR)/include \
                 -I$(REPO_ROOT)/synth/include \
                 -I$(REPO_ROOT)/synth/config \
                 -I$(REPO_ROOT)/util/include \
                 -I$(REPO_ROOT)/util/3rdparty \
                 -I$(REPO_ROOT)/thirdparty/boost/include \
                 -I$(REPO_ROOT)/thirdparty/enum_util/include

LDFLAGS       := -nostartfiles --specs=nano.specs \
                 -T$(SDK_DIR)/tools/psyn.ld \
                 -Wl,--gc-sections -Wl,--emit-relocs \
                 -Wl,--wrap=malloc -Wl,--wrap=free -Wl,--wrap=calloc \
                 -Wl,--wrap=_malloc_r -Wl,--wrap=_free_r -Wl,--wrap=_calloc_r

# Tracker Enhanced engines, built by ENH_ENGINE_RULES below
ENH_ENGINES   := MONO GRIT POLY

all: $(BUILD_DIR)/CHIP.psyn $(BUILD_DIR)/OXIDE.psyn $(ENH_ENGINES:%=$(BUILD_DIR)/%.psyn)

$(BUILD_DIR)/CHIP.elf: $(SDK_DIR)/engines/chip.cpp $(SDK_DIR)/include/psyn/psyn_plugin.h $(SDK_DIR)/include/psyn/psyn_cpp_bridge.h $(SDK_DIR)/tools/psyn.ld
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $< $(LDFLAGS) -o $@

$(BUILD_DIR)/OXIDE.elf: $(SDK_DIR)/engines/oxide.cpp $(SDK_DIR)/include/psyn/psyn_plugin.h $(SDK_DIR)/include/psyn/psyn_cpp_bridge.h $(SDK_DIR)/tools/psyn.ld
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $< $(LDFLAGS) -o $@

HAS_SAMPLE_SLOTS ?= 0
SUPPORTS_IDLE_SLEEP ?= 1
HAS_VOICE_TICK_IDLE ?= 1
HAS_RANDOMIZE_PATCH ?= 1

$(BUILD_DIR)/CHIP.psyn: $(BUILD_DIR)/CHIP.elf $(SDK_DIR)/tools/psyn_builder.py
	$(PYTHON) $(SDK_DIR)/tools/psyn_builder.py \
		--elf $< \
		--out $@ \
		--code-name "CHIP" \
		--display-name "Chiptune" \
		--patch-folder "CHIP" \
		--type-id-wave 12 \
		--type-id-play-tracker 8 \
		--default-voices 4 \
		--max-voices 8 \
		--output-channels 1 \
		--renders-aux 0 \
		--has-sample-slots $(HAS_SAMPLE_SLOTS) \
		--supports-idle-sleep $(SUPPORTS_IDLE_SLEEP) \
		--has-voice-tick-idle $(HAS_VOICE_TICK_IDLE) \
		--has-randomize-patch $(HAS_RANDOMIZE_PATCH)

$(BUILD_DIR)/OXIDE.psyn: $(BUILD_DIR)/OXIDE.elf $(SDK_DIR)/tools/psyn_builder.py
	$(PYTHON) $(SDK_DIR)/tools/psyn_builder.py \
		--elf $< \
		--out $@ \
		--code-name "OXIDE" \
		--display-name "Oxide" \
		--patch-folder "OXIDE" \
		--type-id-wave 0 \
		--type-id-play-tracker 0 \
		--default-voices 4 \
		--max-voices 8 \
		--output-channels 2 \
		--renders-aux 0 \
		--has-sample-slots 1 \
		--supports-idle-sleep 1 \
		--has-voice-tick-idle 1 \
		--has-randomize-patch 1

# Tracker Enhanced engines (openspec upstream-synth-audio-cpu). Their type ids are fixed from 32,
# above upstream's, and stored in patches and projects: never change or reuse one.
# <code name>: source, type id, display name, default voices, max voices
MONO_ENGINE := mono 32 Mono 4 4
GRIT_ENGINE := grit 33 Grit 4 8
POLY_ENGINE := poly 34 Poly 4 6
ENH_HEADERS := $(SDK_DIR)/engines/EngineKit.h $(SDK_DIR)/engines/GritWaves.h $(SDK_DIR)/engines/enh_random.h

define ENH_ENGINE_RULES
$(BUILD_DIR)/$(1).elf: $(SDK_DIR)/engines/$(word 1,$($(1)_ENGINE)).cpp $(ENH_HEADERS) $(SDK_DIR)/include/psyn/psyn_plugin.h $(SDK_DIR)/include/psyn/psyn_cpp_bridge.h $(SDK_DIR)/tools/psyn.ld
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $$< $(LDFLAGS) -o $$@

$(BUILD_DIR)/$(1).psyn: $(BUILD_DIR)/$(1).elf $(SDK_DIR)/tools/psyn_builder.py
	$(PYTHON) $(SDK_DIR)/tools/psyn_builder.py \
		--elf $$< \
		--out $$@ \
		--code-name "$(1)" \
		--display-name "$(word 3,$($(1)_ENGINE))" \
		--patch-folder "$(1)" \
		--type-id-wave $(word 2,$($(1)_ENGINE)) \
		--type-id-play-tracker $(word 2,$($(1)_ENGINE)) \
		--default-voices $(word 4,$($(1)_ENGINE)) \
		--max-voices $(word 5,$($(1)_ENGINE)) \
		--output-channels 1 \
		--renders-aux 0 \
		--has-sample-slots 0 \
		--supports-idle-sleep 1 \
		--has-voice-tick-idle 0 \
		--has-randomize-patch 1
endef
$(foreach e,$(ENH_ENGINES),$(eval $(call ENH_ENGINE_RULES,$(e))))

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean
