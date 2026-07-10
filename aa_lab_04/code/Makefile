app: main.o url_fnc.o
	g++ main.o url_fnc.o -o app -lcurl -Wall
	mkdir -p ./output

main.o: main.cpp url_fnc.hpp
	g++ -c main.cpp -o main.o -Wall

url_fnc.o: url_fnc.cpp url_fnc.hpp
	g++ -c url_fnc.cpp -o url_fnc.o -Wall

time_msr.o: time_msr.cpp time_msr.hpp url_fnc.hpp
	g++ -c time_msr.cpp -o time_msr.o -Wall

time: url_fnc.o time_msr.o
	g++ url_fnc.o time_msr.o -o time -lcurl -Wall
	mkdir -p ./output

clean:
	rm -rf ./output *.o app time
