CC = g++
CFLAGS = -Wall -O3 --std=c++11

es9_1.exe : es9_1.o random.o
	$(CC) random.o es9_1.o -o es9_1.exe
es9_1.o : es9_1.cpp
	$(CC) -c es9_1.cpp -o es9_1.o $(CFLAGS)
random.o : random.cpp random.h
	$(CC) -c random.cpp -o random.o $(CFLAGS)
clean :
	rm *.o es9_1.exe seed.out *.dat
