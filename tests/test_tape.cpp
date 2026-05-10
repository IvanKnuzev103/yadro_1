#define CATCH_CONFIG_MAIN
#include "catch2/catch_all.hpp"
#include "tape.h"
#include "config.h"
#include "sorter.h"
#include <filesystem>
#include <fstream>
#include <vector>

namespace fs = std::filesystem;
using namespace std;

TEST_CASE("Tape basic operations", "[tape]") {

    fs::remove("bin/test.bin");
    ofstream("bin/test.bin", ios::binary).close();

    TapeConfig cfg;
    Tape tape("bin/test.bin", cfg);

    tape.write(42);
    tape.rewind();

    int32_t val;
    tape.read(val);
    REQUIRE(val == 42);

    tape.write(100);
    tape.right_move();
    tape.write(200);

    tape.rewind();
    tape.read(val);
    REQUIRE(val == 100);

    tape.right_move();
    tape.read(val);
    REQUIRE(val == 200);

    fs::remove("bin/test.bin");
}

TEST_CASE("Load config", "[config]") {

    ofstream cfg_file("bin/test_cfg.txt");
    cfg_file << "read_delay_ms=10\nwrite_delay_ms=20\n";
    cfg_file.close();
    TapeConfig c = load_config("bin/test_cfg.txt");
    
    REQUIRE(c.read_delay == 10);
    REQUIRE(c.write_delay == 20);

    fs::remove("bin/test_cfg.txt");
}

TEST_CASE("Sorting works", "[sort]") {

    fs::remove_all("tmp");
    vector<int32_t> input = {5, 3, 1, 4, 2};

    ofstream fin("bin/in.bin", ios::binary);
    for (int32_t v : input){
        fin.write(reinterpret_cast<char*>(&v), sizeof(v));
    }

    fin.close();
    TapeConfig cfg;
    create_sorted_blocks_tape("bin/in.bin", cfg);
    merge_blocks_tape("bin/out.bin", cfg);  

    ifstream fout("bin/out.bin", ios::binary);
    vector<int32_t> result;
    int32_t v;

    while (fout.read(reinterpret_cast<char*>(&v), sizeof(v)))
        result.push_back(v);

    vector<int32_t> expected = {1, 2, 3, 4, 5};
    REQUIRE(result == expected);

    fs::remove("bin/in.bin");
    fs::remove("bin/out.bin");
    fs::remove_all("tmp");
}