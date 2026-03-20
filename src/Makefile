#TODO По заданию: Предусмотри Makefile для сборки библиотеки и тестов 
# (с целями all, clean, test, s21_string.a, gcov_report).

CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Werror -I.
LDFLAGS = --coverage
LIBS = $(shell pkg-config --libs check)

TARGET_DIR = ../build
TESTS_DIR = ./tests
COVERAGE_DIR = ./coverage

MAIN_TEST = s21_string_tests.c

TEST_SOURCES = $(wildcard $(TESTS_DIR)/*.c)
TEST_OBJECTS = $(patsubst $(TESTS_DIR)/%.c, $(TESTS_DIR)/%.o, $(TEST_SOURCES))

LIB_OBJ = $(TARGET_DIR)/s21_string.o
LIB_A = $(TARGET_DIR)/s21_string.a

LIB_OBJ_T = $(TARGET_DIR)/gcov_s21_string.o
LIB_A_T = $(TARGET_DIR)/gcov_s21_string.a

TEST_EXEC = $(TARGET_DIR)/s21_string_test

.PHONY: all clean test gcov_report

all: s21_string.a

s21_string.a: $(LIB_A)


$(TARGET_DIR):
	mkdir -p $@

$(COVERAGE_DIR):
	mkdir -p $@

$(LIB_OBJ): s21_string.c | $(TARGET_DIR)
	$(CC) $(CFLAGS)  -c $< -o $@

$(LIB_A): $(LIB_OBJ)
	ar rcs $@ $^
	cp $(LIB_A) ./.
	cp $(LIB_A) ./libs21_string.a


$(LIB_OBJ_T): s21_string.c | $(TARGET_DIR)
	$(CC) --coverage $(CFLAGS)  -c $< -o $@

$(LIB_A_T): $(LIB_OBJ_T)
	ar rcs $@ $^
	cp $(LIB_A_T) ./gcov_s21_string.a
	cp $(LIB_A_T) ./libgcov_s21_string.a

$(TESTS_DIR)/%.o: $(TESTS_DIR)/%.c | $(TARGET_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET_DIR)/s21_string_tests.o: $(MAIN_TEST) | $(TARGET_DIR)
	$(CC) $(CFLAGS)  -c $< -o $@ 

$(TEST_EXEC): $(TARGET_DIR)/s21_string_tests.o $(TEST_OBJECTS) $(LIB_A_T)
	$(CC) $(CFLAGS) $(LDFLAGS) $^ $(LIBS) -o $@
	chmod +x $@

test: $(TEST_EXEC)
	./$(TEST_EXEC)
#TODO добавил all, потому что при формировании репорта базовая библиотека должна остаться, имхо)
gcov_report: clean all $(TEST_EXEC) | $(COVERAGE_DIR)
	./$(TEST_EXEC)
	gcovr -r . --object-directory=../build/ --html --html-details -o $(COVERAGE_DIR)/coverage.html

clean:
	rm -f $(TESTS_DIR)/*.o $(TARGET_DIR)/* $(TESTS_DIR)/*.gc* *.html *.css $(TEST_EXEC) $(COVERAGE_DIR)/* *.o *.a

format:
	cp ../materials/linters/.clang-format .
	clang-format -i ./tests/*.[hc] *.[hc]
	clang-format -n ./tests/*.[hc] *.[hc]

check:
	cppcheck --enable=All *.c *.h ./tests/*.c
#TODO убрал тесты, потому что rebuild - пересборка проекта, а цель проекта - библиотека
rebuild: clean all
