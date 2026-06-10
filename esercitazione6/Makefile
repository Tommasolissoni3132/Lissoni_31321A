CXX = g++
CXXFLAGS = -O3 -std=c++17 -Wall

THERMO = thermo
MAG = mag

all: $(THERMO) $(MAG)

$(THERMO): cv_E_chi.o random.o
	$(CXX) $(CXXFLAGS) $^ -o $@

$(MAG): mag.o random.o
	$(CXX) $(CXXFLAGS) $^ -o $@

cv_E_chi.o: cv_E_chi.cpp random.h
	$(CXX) $(CXXFLAGS) -c $<

mag.o: mag.cpp random.h
	$(CXX) $(CXXFLAGS) -c $<

random.o: random.cpp random.h
	$(CXX) $(CXXFLAGS) -c random.cpp

run_thermo_gibbs:
	./$(THERMO) 1

run_thermo_metro:
	./$(THERMO) 2

run_mag_gibbs:
	./$(MAG) 1

run_mag_metro:
	./$(MAG) 2

clean:
	rm -f *.o $(THERMO) $(MAG) *.dat
