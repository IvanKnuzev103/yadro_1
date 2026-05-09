#pragma once
#include <cstdint>

class ITape {
public:
    virtual ~ITape() = default;
    virtual bool read(int32_t& value) = 0;
    virtual void write(int32_t value) = 0;
    virtual void right_move() = 0;
    virtual void left_move() = 0;
    virtual void rewind() = 0;
};