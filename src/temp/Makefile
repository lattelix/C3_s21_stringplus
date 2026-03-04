CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11
TARGET = test
LDFLAGS = --coverage
LIBS = $(shell pkg-config --libs check)

SOURCE = $(wildcard *.c)
OBJECTS = $(SOURCE:.c=.o)


all: $(TARGET)

info:
	@echo "$(SOURCE)" "$(OBJECTS)"

$(TARGET): $(OBJECTS) ../../build/s21_string.a
	$(CC) $(LDFLAGS) $^ $(LIBS) -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
	

