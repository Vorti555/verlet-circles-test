# Compiler settings
CXX = g++
CXXFLAGS := -std=c++17 -Wall -Wextra -g

# Directories
SRC     := src
INCLUDE := include
LIB     := lib
OUTPUT  := output

# Detect OS for executable extension and commands
ifeq ($(OS),Windows_NT)
    MAIN    := main.exe
    RM      := del /q /f
    MD      := mkdir
    FIXPATH = $(subst /,\,$1)
else
    MAIN    := main
    RM      := rm -f
    MD      := mkdir -p
    FIXPATH = $1
endif

# Output path for the final executable
OUTPUTMAIN := $(call FIXPATH,$(OUTPUT)/$(MAIN))

# Find all source files and header directories recursively
SOURCES := $(shell find $(SRC) -name "*.cpp" 2>/dev/null || dir /s /b $(SRC)\*.cpp 2>nul)
ifeq ($(SOURCES),)
    # Fallback pure GNU make search if find/dir isn't available
    SOURCES := $(wildcard $(SRC)/*.cpp) $(wildcard $(SRC)/*/*.cpp)
endif

OBJECTS := $(SOURCES:.cpp=.o)
DEPS    := $(OBJECTS:.o=.d)

# Include and library flags
# Include and library flags
INCLUDES := -I$(INCLUDE)
LIBS     := -L$(LIB) -lraylib -lopengl32 -lgdi32 -lwinmm # -mwindows

# Targets
all: $(OUTPUT) $(MAIN)
	@echo Build complete: $(OUTPUTMAIN)

$(OUTPUT):
	$(MD) $(OUTPUT)

$(MAIN): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -o $(OUTPUTMAIN) $(OBJECTS) $(LIBS)

# Include dependency files for automatic header tracking
-include $(DEPS)

# Compile source files into object files and generate dependency files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c -MMD $< -o $@

clean:
	$(RM) $(call FIXPATH,$(OUTPUTMAIN))
	$(RM) $(call FIXPATH,$(OBJECTS))
	$(RM) $(call FIXPATH,$(DEPS))
	@echo Cleanup complete!

run: all
	$(OUTPUTMAIN)