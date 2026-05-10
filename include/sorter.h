#pragma once
#include "tape.h"
#include <vector>
#include <queue>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <algorithm>

namespace fs = std::filesystem;
using namespace std;

constexpr size_t M = 16;

inline void create_sorted_blocks_tape(const string& input_path, const TapeConfig& cfg) {
    fs::remove_all("tmp");
    fs::create_directory("tmp");

    Tape tape(input_path, cfg);

    int block_id = 0;
    while (true) {
        vector<int32_t> buffer;
        int32_t value;
        for (size_t i = 0; i < M && tape.read(value); ++i) {
            buffer.push_back(value);
            tape.right_move();
        }

        if (buffer.empty()) break;

        sort(buffer.begin(), buffer.end());

        ofstream fout("tmp/block_" + to_string(block_id++) + ".bin", ios::binary);
        for (auto v : buffer) fout.write(reinterpret_cast<char*>(&v), sizeof(v));

    }
}

struct NodeTape {
    int32_t value;
    int idx;
    bool operator>(const NodeTape& other) const { return value > other.value; }
};

inline void merge_blocks_tape(const string& output_path, const TapeConfig& cfg) {
    vector<Tape> tapes;
    int i = 0;
    while (true) {
        string name = "tmp/block_" + to_string(i) + ".bin";
        if (!fs::exists(name)) break;
        tapes.emplace_back(name, cfg);
        ++i;
    }

    priority_queue<NodeTape, vector<NodeTape>, greater<NodeTape>> pq;

    for (size_t j = 0; j < tapes.size(); ++j) {
        int32_t val;
        if (tapes[j].read(val)) {
            pq.push({val, (int)j});
            tapes[j].right_move();
        }
    }

    Tape output(output_path, cfg);

    while (!pq.empty()) {
        NodeTape cur = pq.top(); pq.pop();
        output.write(cur.value);
        output.right_move();

        int32_t next;
        if (tapes[cur.idx].read(next)) {
            pq.push({next, cur.idx});
            tapes[cur.idx].right_move();
        }
    }
}