#pragma once
#include "tape.h"
#include <fstream>
#include <string>
#include <iostream>

using namespace std;

inline TapeConfig load_config(const string& path) {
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