#pragma once

// オブジェクトの保持方法やメモリレイアウトに関する機能

#include <type_traits>
#include <vector>
#include <cstdint>

namespace stk::internal {

// std::monostate と違って同じアドレスに配置できる可能性があるからあえてこれを定義する
template<class Tag = void>
struct empty {};

template<bool Enabled, class T, class Tag = T>
using conditional_member_t = std::conditional_t<Enabled, T, empty<Tag>>;

} // namespace stk::internal