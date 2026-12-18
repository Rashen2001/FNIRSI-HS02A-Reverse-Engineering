CFLAGS = -std=c11 -O2 -Wall -Wextra -Werror -pedantic -Isrc
all: replay
replay: src/hs02a.c src/hs02a.h src/replay.c
	$(CC) $(CFLAGS) src/hs02a.c src/replay.c -lm -o replay
test: replay
	$(CC) $(CFLAGS) src/hs02a.c tests/test.c -lm -o test_model
	./test_model
	printf '393 2257 350\n' | ./replay
clean:
	rm -f replay test_model
.PHONY: all clean test
