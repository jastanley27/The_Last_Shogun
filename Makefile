# libdragon project Makefile
BUILD_DIR = build
SOURCE_DIR = src
include $(N64_INST)/include/n64.mk

ROM = THE_LAST_SHOGUN.z64
OBJS = $(BUILD_DIR)/src/main.o $(BUILD_DIR)/src/game_state.o

.PHONY: all clean test
all: $(ROM)

$(ROM): N64_ROM_TITLE = "THE LAST SHOGUN"
$(BUILD_DIR)/THE_LAST_SHOGUN.elf: $(OBJS)

clean:
	rm -rf $(BUILD_DIR) $(ROM) *.v64

test:
	./tools/run_tests.sh

-include $(wildcard $(BUILD_DIR)/*.d) $(wildcard $(BUILD_DIR)/*/*.d)
