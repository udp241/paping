CXX = g++
CXXFLAGS = -O2 -s
SRC = $(wildcard src/*.cpp)

ifneq ($(OS),Windows_NT)
ifneq ($(findstring mingw,$(CXX)),)
OS = Windows_NT
endif
endif

ifeq ($(OS),Windows_NT)
BIN = paping.exe
SRC += src/gettimeofday.c
RES = paping.res
LIBS = -static -lws2_32
WINDRES = $(if $(findstring mingw,$(CXX)),$(subst g++,windres,$(CXX)),windres)
RM = cmd /c del
else
BIN = paping
endif

$(BIN): $(SRC) $(wildcard src/*.h) $(RES)
	$(CXX) $(CXXFLAGS) $(SRC) $(RES) -o $@ $(LIBS)

paping.res: paping.rc res/paping.ico
	$(WINDRES) $< -O coff -o $@

clean:
	$(RM) $(BIN) paping.res

.PHONY: clean
