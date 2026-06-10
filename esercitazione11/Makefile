CC = g++
CFLAGS = -Wall -O3 --std=c++11

es11_1.exe : es11_1.o random.o
	$(CC) random.o es11_1.o -o es11_1.exe
es11_2.exe : es11_2.o random.o
	$(CC) random.o es11_2.o -o es11_2.exe
es11_3.exe : es11_3.o random.o
	$(CC) random.o es11_3.o -o es11_3.exe
es11_1.o : es11_1.cpp
	$(CC) -c es11_1.cpp -o es11_1.o $(CFLAGS)
es11_2.o : es11_2.cpp
	$(CC) -c es11_2.cpp -o es11_2.o $(CFLAGS)
es11_3.o : es11_3.cpp
	$(CC) -c es11_3.cpp -o es11_3.o $(CFLAGS)
random.o : random.cpp random.h
	$(CC) -c random.cpp -o random.o $(CFLAGS)
clean :
	rm *.o *.exe seed.out *.dat
