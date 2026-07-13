CC = clang
CFLAGS = -Wall -Wextra -Wpedantic -std=c11 -g
SRC = $(wildcard src/*.c)
BIN = build/coyote-http

$(BIN): $(SRC)
	mkdir -p build
	$(CC) $(CFLAGS) $(SRC) -o $(BIN)

run: $(BIN)
	./$(BIN)

clean:
	rm -rf build