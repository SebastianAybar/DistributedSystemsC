# Makefile Exercise Sheet 03
CC=gcc
# Command to auto-generate dependencies with gcc
DEPCC=$(CC) -MM $(CFLAGS)

# Additional flags to pass to gcc:
# -g : generate debug information so we can use gdb to debug
# -I <dir> : look in directory <dir> for additional .h files
CFLAGS=-g -Iinclude -Ilibsrc/include
# all warnings + warnings are considered as errors
CFLAGS+= -Wall -Werror

CFLAGS+=-D_XOPEN_SOURCE -D_DEFAULT_SOURCE

# Linker options: link program against libroomman.a
# to be found in directory ../libsrc
LDLIBS=-Llibsrc -lroomman
LIB=libsrc/libroomman.a

# compile all .c files found in this directory
FILES=$(shell find ./src/ -name '*.c')

.PHONY: all debug clean distclean test

BINARY_SERVER = bookmyroom_server 

OBJS=$(FILES:.c=.o)
DEPS=.depend

all: $(BINARY_SERVER)

debug: CFLAGS += -DEBUG=1

debug: all

-include $(DEPS)

$(BINARY_SERVER): $(OBJS) $(LIB)
	$(CC) $^ -o $@ $(LDLIBS) $(LDFLAGS)

$(LIB):
	make -C libsrc

$(DEPS):
	$(DEPCC) $(FILES) >$(DEPS)

clean:
	@rm -f $(OBJS) $(DEPS)
	@rm -f $(BINARY_SERVER)

distclean: clean
	rm -f $(PROGS) *~ 
	rm -rf $(DOC)

test: $(BINARY_SERVER)
	python3 tests/bookmyroom_tests.py
