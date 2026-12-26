CXX = g++
CXXFLAGS = -O2 -s
SRC = $(wildcard src/*.cpp)

ifeq ($(OS),Windows_NT)
BIN = paping.exe
SRC += src/gettimeofday.c
LIBS = -static -lws2_32
RM = cmd /c del
else
BIN = paping
endif

$(BIN): $(SRC) $(wildcard src/*.h)
	$(CXX) $(CXXFLAGS) $(SRC) -o $@ $(LIBS)

clean:
	$(RM) $(BIN)

.PHONY: clean
