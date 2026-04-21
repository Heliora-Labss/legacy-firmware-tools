CC ?= cc
CFLAGS = -Wall -O2

hlx_boottool: src/hlx_boottool.c
	$(CC) $(CFLAGS) -o $@ $<
