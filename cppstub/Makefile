# RenkuBASIC --- a BASIC programming language for RenkuOS
#
# cppstub/Makefile --- builds a launcher stub for one RenkuBASIC program.
# It is deliberately independent of the RenkuBASIC CMake build.
#
#   make AllInOne.yab   build ./AllInOne, which starts AllInOne.yab
#   make clean          remove build products
#
# One stub is built per program, and the stub is named after the program: the
# launcher AllInOne starts AllInOne.yab, which it looks for next to itself and
# otherwise in the current directory. Put the stub in the same directory as
# renkubasic, or on PATH, or set RENKUBASIC_DIR to the directory that holds
# renkubasic.
#
# The stub is a plain ELF executable (application/x-vnd.Be-elfexecutable). It
# carries no application resources, so RenkuOS gives it the default launch
# flags, B_MULTIPLE_LAUNCH, and the Deskbar names it after the file: the entry
# reads "AllInOne", not the interpreter's name. At run time the launcher takes
# its application signature from its own file name, so each launcher has its
# own Deskbar entry. If the file has an app signature resource, that signature
# is used instead.

CXX      ?= g++
CXXFLAGS ?= -O2 -Wall -Wextra

LDFLAGS  ?=
LDLIBS   ?= -lbe

# The program to build a stub for comes from the command line: `make X.yab`
# builds the stub X. `make clean` is the one goal that does not name a program.
PROGRAM := $(filter-out clean,$(MAKECMDGOALS))
BINARY  := $(basename $(PROGRAM))

OBJECT  = rkb_launcher.o

.PHONY: all $(PROGRAM) clean

ifeq ($(PROGRAM),)
all:
	@echo "Usage: make <program>.yab"
	@echo ""
	@echo "For example:"
	@echo "    make AllInOne.yab"
	@echo ""
	@echo "builds ./AllInOne, which starts renkubasic with AllInOne.yab."
	@exit 1
else

all: $(PROGRAM)

# The goal is the program file, but the stub is what gets linked. The goal is
# phony, so the stub is relinked only when its own sources change, whether or
# not the program file is newer than the stub.
$(PROGRAM): $(BINARY)
	@if [ ! -f "$@" ]; then \
		echo "note: $@ is not in this directory; the stub looks for it next to itself"; \
	fi

$(BINARY): $(OBJECT)
	$(CXX) -o $@ $(OBJECT) $(LDFLAGS) $(LDLIBS)

endif

$(OBJECT): rkb_launcher.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECT) $(BINARY)
