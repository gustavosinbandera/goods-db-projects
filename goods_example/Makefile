# Makefile para ejemplo GOODS Database
# Requiere: GOODS instalado, variables GOODS_HOME o rutas correctas

CXX      ?= g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2
INCLUDES := -I$(GOODS_HOME)/include -I.
LIBS     := -L$(GOODS_HOME)/lib -lgoods

SRCS := main.cpp persona.cpp repositorio.cpp database_manager.cpp
OBJS := $(SRCS:.cpp=.o)
TARGET := goods_demo

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c -o $@ $<

clean:
	rm -f $(OBJS) $(TARGET)
