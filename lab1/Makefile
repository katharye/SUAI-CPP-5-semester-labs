CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra

SRC_DIR = .
OBJ_DIR = obj
BIN_DIR = bin

TARGET = $(BIN_DIR)/orchestra

SRCS = main.cpp \
       keeper.cpp \
       instruments/instrument.cpp \
       instruments/drums.cpp \
       instruments/strings.cpp \
       instruments/winds.cpp \
       myexception/myexception.cpp

OBJS = $(SRCS:%.cpp=$(OBJ_DIR)/%.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(OBJ_DIR)
	@mkdir -p $(OBJ_DIR)/instruments
	@mkdir -p $(OBJ_DIR)/myexception
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

.PHONY: all clean
