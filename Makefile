CC = cc
CFLAGS = -Wall -Wextra -pedantic -O3 -march=native
SRC = main.c config.c
OBJ = $(SRC:.c=.o)
EXE = geobuild

all: $(EXE)

.c.o:
	$(CC) -c $(CFLAGS) $<

$(EXE): $(OBJ)
	$(CC) -o $@ $(OBJ)

clean:
	rm -f $(OBJ) $(EXE)

install: $(EXE)
	cp ./$(EXE) /usr/local/bin/$(EXE)
