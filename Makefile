CC = gcc
CFLAGS = -Wall -Wextra -g
TARGET = server
SRC = main.c

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)
