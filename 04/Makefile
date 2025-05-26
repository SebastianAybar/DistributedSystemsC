.PHONY: all clean test

BINARIES = bookmyroom_climenu
LIB=libsrc/libroomman.a

ifneq (,$(wildcard src/bookmyroom.x))
BINARIES += bookmyroom_client bookmyroom_server
endif

all: $(LIB) $(BINARIES)

$(BINARIES): src/*.c
	$(MAKE) -C src ../$@

$(LIB):
	$(MAKE) -C libsrc


clean:
	make -C src clean
	rm -f $(BINARIES)

distclean: clean
	$(MAKE) -C src distclean
	$(MAKE) -C libsrc distclean
	rm -f $(BINARIES) *~

test: $(BINARIES)
	@rm -f roommanfile.dat output.txt
	@-killall -q bookmyroom_server | true
	@./bookmyroom_server &
	@sleep 1; cat tests/refinput.txt | ./bookmyroom_client &>output.txt
	@killall bookmyroom_server 
	@-diff output.txt tests/refoutput.txt
