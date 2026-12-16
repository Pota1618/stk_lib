#pragma once

#include <random>
#include <cstdint>
#include <utility>
#include <algorithm>
#include <cassert>

namespace stk::test {

class random_generator {
private:
    std::mt19937_64 engine_;

public:
    explicit random_generator(std::uint64_t seed = 0)
        : engine_(seed) {}

    template <class Int>
    Int integer() {
        return std::uniform_int_distribution<Int>(
            std::numeric_limits<Int>::min(),
            std::numeric_limits<Int>::max()
        )(engine_);
    }
    
    bool boolean() { return (bool)integer<int>(0, 2); }
        
    // [l, r)
    template<class Int>
    Int integer(Int l, Int r) {
        assert(l < r);
        return std::uniform_int_distribution<Int>(l, r - 1)(engine_);
    }

    // [l, r)
    // 長さ n に対し右半開区間を返す
    template<class Int>
    std::pair<Int, Int> range(Int n) {
        auto l = integer<Int>(0, n + 1);
        auto r = integer<Int>(0, n + 1);
        if (l > r) std::swap(l, r);
        return {l, r};
    }

    bool bernoulli(double p = 0.5) {
        return std::bernoulli_distribution(p)(engine_);
    }

    auto& engine() noexcept {
        return engine_;
    }
};

} // namespace stk::test
