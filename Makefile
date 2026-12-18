CC = gcc
CFLAGS = -Wall -Wextra

ifeq ($(OS),Windows_NT)
    TARGET = mypreprocessor.exe
else
    TARGET = mypreprocessor
endif

SOURCES = main.c comment_removal.c file_inclusion.c macro_handler.c

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET) *.o

.PHONY: all clean