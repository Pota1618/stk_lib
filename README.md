# STK Lib

色々なアルゴリズムやデータ構造を集めたヘッダーオンリーライブラリ。

あんまりドキュメントを整備できていないのでサンプルを見てね。

- `cpp/examples`
- `cpp/tests/library_checker`

に動くコードがあります。

## 今やってること

永続二分木があまりに遅かったため、メモリプールを使用した実装に移行中。粗方完了。

ざっくり次のようなことを実装している。
|操作|非永続|永続・履歴全保存|永続・参照カウント式|所有権の扱い|
|-|-|-|-|-|
|`allocate(t)`|領域再利用|末尾追加|領域再利用|-|
|`retain(t)`|不要(所有権の複製自体を禁止)|何もしない|参照数増加|参照を1つ増やす|
|`free(t)`|遅延解放|何もしない|参照数減少|参照を1つ消費する|
|`writable(t)`|そのまま返す|複製|COW|参照を消費し、書き換え可能な参照を返す|
|`clone(t)`|そのまま返す|複製|複製|
|`operator[](t)`|ノード参照|ノード参照|ノード参照|

|関数|所有権の扱い|
|-|-|
|split(t, k)|1つ消費し、2つ返す|
|merge(l, r)|2つ消費し、1つ返す|
|prod(t, l, r)|参照を借りるだけ|

＊COW ... Copy on Write. 参照カウントが 1、つまり他からの参照がない場合、コピーせずにそれを直接書き換えること。

それぞれ

- `unique_allocator`
- `monotonic_allocator`
- `reference_count_allocator`
  
と呼ぶことにする

## 現在の実装状況

パスコピーを含むノードとリソース管理の責務を allocator へ分離。これにより ordered set/multiset とその永続を含む型すべてが統合された。
duplicate_node を手動で行っていた部分が、pool.writeble(node_ptr) として問い合わせる形になったことで、パスコピーをしない allocator では何もしないだけで対応できるようになったことが大きい。

- AVL 木
  - [x] 厳密な所有権ポリシーに従う実装
  - [x] reversible ノード
- RBST
  - [x] 厳密な所有権ポリシーに従う実装
- 赤黒木
  - [ ] なにもできてない
- データ構造 (永続を含む) の所有権ポリシー
  - [x] 配列
  - [x] 集合
  - [ ] 連想配列
- その他
  - [x] ref count allocator
  - [ ] より良いテスト実行環境

map 以外すべてのテストをパス
```cpp
#include "tests/data_structure/binary_tree/randomized_tree/array.hpp"
#include "tests/data_structure/binary_tree/randomized_tree/lazy_array.hpp"
#include "tests/data_structure/binary_tree/randomized_tree/persistent_array.hpp"
#include "tests/data_structure/binary_tree/randomized_tree/persistent_lazy_array.hpp"
#include "tests/data_structure/binary_tree/randomized_tree/set.hpp"
#include "tests/data_structure/binary_tree/randomized_tree/persistent_set.hpp"

#include "tests/data_structure/binary_tree/avl_tree/array.hpp"
#include "tests/data_structure/binary_tree/avl_tree/lazy_array.hpp"
#include "tests/data_structure/binary_tree/avl_tree/persistent_array.hpp"
#include "tests/data_structure/binary_tree/avl_tree/persistent_lazy_array.hpp"
#include "tests/data_structure/binary_tree/avl_tree/set.hpp"
#include "tests/data_structure/binary_tree/avl_tree/persistent_set.hpp"

// #include "tests/data_structure/binary_tree/avl_tree/map.hpp"

int main() {
    stk::test::randomized_tree_array_test();
    stk::test::randomized_tree_lazy_array_test();
    stk::test::randomized_tree_persistent_array_test();
    stk::test::randomized_tree_persistent_lazy_array_test();
    stk::test::randomized_tree_set_test();
    stk::test::randomized_tree_persistent_set_test();
    
    stk::test::avl_tree_array_test();
    stk::test::avl_tree_lazy_array_test();
    stk::test::avl_tree_persistent_array_test();
    stk::test::avl_tree_persistent_lazy_array_test();
    stk::test::avl_tree_set_test();
    stk::test::avl_tree_persistent_set_test();

    // stk::test::avl_tree_map_test();
}
```

## 将来実装予定

あったほうが効率よくなるけれど、詰め込みすぎると一つのクラスで分岐してすべきかどうか怪しくなっているとかいろんな理由でとりあえず保留しているもの。

### lazy がある場合のコピーなし get()

大体これでできるはず

```cpp
static value_type get(node_id t, int k, lazy_type acc) {
      const auto& nd = pool[t];

      if (is_leaf(t))
          return mapping(acc, nd.value);

      acc = composition(acc, nd.lazy);

      auto s = pool[nd.left].size;

      if (k < s) return get(nd.left, k, acc);
      else return get(nd.right, k - s, acc);
  }
```

## 所有権とかそのポリシーとかの話
[こちら](./docs/cpp/data_structure/binary_tree/ownership_notes.md)

## ディレクトリ構成

```txt
repo-root/
├── cpp/
│   ├── include/
│   │   └── stk/
│   │   |   ├── DataStructure/   # データ構造（BinaryTree, SegmentTree, UnionFind, FenwickTree 等）
│   │   |   ├── Algorithm/       # グラフ・文字列・DP・探索などのアルゴリズム
│   │   |   └── Math/            # 整数論・組合せ・行列・多項式・畳み込み 等
│   │   |   └── ...              # この階層に実際のライブラリを置く
│   │   └── stk_experimental/    # 何か別モジュールなどが必要なら別のディレクトリをつくる
│   ├── test/
│   │   ├── common/          # テスト共通基盤（乱数、愚直解オラクル、検証ヘルパ）
│   │   ├── DataStructure/   # 基本的にディレクトリ構造を合わせてテストを書く
│   │   ├── Algorithm/       # 
│   │   └── Math/            # 
│   ├── bench/               # 計算量・定数倍・メモリ計測用のベンチマーク（任意）
│   └── tools/               # 展開スクリプト（bundle / 単一ファイル化）やビルド補助（任意）
└── docs/                    # 設計メモ・使い方・計算量まとめ
```

```txt
stk/
├── cpp/
│   ├── include/
│   └── tests/
├── rust/
│   ├── src/
│   └── tests/
└── docs/
    ├── index.md
    ├── theory/
    │   ├── algebra/
    │   │   └── monoid.md
    │   └── data_structure/
    │       ├── segment_tree.md
    │       └── randomized_binary_search_tree.md
    ├── cpp/
    │   ├── index.md
    │   └── data_structure/
    │       ├── segment_tree.md
    │       └── randomized_binary_search_tree.md
    └── rust/
        ├── index.md
        └── data_structure/
            ├── segment_tree.md
            └── randomized_binary_search_tree.md
```

## 基本的な命名規則

|対象|命名規則|例|
|-|-|-|
|ファイル名|snake_case.hpp|segment_tree.hpp|
|ディレクトリ名|snake_case|data_structure/|
|名前空間|snake_case|mylib::detail|
|クラス・構造体|snake_case|segment_tree|
|関数|snake_case|binary_search|
|メンバ関数|snake_case|push_back|
|メンバ変数|snake_case_|size_, data_|
|ローカル変数|snake_case|node_count|
|型エイリアス|snake_case|value_type|
|型変換 trait|接尾辞 _t|conditional_member_t|
|変数テンプレート|接尾辞 _v|is_monoid_v|
|concept|snake_case|monoid|
|テンプレート型引数|PascalCase または大文字|Value, T|
|非型テンプレート引数|PascalCase または大文字|Enabled, N|
|定数|snake_case|dynamic_extent|
|マクロ|UPPER_SNAKE_CASE|MYLIB_ASSERT|

## そのうち考えていく変数の命名規則

|命名|意味|例|
|-|-|-|
|is_*|性質の判定|is_monoid|
|has_*|機能・要素の有無|has_inverse|
|make_*|生成・変換|make_unsigned|
|to_*|値の変換|to_index|
|get_*|要素・情報の取得|get_parent|
|as_*|別の表現として扱う|as_view|
|basic_*|汎用的な基底となる実装。これは公開する|basic_segment_tree|
|*_t|メタ関数の結果型|conditional_member_t|
|*_v|trait などの結果値|is_monoid_v|
|*_type|関連型|value_type|
|*_tag|タグディスパッチ用の型|lazy_tag|
|*_impl|内部実装|segment_tree_impl|
|*_unchecked|事前条件を検査しない処理|get_unchecked|
|*_fn|関数オブジェクトの型|chmin_fn|
