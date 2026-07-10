app: main.o thr_fnc.o
	g++ main.o thr_fnc.o -o app -Wall
	mkdir -p ./output

main.o: main.cpp thr_fnc.hpp
	g++ -c main.cpp -o main.o -Wall

thr_fnc.o: thr_fnc.cpp thr_fnc.hpp
	g++ -c thr_fnc.cpp -o thr_fnc.o -Wall

clean:
	rm -rf ./output *.o app
