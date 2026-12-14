CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -O2 -g -MMD -MP

TARGET = rasterizer

# Recursive wildcard function in pure GNU Make (replaces Unix 'find')
rwildcard = $(foreach d,$(wildcard $(1:=/*)),$(call rwildcard,$d,$2) $(filter $(subst *,%,$2),$d))

# Find all .cpp files recursively
SOURCES = $(patsubst ./%,%,$(call rwildcard,.,*.cpp))
OBJECTS = $(SOURCES:.cpp=.o)
DEPS = $(SOURCES:.cpp=.d)

# OS-specific binary path and clean command
ifeq ($(OS),Windows_NT)
    BIN = $(TARGET).exe
    CLEAN_FILES = $(subst /,\,$(OBJECTS) $(DEPS) $(BIN))
    RM = for %%f in ($(CLEAN_FILES)) do @if exist "%%f" del /q "%%f"
else
    BIN = $(TARGET)
    RM = rm -f $(OBJECTS) $(DEPS) $(BIN)
endif

all: $(TARGET)

# Alias so 'make rasterizer' works on both Windows and Linux
$(TARGET): $(BIN)

# Link executable in root
$(BIN): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Compile .cpp files in-place
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	@$(RM)

.PHONY: all clean $(TARGET)

-include $(DEPS)