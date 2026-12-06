CXX      ?= c++
CXXFLAGS ?= -std=c++20 -Wall -Wextra -Wpedantic -g
BUILD    := build
TARGET   := $(BUILD)/nes

SRCS := $(wildcard src/*.cpp)
OBJS := $(SRCS:src/%.cpp=$(BUILD)/%.o)
DEPS := $(OBJS:.o=.d)

.PHONY: all run clean debug strict

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD)/%.o: src/%.cpp | $(BUILD)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(BUILD):
	mkdir -p $@

run: $(TARGET)
	./$(TARGET) $(ROM)

# Each variant builds into its own folder, so switching flags never reuses stale objects.
debug:
	$(MAKE) BUILD=$(BUILD)/debug CXXFLAGS="$(CXXFLAGS) -fsanitize=address -fno-omit-frame-pointer"

strict:
	$(MAKE) BUILD=$(BUILD)/strict CXXFLAGS="$(CXXFLAGS) -Wconversion -Wsign-conversion"

clean:
	rm -rf $(BUILD)

-include $(DEPS)
