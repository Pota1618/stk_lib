# Binary Tree Array

平衡二分探索木をベースにした高機能な動的配列。

```cpp
#include "stk/data_structure/binary_tree/binary_tree_array.hpp"
```

```cpp
stk::tree_vector<T>
stk::foldable_tree_vector<Monoid>
stk::lazy_tree_vector<MapMonoid>
stk::reversible_lazy_tree_vector<MapMonoid>
```

機能に応じて四段階の配列が用意されている。foldable は区間集約、lazy は区間作用、reversible は区間反転をそれぞれ段階的に有効化する。それぞれ不要なメモリや処理を最適化しているので、用途に十分なものを選択するのがベスト。

```cpp
stk::tree_vector<T, false>
```

第二引数を `true` で永続性を有効化。永続データ構造は、変更操作が加わると新しいデータ構造オブジェクトを返す。内部でそれぞれの履歴管理はしない。

## コンストラクタ

```cpp
stk::tree_vector<T> vec()
stk::tree_vector<T> vec(const std::vector<T>& vec)
stk::tree_vector<T> vec(std::initializer_list<T> init)
```

一致する型の `std::vector` または `std::initializer_list` から配列を構築する。

### 制約

* T は比較可能

### 計算量

* $O(1)$
* $O(N)$
* $O(N)$


## get

```cpp
T& get(int64_t idx) requires (!is_persistent && !is_foldable)
const T& get(int64_t idx) const requires (!is_persistent && !is_foldable)
T get(int64_t idx) const requires (is_persistent || is_foldable)
```

配列の要素には `get` を用いてアクセスする。通常の配列の場合のみ参照を受け取ることができる。foldable の場合、上書きされてはいけないので値を返す。lazy の場合も同様だが、それに加えて、内部では必要な部分だけ lazy を累積してその要素の値のみをその場で計算する仕様になっている。永続の場合も上書きされては困るため、また不要なパスコピーを避けるため値を返す。

### 計算量

* $O(\log N)$


## insert

```cpp
iterator_type insert(i64 idx, const key_type& x)
Array insert(i64 idx, Array arr) requires　(is_persistent)
```

1. `idx` 番目に要素 `x` を挿入する。
2. `idx` 番目に別の配列 `arr` を挿入する。

### 計算量

* $O(\log N)$


## erase

```cpp
void erase(int64_t idx)
void erase(int64_t l, int64_t r)
```

配列の一要素、または連続する要素を削除する。

### 計算量

* $O(\log N)$


## set

```cpp
void set(i64 idx, const key_type& x)
```

`idx` 番目に値 `x` をセットする。

### 計算量

* $O(\log N)$


## prod

```cpp
T prod(i64 l, i64 r) requires (is_foldable)
```

$[l, r)$ に対し区間集約を行う。セグメント木と同様。

### 計算量

* $O(\log N)$


## apply

```cpp
void apply(i64 l, i64 r, const lazy_type& f) requires (is_lazy)
```

$[l, r)$ に対し $f$ で区間作用を行う。遅延セグメント木と同様。

### 計算量

* $O(\log N)$


## reverse

```cpp
void reverse(i64 l, i64 r) requires (is_reversible)
```

$[l, r)$ に対し区間反転を行う。反転可能セグメント木と同様。

### 計算量

* $O(\log N)$


# split

```cpp
pair<Array, Array> split(i64 k) const requires (is_persistent)
```

列を $[0, k), [k, N)$ の二つに分割する。

### 計算量

* $O(\log N)$


## merge

```cpp
Array merge(Array arr) const requires (is_persistent)
```

末尾に `arr` を接続する。

### 計算量

* $O(\log N)$


## slice

```cpp
Array slice(i64 l, i64 r) const requires (is_persistent)
```

区間 $[l, r)$ を複製する。

### 計算量

* $O(\log N)$


## replace

```cpp
Array replace(i64 l, i64 r, Array arr) const requires (is_persistent)
```

$[l, r)$ を削除して、$l$ に `arr` を挿入する。

### 計算量

* $O(\log N)$
