CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = pharmacy_system

all: $(TARGET)

$(TARGET): pharmacy_management.c
	$(CC) $(CFLAGS) -o $(TARGET) pharmacy_management.c

clean:
	rm -f $(TARGET) *.o

run: $(TARGET)
	./$(TARGET)
