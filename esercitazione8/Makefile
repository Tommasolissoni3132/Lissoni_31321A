CC = g++
CFLAGS = -Wall -O3 --std=c++11

es8_1.exe : es8_1.o random.o
	$(CC) random.o es8_1.o -o es8_1.exe
es8_2.exe : es8_2.o random.o
	$(CC) random.o es8_2.o -o es8_2.exe
es8_1.o : es8_1.cpp
	$(CC) -c es8_1.cpp -o es8_1.o $(CFLAGS)
es8_2.o : es8_2.cpp
	$(CC) -c es8_2.cpp -o es8_2.o $(CFLAGS)
random.o : random.cpp random.h
	$(CC) -c random.cpp -o random.o $(CFLAGS)
clean :
	rm *.o *.exe seed.out *.dat
