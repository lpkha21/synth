
CC = gcc

CFLAGS = -Wall -Wextra -Iinclude -MMD -MP
LDFLAGS = -ldl -lpthread -lm

TARGET = build/synth

SRC = $(wildcard src/*.c)
OBJ = $(patsubst src/%.c, build/%.o, $(SRC))
DEP = $(OBJ:.o=.d)

.PHONY: all clean debug release compile_commands

all: release

build:
	mkdir -p build

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) $(BUILD_FLAGS) -c $< -o $@

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $@ $(LDFLAGS) $(BUILD_FLAGS)

-include $(DEP)

debug:
	$(MAKE) clean
	$(MAKE) BUILD_FLAGS="-g -O0" $(TARGET)

release:
	$(MAKE) clean
	$(MAKE) BUILD_FLAGS="-O2" $(TARGET)

commands:
	bear -- $(MAKE) clean all

clean:
	rm -rf build

