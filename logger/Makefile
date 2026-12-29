TARGET = logger

ROOT_DIR ?= .
BUILD_DIR ?= build
RESULT_LIB ?= $(BUILD_DIR)/lib
RESULT_OBJ ?= $(BUILD_DIR)/obj
RESULT_INCLUDE ?= $(BUILD_DIR)/include

LIB_PREFIX ?= lib
SH_LIB_SUFFIX ?= .so
TARGET_LIB = $(RESULT_LIB)/$(LIB_PREFIX)$(TARGET)$(SH_LIB_SUFFIX)

CXXFLAGS += -std=c++17 -fPIC -MMD -MP -I$(RESULT_INCLUDE) -DSPDLOG_COMPILED_LIB
LDFLAGS += -shared

SOURCES = $(wildcard $(ROOT_DIR)/src/*.cpp)
OBJECTS = $(patsubst $(ROOT_DIR)/src/%.cpp,$(RESULT_OBJ)/%.o,$(SOURCES))
DEPENDS = $(OBJECTS:.o=.d)

all: clear init build

-include $(DEPENDS)

init:
	mkdir -p $(RESULT_LIB)
	mkdir -p $(RESULT_OBJ)
	mkdir -p $(RESULT_INCLUDE)/$(TARGET)
	cp -ru $(ROOT_DIR)/include/* $(RESULT_INCLUDE)/$(TARGET)/

build: init $(TARGET_LIB)

clear:
	rm -rf $(RESULT_OBJ) $(RESULT_INCLUDE) $(RESULT_LIB)

$(TARGET_LIB): $(OBJECTS)
	$(CXX) $(OBJECTS) $(LDFLAGS) $(LDLIBS) -o $@

$(RESULT_OBJ)/%.o: $(ROOT_DIR)/src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

.PHONY: all clear init build
