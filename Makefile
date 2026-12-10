
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -O2 -g

TARGET = rasterizer
BUILD_DIR = build

# Find all .cpp files recursively, excluding build/
SOURCES = $(shell find . -type f -name "*.cpp" -not -path "./$(BUILD_DIR)/*")

# Map source files to object files inside build/
OBJECTS = $(patsubst ./%.cpp,$(BUILD_DIR)/%.o,$(SOURCES))

all: $(TARGET)

# Link executable in root
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Compile .cpp files into build/
$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

.PHONY: all clean

CXXFLAGS += -MMD -MP

-include $(OBJECTS:.o=.d)