CC =gcc
CFLAGS =-Wall -Werror -Wextra -std=c11 -O2
#FFLAGS =-fsanitize=address -fsanitize=leak -fsanitize=undefined -fsanitize=unreachable
GCOV_FLAG =--coverage

SOURCE_DIR = brick_game/tetris gui/cli
SOURCE =$(foreach dir, $(SOURCE_DIR), $(wildcard $(dir)/s21_*.c))
OBJECTS =$(SOURCE:.c=.o)

GAME_LIB_SOURCE_FILE = brick_game/tetris/s21_tetris.c
GAME_LIB_OBJECT_FILE = brick_game/tetris/s21_tetris.o

INTERFACE_LIB =-lncurses

ifeq ($(shell uname -s), Linux)
	LDLIBS =-lrt -pthread -lsubunit
else
	LDLIBS =
endif

TESTS_DIR = tests/s21_tetris_tests/ tests/s21_tetris_tests/s21_functions_tests
TESTS_SOURCE =$(foreach dir, $(TESTS_DIR), $(wildcard $(dir)/s21_*.c))
TESTS_OBJECTS=$(TESTS_SOURCE:.c=.o)
TEST_NAME =s21_tests
TESTS_LIBS =$(INTERFACE_LIB) -lgcov -lcheck -lm

GCOV_REPORT_NAME =$(TEST_NAME)_gcov_report
REPORT_LIB =gcov_report


all: clean install test

install: uninstall $(OBJECTS)
	mkdir ../games
	$(CC) $(CFLAGS) $(OBJECTS) $(INTERFACE_LIB) -o ../games/tetris

uninstall:
	rm -f ../games/tetris
	rm -rf ../games

dvi:
	doxygen Doxyfile
	open ../materials/tetris_materials/tetris_docs/html/index.html

dist: install
	tar -czf ../tetris.tar.gz ../games

test: clean_testing_files $(OBJECTS) $(TESTS_OBJECTS)
	$(CC) $(CFLAGS) $(TESTS_OBJECTS) $(GAME_LIB_OBJECT_FILE) -o $(TEST_NAME) $(TESTS_LIBS) $(LDLIBS)
	./$(TEST_NAME)
	make clean_gcov_test clean_objects

gcov_report:clean_testing_files clean_gcov_lib $(TESTS_OBJECTS)
	$(CC) $(CFLAGS) $(GCOV_FLAG) $(GAME_LIB_SOURCE_FILE) $(TESTS_OBJECTS) -o $(GCOV_REPORT_NAME) $(TESTS_LIBS) $(LDLIBS)
	./$(GCOV_REPORT_NAME)
	lcov -c  -t "$(GCOV_REPORT_NAME)" -o $(GCOV_REPORT_NAME).info -d .
	genhtml -o $(REPORT_LIB)/html_info $(GCOV_REPORT_NAME).info
	open ./$(REPORT_LIB)/html_info/index.html

	make clean_gcov_test clean_objects

$(OBJECTS): clean_objects
	$(CC) $(CFLAGS) -c $(patsubst %.o,%.c, $@) -o $@ $(LDLIBS)

$(TESTS_OBJECTS):  clean_objects
	$(CC) $(CFLAGS) -c $(patsubst %.o,%.c, $@) -o $@ $(LDLIBS)

valgrind:
	valgrind --tool=memcheck --leak-check=yes ./$(TEST_NAME)

clang:
	clang-format -n --style=Google $(SOURCE_DIR)/* $(TESTS_DIR)/*

cppcheck:
	cppcheck --enable=all $(SOURCE_DIR)/* $(TESTS_DIR)/*

clean_objects:
	rm -f */*.o */*/*.o */*/*/*.o

clean_dvi:
	rm -rf ../materials/tetris_materials/tetris_docs/*/* ../materials/tetris_materials/tetris_docs/* ../materials/tetris_materials/tetris_docs

clean_dist:
	rm -rf ../tetris.tar.gz

clean_gcov_test:
	rm -f *.gcno */*.gcno */*/*.gcno
	rm -f *.gcov */*.gcov */*/*.gcov
	rm -f *.info */*.info */*/*.info
	rm -f *.gcda */*.gcda */*/*.gcda

clean_testing_files:
	rm -f $(TEST_NAME)
	rm -f $(GCOV_REPORT_NAME)
	rm -f high_score.txt

clean_gcov_lib:
	rm -rf $(REPORT_LIB)

clean: clean_objects clean_dvi clean_dist clean_gcov_test clean_testing_files clean_gcov_lib

