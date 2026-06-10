CXX = mpicxx
CXXFLAGS = -Wall -O3 --std=c++11

TARGET = es10_2
SRCS = es10_2.cpp random.cpp

OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $<

run:
	mpiexec --oversubscribe -np 11 ./$(TARGET)

clean:
	rm -f *.o $(TARGET)

clean_output:
	rm -f *.txt

distclean: clean clean_output