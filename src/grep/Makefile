EXECUTABLE = ./s21_grep
FILES = ../common/test_1.txt ../common/test_2.txt ../common/pattern_1.txt
TEMPLATE = I



s21_grep : main.o parser.o options.o
	gcc main.o parser.o options.o -o s21_grep



main.o : main.c parser.h options.h
	gcc -Wall -Wextra -Werror -c main.c -o main.o

parser.o : parser.c parser.h
	gcc -Wall -Wextra -Werror -c parser.c -o parser.o

options.0 : options.c options.h
	gcc -Wall -Wextra -Werror -c options.c -o options.o
	

s21_grep_test :
	bash s21_grep_test.sh > test_result.txt


valgrind_test:
	make rebuild > /dev/null
	@for option in "-e" "-i" "-v" "-c" "-l" "-n" "-h" "-s" "-f" "-o"; do \
		echo "Running Valgrind on option $$option..."; \
		for file in $(FILES); do \
        	echo "File: $$file"; \
            valgrind --leak-check=full $(EXECUTABLE) $$option $(TEMPLATE) $$file 2>&1 | grep "no leaks are possible"; \
            if [ $$? -eq 0 ]; then \
                echo "SUCCESS"; \
            else \
                echo "FAIL"; \
            fi \
        done; \
	done
	make clean > /dev/null




clean :
	rm -f s21_grep *.o

build :
	make s21_grep

rebuild :
	make clean
	make build