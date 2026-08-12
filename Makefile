CPPFLAGS=-I.
DEPS = address_book.h
SRCS = $(wildcard *.c)
OBJ = $(SRCS:.c=.o)
TARGET = address_book

all: $(TARGET)

%.o: %.c $(DEPS)
	$(CC) -c -o $@ $< $(CFLAGS)

$(TARGET): $(OBJ)
	$(CC) -o $@ $^ $(CFLAGS)

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean