#pragma once
#include "itape.h"
#include <string>
#include <fstream>
#include <thread>
#include <chrono>
#include <iostream>

using namespace std;

struct TapeConfig {
    int read_delay = 0;
    int write_delay = 0;
    int move_delay = 0;
    int rewind_delay = 0;
};

inline void delay(int ms) {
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

    void left_move() override {
        delay(cfg.move_delay);
        if (head > 0) head--;
    }

    void rewind() override {
        delay(cfg.rewind_delay);
        head = 0;
    }
};