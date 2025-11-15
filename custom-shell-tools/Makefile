# NO TOCAR / NOT MODIFIED ME ##
CC=gcc
FLAGS=-Wno-implicit-function-declaration
CFLAGS=-I.
###############################

# MODIFIED ME ##

OBJ_SCRIPTER = scripter.o
OBJ_MYGREP   = mygrep.o

all: scripter mygrep

%.o: %.c
	$(CC) $(FLAGS) -c -o $@ $< $(CFLAGS)

scripter: $(OBJ_SCRIPTER)
	$(CC) $(FLAGS) -L. -o $@ $^ $(LIBS)

mygrep: $(OBJ_MYGREP)
	$(CC) $(FLAGS) -L. -o $@ $^ $(LIBS)

clean:
	rm -f ./scripter.o ./scripter ./mygrep.o ./mygrep

