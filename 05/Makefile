# Compile with gcc
CC=gcc
# Command to auto-generate dependencies with gcc
DEPCC=$(CC) -MM $(CFLAGS)

# Additional flags to pass to gcc:
# -g : generate debug information so we can use gdb to debug
# -I <dir> : look in directory <dir> for additional .h files
CFLAGS+=-g -Iinclude  #-DEBUG
# all warnings + warnings are considered as errors
CFLAGS+= -Wall -Werror
CFLAGS+=-D_XOPEN_SOURCE -D_DEFAULT_SOURCE

# Linker options: link program against libcurl.a
# to be found in directory ../libsrc
LDLIBS=-lcurl

DOC=doc

# compile all .c files found in this directory
FILES=$(shell find ./src/ -name '*.c')

BINARY_CLIENT = restbookmyroom_cli

SOLIB = restserver/roomman/libroomman.so

OBJS=$(FILES:.c=.o)
DEPS=.depend

.PHONY: all test clean
 
all: $(BINARY_CLIENT)  $(SOLIB)

-include $(DEPS)

$(BINARY_CLIENT): $(OBJS)
	$(CC) $^ -o $@ $(LDLIBS) $(LDFLAGS)

$(DEPS):
	$(DEPCC) $(FILES) >$(DEPS)

$(SOLIB):
	make -C restserver/roomman libroomman.so

clean:
	rm -f $(OBJS) $(DEPS)
	rm -f $(BINARY_CLIENT)

distclean: clean
	rm -f $(PROGS) *~ 
