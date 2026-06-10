CC = g++
CFLAGS = -Wall -O3 --std=c++11

es2_1.exe : es2_1.o random.o
	$(CC) random.o es2_1.o -o es2_1.exe
es2_1.o : es2_1.cpp
	$(CC) -c es2_1.cpp -o es2_1.o $(CFLAGS)
es2_2.exe : es2_2.o random.o
	$(CC) random.o es2_2.o -o es2_2.exe
es2_2.o : es2_2.cpp
	$(CC) -c es2_2.cpp -o es2_2.o $(CFLAGS)
random.o : random.cpp random.h
	$(CC) -c random.cpp -o random.o $(CFLAGS)
clean :
	rm *.o *.exe seed.out *.dat
