CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -I.
TARGET   = lab2
SRCS     = main.cpp myexception/myexception.cpp \
           quest1/route.cpp quest1/routelist.cpp quest1/menu.cpp \
           quest2/menu.cpp quest2/wordfilter.cpp
OBJS     = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
