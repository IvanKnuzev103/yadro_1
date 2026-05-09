all: tape_sort

tape_sort:
	g++ -std=c++17 -O2 -o tape_sort main.cpp

run: tape_sort
	./tape_sort file_in.bin file_out.bin

clean:
	rm -f tape_sort
	rm -rf tmp