CXX = g++
CXXFLAGS = -std=c++20 -fsanitize=address -g -I../include
LDFLAGS = -fsanitize=address

all: hw04

artist.o: artist.cpp ../include/artistList.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

artistList.o: artistList.cpp ../include/artistList.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

parse_csv.o: parse_csv.cpp ../include/artistList.hpp ../include/parse_csv.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

main.o: main.cpp ../include/artistList.hpp ../include/parse_csv.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

hw04: artist.o artistList.o parse_csv.o main.o
	$(CXX) $^ -o $@ $(LDFLAGS)

clean:
	rm -f *.o hw04