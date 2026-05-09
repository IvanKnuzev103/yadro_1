#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>
#include <queue>
#include <vector>
#include <thread>
#include <chrono>
#include <cstdint>
#include <algorithm>
#include "Tape.h"

namespace fs = std::filesystem;
using namespace std;

constexpr size_t BLOCK_BYTES = 50;

struct TapeConfig {
    int read_delay = 0;
    int write_delay = 0;
    int move_delay = 0;
    int rewind_delay = 0;
};

TapeConfig load_config(const string& path) {
    TapeConfig cfg;
    try {
        ifstream file(path);
        string line;
        while (getline(file, line)) {
            auto pos = line.find('=');
            if (pos == string::npos) continue;
            string key = line.substr(0, pos);
            int value = stoi(line.substr(pos + 1));
            if (key == "read_delay_ms") cfg.read_delay = value;
            if (key == "write_delay_ms") cfg.write_delay = value;
            if (key == "move_delay_ms") cfg.move_delay = value;
            if (key == "rewind_delay_ms") cfg.rewind_delay = value;
        }
    } catch (const exception& e) {
        cerr << "Error reading config: " << e.what() << endl;
    }
    return cfg;
}

void delay(int ms) { 
    this_thread::sleep_for(chrono::milliseconds(ms)); 
}

class Tape : public ITape {
    string file;
    TapeConfig cfg;
    size_t head = 0;
public:
    Tape(const string& f, const TapeConfig& c) : file(f), cfg(c) {}

    bool read(int32_t& value) override {
        try {
            delay(cfg.read_delay);
            ifstream fin(file, ios::binary);
            fin.seekg(head * sizeof(int32_t));
            return static_cast<bool>(fin.read(reinterpret_cast<char*>(&value), sizeof(value)));
        } catch (const exception& e) {
            cerr << "Read error: " << e.what() << endl;
            return false;
        }
    }

    void write(int32_t value) override {
        try {
            delay(cfg.write_delay);
            fstream fout(file, ios::binary | ios::in | ios::out);
            fout.seekp(head * sizeof(int32_t));
            fout.write(reinterpret_cast<char*>(&value), sizeof(value));
        } catch (const exception& e) {
            cerr << "Write error: " << e.what() << endl;
        }
    }

    void right_move() override { 
        delay(cfg.move_delay); 
        ++head; 
    }

    void left_move() override  { 
        delay(cfg.move_delay); 
        if (head > 0) {
            head--;
        } else {
            head = 0;
        } 
    }

    void rewind() override     { 
        delay(cfg.rewind_delay); 
        head = 0; 
    }
};

void create_sorted_blocks(const string& input_path, size_t block_bytes) {
    try {
        fs::remove_all("tmp");
        fs::create_directory("tmp");
        ifstream fin(input_path, ios::binary);
        vector<int32_t> buffer;
        const size_t block_size = block_bytes / sizeof(int32_t);
        int32_t value;
        int id = 0;

        while (fin) {
            buffer.clear();
            for (size_t i = 0; i < block_size && fin.read(reinterpret_cast<char*>(&value), sizeof(value)); ++i)
                buffer.push_back(value);

            if (!buffer.empty()) {
                sort(buffer.begin(), buffer.end());
                ofstream fout("tmp/block_" + to_string(id++) + ".bin", ios::binary);
                for (int32_t v : buffer) fout.write(reinterpret_cast<char*>(&v), sizeof(v));
            }
        }
    } catch (const exception& e) {
        cerr << "Error creating blocks: " << e.what() << endl;
    }
}

struct Node { 
    int32_t value;
    int idx;
    bool operator>(const Node& other) const { return value > other.value; }
};

void merge_blocks(const string& output_path) {
    try {
        vector<ifstream> files;
        priority_queue<Node, vector<Node>, greater<Node>> pq;
        int i = 0;

        while (true) {
            string name = "tmp/block_" + to_string(i) + ".bin";
            if (!fs::exists(name)) break;
            files.emplace_back(name, ios::binary);
            int32_t val;
            if (files[i].read(reinterpret_cast<char*>(&val), sizeof(val))) pq.push({val, i});
            ++i;
        }

        ofstream fout(output_path, ios::binary);
        while (!pq.empty()) {
            Node cur = pq.top(); pq.pop();
            fout.write(reinterpret_cast<char*>(&cur.value), sizeof(cur.value));
            int32_t next;
            if (files[cur.idx].read(reinterpret_cast<char*>(&next), sizeof(next)))
                pq.push({next, cur.idx});
        }
    } catch (const exception& e) {
        cerr << "Error merging blocks: " << e.what() << endl;
    }
}

int main(int argc, char* argv[]) {
    try {
        string input_file = argv[1];
        string output_file = argv[2];

        TapeConfig cfg = load_config("conf.txt");
        create_sorted_blocks(input_file, BLOCK_BYTES);
        merge_blocks(output_file);

        ifstream fin(output_file, ios::binary);
        int32_t val;
        cout << "Sorted: ";
        while (fin.read(reinterpret_cast<char*>(&val), sizeof(val))) cout << val << " ";
        cout << endl;

    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}