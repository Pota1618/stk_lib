#pragma once

#include <cstdint>
#include <cassert>
#include <numeric>
#include <type_traits>

#include "../math/primality_test.hpp"

namespace stk {

template<uint32_t MOD, std::enable_if_t<(1 <= MOD)>* = nullptr>
class modint {
private:
	using i64 = long long;
	using u32 = unsigned int;
	i64 value;
	static constexpr bool is_prime = K_IsPrime32<MOD>;
public:
	constexpr modint() : value(0) {}
	template <std::integral T> constexpr modint(T x) : value((x % MOD + MOD) % MOD) {}
	
	modint(const modint& other) : value(other.value) {}
	modint& operator=(const modint& other) { value = other.value; return *this; }
	
	template<std::integral T> modint& operator=(T x) { value = x; return *this; }
	
	friend modint operator+(const modint& lhs, const modint& rhs) { return modint(lhs) += rhs; }
	friend modint operator-(const modint& lhs, const modint& rhs) { return modint(lhs) -= rhs; }
	friend modint operator*(const modint& lhs, const modint& rhs) { return modint(lhs) *= rhs; }
	friend modint operator/(const modint& lhs, const modint& rhs) { return modint(lhs) /= rhs; }
	friend bool operator==(const modint& lhs, const modint& rhs) { return lhs.val() == rhs.val(); }
	
	modint& operator+=(const modint& other) { value = (value + other.value) % MOD; return *this; }
	modint& operator-=(const modint& other) { value = (value - other.value + MOD) % MOD; return *this; }
	modint& operator*=(const modint& other) { value = (value * other.value) % MOD; return *this; }
	modint& operator/=(const modint& other) { return *this *= other.inv(); }
	
	modint operator+() const { return *this; }
    modint operator-() const { return modint() - *this; }
	
	modint pow(i64 k) {
		modint res(1), a(*this);
		while(k) {
			if(k & 1) res *= a;
			a *= a;
			k >>= 1;
		}
		return res;
	}
	
	modint inv() {
		assert(value != 0);
		if constexpr (is_prime) {
			return pow(mod() - 2);
		}
		else {
			assert(std::gcd((u32)value, mod()) == 1);
			i64 a = value, b = mod(), u = 1, v = 0;
			while (b) {
				i64 t = a / b;
				a -= t * b; std::swap(a, b);
				u -= t * v; std::swap(u, v);
			}
			u %= mod();
			if (u < 0) u += mod();
			return modint(u);
		}
	}
	
	modint& operator++() { 
		++value;
		if(value == mod()) value = 0;
		return *this;
	}
	modint& operator--() {
		if (value == 0) value = mod();
        --value;
        return *this;
	}
	modint operator++(int) {
		modint res = *this;
		++(*this);
		return res;
	}
	modint operator--(int) {
		modint res = *this;
		--(*this);
		return res;
	}
	
	constexpr static u32 mod() { return MOD; }
	static modint raw(u32 x) { modint res; res.value = x; return res; }
	u32 val() const { return value; }
};

using modint998244353 = modint<998244353>;

} // namespace stk
