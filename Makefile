all: main
main: Graph.o main.o
	g++ -Wall -Wextra -std=c++17 -O2 Graph.o main.o -o main
Graph.o: Graph.cpp Graph.h
	g++ -Wall -Wextra -std=c++17 -O2 -c Graph.cpp -o Graph.o
main.o: main.cpp Graph.h
	g++ -Wall -Wextra -std=c++17 -O2 -c main.cpp -o main.o
clean:
	rm -f *.o main
