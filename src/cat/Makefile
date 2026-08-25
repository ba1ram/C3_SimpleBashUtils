
s21_cat : main.o operFunctions.o errorHundler.o
	gcc main.o operFunctions.o errorHundler.o -o s21_cat



main.o : main.c operFunctions.h errorHundler.h
	gcc -Wall -Wextra -Werror -c main.c -o main.o

operFunctions.o : operFunctions.c operFunctions.h
	gcc -Wall -Wextra -Werror -c operFunctions.c -o operFunctions.o

errorHundler.o : errorHundler.c errorHundler.h
	gcc -Wall -Wextra -Werror -c errorHundler.c -o errorHundler.o 

s21_cat_test :
	bash s21_cat_test.sh > test_result.txt
	
 
clean :
	rm -f s21_cat *.o

build :
	make

rebuild :
	make clean
	make build
