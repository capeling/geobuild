CC = gcc
CFLAGS = -Wall -Wextra -pedantic -O3 -march=native
SRC = main.c
OBJ = $(SRC:.c=.o)
EXE = geobuild

all: $(EXE)

.c.o:
	$(CC) -c $(CFLAGS) $<

$(EXE): $(OBJ)
	$(CC) -o $@ $(OBJ)

clean:
	rm -f $(OBJ) $(EXE)

run: $(EXE)
	./$(EXE)
