CC = cc
CFLAGS = -Wall -Wextra -O2

TARGET = host-to-ip
SRC = host-to-ip.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)

