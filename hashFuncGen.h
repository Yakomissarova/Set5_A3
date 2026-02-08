#pragma once

#include <cstdint>
#include <string>

class HashFuncGen {
public:
    explicit HashFuncGen(std::uint32_t seed = 1);
    std::uint32_t operator()(const std::string& s) const noexcept;

private:
    std::uint32_t seed_;
    static std::uint32_t fnv1a32_(const std::string& s) noexcept;
    static std::uint32_t mix32_(std::uint32_t x) noexcept;
};
