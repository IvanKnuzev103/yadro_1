#include <fstream>
#include <iostream>
#include <cstdint>

using namespace std;

int main() {
    ifstream fin("file_in.bin", ios::binary);

    if (!fin) {
        cerr << "Cannot open file\n";
        return 1;
    }

    int32_t value;

    while (fin.read(reinterpret_cast<char*>(&value), sizeof(value))) {
        cout << value << " ";
    }

    cout << endl;
    return 0;
}