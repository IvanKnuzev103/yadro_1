#include "tape.h"
#include "config.h"
#include "sorter.h"
#include <iostream>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 3) {
        cerr << "Usage: " << argv[0] << " input_file output_file" << endl;
        return 1;
    }

    string input_file = argv[1];
    string output_file = argv[2];

    TapeConfig cfg = load_config("conf.txt");

    create_sorted_blocks_tape(input_file, cfg);
    merge_blocks_tape(output_file, cfg);

    ifstream fin(output_file, ios::binary);
    int32_t val;
    cout << "Sorted: ";
    while (fin.read(reinterpret_cast<char*>(&val), sizeof(val))) cout << val << " ";
    cout << endl;

    return 0;
}