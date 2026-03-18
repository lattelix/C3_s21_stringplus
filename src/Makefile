CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -I.
CHECK_CFLAGS = $(shell pkg-config --cflags check)
LIBS = $(shell pkg-config --libs check)
COVERAGE_FLAGS = --coverage
LDFLAGS = $(COVERAGE_FLAGS)

TARGET_DIR = ../build
TESTS_DIR = ./tests
COVERAGE_DIR = ./coverage
REPORT_DIR = report

MAIN_TEST = s21_string_tests.c

TEST_SOURCES = $(wildcard $(TESTS_DIR)/*.c)
TEST_OBJECTS = $(patsubst $(TESTS_DIR)/%.c, $(TESTS_DIR)/%.o, $(TEST_SOURCES))

LIB_OBJ = $(TARGET_DIR)/s21_string.o
LIB_A = $(TARGET_DIR)/s21_string.a

TEST_EXEC = $(TARGET_DIR)/s21_string_test

.PHONY: all clean start format rebuild report gcov_report

all: $(TEST_EXEC)

$(TARGET_DIR):
	mkdir -p $@

$(COVERAGE_DIR):
	mkdir -p $@

$(LIB_OBJ): s21_string.c | $(TARGET_DIR)
	$(CC) $(CFLAGS) $(COVERAGE_FLAGS) -c $(abspath $<) -o $@

$(LIB_A): $(LIB_OBJ)
	ar rcs $@ $^

$(TESTS_DIR)/%.o: $(TESTS_DIR)/%.c | $(TARGET_DIR)
	$(CC) $(CFLAGS) $(CHECK_CFLAGS) $(COVERAGE_FLAGS) -c $(abspath $<) -o $@

$(TARGET_DIR)/s21_string_tests.o: $(MAIN_TEST) | $(TARGET_DIR)
	$(CC) $(CFLAGS) $(CHECK_CFLAGS) $(COVERAGE_FLAGS) -c $(abspath $<) -o $@

$(TEST_EXEC): $(TARGET_DIR)/s21_string_tests.o $(TEST_OBJECTS) $(LIB_A)
	$(CC) $(CFLAGS) $(LDFLAGS) $^ $(LIBS) -o $@
	chmod +x $@

start: $(TEST_EXEC)
	CK_FORK=no ./$(TEST_EXEC)

gcov_report: clean $(TEST_EXEC)
	CK_FORK=no ./$(TEST_EXEC)
	ln -sf $(abspath s21_string.c) $(TARGET_DIR)/s21_string.c
	ln -sf $(abspath $(MAIN_TEST)) $(TARGET_DIR)/s21_string_tests.c
	lcov --capture --ignore-errors source --directory . --directory $(TARGET_DIR) --output-file coverage.info
	lcov --remove coverage.info '/usr/*' '/opt/*' --ignore-errors unused --output-file coverage.info
	genhtml coverage.info --output-directory $(REPORT_DIR)

report: gcov_report

clean:
	rm -f $(TESTS_DIR)/*.o $(TARGET_DIR)/* $(TESTS_DIR)/*.gc* $(TARGET_DIR)/*.gc* *.gcda *.gcno *.info *.html *.css $(TEST_EXEC)
	rm -rf $(COVERAGE_DIR)/* $(REPORT_DIR)

format:
	clang-format -i ./tests/*.c *.c

rebuild: clean all
