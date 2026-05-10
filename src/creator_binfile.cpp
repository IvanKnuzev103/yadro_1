#include <fstream>
#include <vector>
#include <cstdint>

using namespace std;

int main() {
    vector<int32_t> numbers = {10, 3, 7, 1, 5, 13, 124, 1 ,1 ,1,1,1,24325,124,4324,1234,124,124,12,412,4,124,124,1,24,124,124,12,4,124,124,12,41,2343,27,564325,5246,7534625,45,4657,34254,1325,346543,2514,335,6457,34625,14,356375,64325,143,4235,643425,4134,35463,2514};

    ofstream fout("file_in.bin", ios::binary);
    for (int32_t num : numbers) {
        fout.write(reinterpret_cast<char*>(&num), sizeof(num));
        
    }
    fout.close();
    return 0;
}