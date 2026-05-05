CC = g++
CFLAGS = --std=c++20 -Wall -Werror -pedantic -g
LIB = -lsfml-graphics -lsfml-audio -lsfml-window -lsfml-system -lboost_unit_test_framework

SRC = RandWriter.cpp TextWriter.cpp
DEPS = RandWriter.hpp

OBJ = $(SRC:.cpp=.o)
TEST_OBJ = $(TEST_SRC:.cpp=.o)

PROGRAM = TextWriter
STATIC_LIB = TextWriter.a

.PHONY: all clean lint

all: $(PROGRAM)

$(STATIC_LIB): RandWriter.o
	ar rcs $(STATIC_LIB) RandWriter.o

%.o: %.cpp $(DEPS)
	$(CC) $(CFLAGS) -c $<

$(PROGRAM): $(OBJ) $(STATIC_LIB)
	$(CC) $(CFLAGS) -o $@ $^ $(LIB)

clean:
	rm -f *.o $(PROGRAM) $(STATIC_LIB)

