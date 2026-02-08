#pragma once

#include <vector>
#include <cstdint>
#include <cstddef>

class HyperLogLog {
public:
    explicit HyperLogLog(int B = 10);

    void add(std::uint32_t x);

    double estimate() const;

    int B() const { return B_; }
    std::size_t registers() const { return rank_.size(); }

private:
    int B_;
    std::vector<std::uint8_t> rank_;

    static double alpha_(std::size_t q);
    static int clz32_(std::uint32_t x);
};
