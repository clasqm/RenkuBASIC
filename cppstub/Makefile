# RenkuBASIC --- a BASIC programming language for RenkuOS
#
# cppstub/Makefile --- builds rkb_launcher, the Deskbar-aware launcher for
# RenkuBASIC programs. It is deliberately independent of the RenkuBASIC
# CMake build.
#
#   make             build ./rkb_launcher
#   make resources   embed the application signature (needs rc)
#   make clean       remove build products
#
# At run time the launcher needs renkubasic. It looks for it next to itself,
# then on PATH, then in the standard bin directories; set RENKUBASIC_DIR to
# point at the directory that holds it.

CXX      ?= g++
CXXFLAGS ?= -O2 -Wall -Wextra

LDFLAGS  ?=
LDLIBS   ?= -lbe

TARGET   = rkb_launcher
OBJECTS  = rkb_launcher.o

.PHONY: all resources clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) -o $@ $(OBJECTS) $(LDFLAGS) $(LDLIBS)

rkb_launcher.o: rkb_launcher.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# The signature has to be in the executable's resources for the MIME
# database, the Deskbar and "Recent applications" to treat the launcher as
# an application rather than as a plain binary.
resources: $(TARGET)
	rc -o $(TARGET) rkb_launcher.rdef

clean:
	rm -f $(OBJECTS) $(TARGET)
