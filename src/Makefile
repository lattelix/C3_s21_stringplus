#TODO По заданию: Предусмотри Makefile для сборки библиотеки и тестов 
# (с целями all, clean, test, s21_string.a, gcov_report).

CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -I.
LDFLAGS = --coverage
CHECK_CFLAGS = $(shell pkg-config --cflags check)
LIBS = $(shell pkg-config --libs check)

TARGET_DIR = ../build
TESTS_DIR = ./tests
COVERAGE_DIR = ./coverage

MAIN_TEST = s21_string_tests.c

TEST_SOURCES = $(wildcard $(TESTS_DIR)/*.c)
TEST_OBJECTS = $(patsubst $(TESTS_DIR)/%.c, $(TESTS_DIR)/%.o, $(TEST_SOURCES))

LIB_OBJ = $(TARGET_DIR)/s21_string.o
LIB_A = $(TARGET_DIR)/s21_string.a

TEST_EXEC = $(TARGET_DIR)/s21_string_test

.PHONY: all clean start

all: $(TEST_EXEC)

$(TARGET_DIR):
	mkdir -p $@

$(COVERAGE_DIR):
	mkdir -p $@

$(LIB_OBJ): s21_string.c | $(TARGET_DIR)
	$(CC) --coverage $(CFLAGS)  -c $< -o $@

$(LIB_A): $(LIB_OBJ)
	ar rcs $@ $^

$(TESTS_DIR)/%.o: $(TESTS_DIR)/%.c | $(TARGET_DIR)
	$(CC) $(CFLAGS) $(CHECK_CFLAGS)  -c $< -o $@

$(TARGET_DIR)/s21_string_tests.o: $(MAIN_TEST) | $(TARGET_DIR)
	$(CC) $(CFLAGS) $(CHECK_CFLAGS)  -c $< -o $@ 

$(TEST_EXEC): $(TARGET_DIR)/s21_string_tests.o $(TEST_OBJECTS) $(LIB_A)
	$(CC) $(CFLAGS) $(LDFLAGS) $^ $(LIBS) -o $@
	chmod +x $@

start: $(TEST_EXEC)
	./$(TEST_EXEC)

report: rebuild | $(COVERAGE_DIR)
	./$(TEST_EXEC)
	rm -f $(COVERAGE_DIR)/*
	gcovr -r . --object-directory=../build/ --html --html-details -o $(COVERAGE_DIR)/coverage.html

clean:
	rm -f $(TESTS_DIR)/*.o $(TARGET_DIR)/* $(TESTS_DIR)/*.gc* *.html *.css $(TEST_EXEC) $(COVERAGE_DIR)/*

format:
	clang-format -i ./tests/*.c *.c

rebuild: clean all
