CC      := gcc
CSTD    := -std=c11
WARN    := -Wall -Wextra -Werror
INCS    := -I.
CFLAGS  := $(CSTD) $(WARN) $(INCS)
LDFLAGS :=
LDLIBS  := -lcheck_pic -lrt -lm -lsubunit -pthread

BUILD_DIR := build
COVER_DIR := coverage

LIB_NAME  := s21_decimal.a
LIB_SRC   := s21_decimal.c
LIB_OBJ   := $(BUILD_DIR)/s21_decimal.o

TEST_SRC  := $(wildcard tests/*.c)
TEST_BIN  := $(BUILD_DIR)/run_tests

COVFLAGS  := -fprofile-arcs -ftest-coverage
COVLD     := --coverage

.PHONY: all s21_decimal.a test run clean \
        gcov_report gcov_report_all gcov_report_src gcov_report_tests \
        prepare_coverage capture_coverage format

all: format s21_decimal.a test run 

format:
	clang-format -i *.c
	clang-format -i *.h
	clang-format -i tests/*.c
	clang-format -i tests/*.h

$(BUILD_DIR):
	@mkdir -p $@

$(LIB_OBJ): $(LIB_SRC) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

s21_decimal.a: $(LIB_OBJ)
	@rm -f $@
	ar rcs $@ $^

$(TEST_BIN): $(TEST_SRC) s21_decimal.a | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(TEST_SRC) s21_decimal.a -o $@ $(LDFLAGS) $(LDLIBS)

test: $(TEST_BIN)

run: $(TEST_BIN)
	@./$<

prepare_coverage:
	@$(MAKE) clean >/dev/null
	@mkdir -p $(BUILD_DIR) $(COVER_DIR)
	@$(MAKE) CFLAGS="$(CFLAGS) $(COVFLAGS)" LDFLAGS="$(LDFLAGS) $(COVLD)" s21_decimal.a >/dev/null
	@$(MAKE) CFLAGS="$(CFLAGS) $(COVFLAGS)" LDFLAGS="$(LDFLAGS) $(COVLD)" test         >/dev/null
	@./$(TEST_BIN) >/dev/null 2>&1

capture_coverage: prepare_coverage
	@lcov -q --directory . --capture --output-file $(COVER_DIR)/coverage.info >/dev/null 2>&1
	@lcov -q --remove   $(COVER_DIR)/coverage.info '/usr/*' '*/.cache/*' \
	      --ignore-errors unused \
	      --output-file $(COVER_DIR)/coverage.info >/dev/null 2>&1

gcov_report: gcov_report_all

gcov_report_all: capture_coverage
	@genhtml -q $(COVER_DIR)/coverage.info --output-directory $(COVER_DIR)/lcov-report-all >/dev/null 2>&1
	@echo "LCOV report (all): $(COVER_DIR)/lcov-report-all/index.html"

gcov_report_src: capture_coverage
	@lcov -q --remove $(COVER_DIR)/coverage.info '*/tests/*' \
	      --ignore-errors unused \
	      --output-file $(COVER_DIR)/coverage-src.info >/dev/null 2>&1
	@genhtml -q $(COVER_DIR)/coverage-src.info --output-directory $(COVER_DIR)/lcov-report-src >/dev/null 2>&1
	@echo "LCOV report (src only): $(COVER_DIR)/lcov-report-src/index.html"

gcov_report_tests: capture_coverage
	@lcov -q --extract $(COVER_DIR)/coverage.info '*/tests/*' \
	      --ignore-errors unused \
	      --output-file $(COVER_DIR)/coverage-tests.info >/dev/null 2>&1
	@genhtml -q $(COVER_DIR)/coverage-tests.info --output-directory $(COVER_DIR)/lcov-report-tests >/dev/null 2>&1
	@echo "LCOV report (tests only): $(COVER_DIR)/lcov-report-tests/index.html"

clean:
	@rm -rf $(BUILD_DIR) $(LIB_NAME) $(COVER_DIR) *.gcda *.gcno *.gcov
