# Makefile Exercise Sheet 01 
#
# This is the Makefile for the first exercise sheet. 
#
# Lines beginning with a "#" are comments.
# All characters after this are ignored by the program make.

# The following expression defines ae variable "CFLAGS",
# containing default arguments for the compiler call.
CFLAGS = -std=c11 -D_GNU_SOURCE -Og -g -W -Wall -Wno-unused-parameter \
         -Werror=implicit-function-declaration -Wfatal-errors -pthread

.PHONY: all clean distclean test

BINARIES := helloworld callby splitfile 

# The following expression describes a rule:
# - the part left of the colon describes a "target"
# - the part right of the colon lists one ore more dependencies
# - dependencies are either targets or files
#
# The first rule will be executed per default if no other rule is explicitly called:
# all programs shall be built.
all: $(BINARIES) 

# Instruction on how the target shall be built.
# Variables in $(variablename) are replaced appropriately.
helloworld: src/helloworld.c
	$(CC) $(CFLAGS) -o helloworld src/helloworld.c

# Same as above. The built-in variable $@ contains the target of the rule.
# The built-in variable $< contains the first dependency of the rule.
callby: src/callby.c
	$(CC) $(CFLAGS) -o $@ $<

splitfile: src/splitfile.c
	$(CC) $(CFLAGS) -o $@ $<

# Clean-up rule: delete all binary files.
clean:
	@rm -f $(BINARIES) 

distclean: clean

test: $(BINARIES) 
	@python3 ./tests/test_helloworld.py
	@python3 ./tests/test_callby.py
	@python3 ./tests/test_splitfile.py
