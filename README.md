# STK Lib

色々なアルゴリズムやデータ構造を集めたヘッダーオンリーライブラリ。

## 今やってること

永続二分木があまりに遅いため、メモリプールを使用した実装に移行中。まず永続のみを移行することにしたのは、次のような理由が主。

1. プログラム全体を通して状態を共有するため、動的なメモリ確保を考えなくてよく実装が比較的簡単なため。
2. 1 に加えて、永続専用実装に絞ることで参照カウントや空き状況など追加の情報を完全に削ぎ落として高速化の恩恵をさらに高められるため。
3. 将来的に非永続もメモリプールをつくるとしても、結局簡単なところから実装を進めないと厳しいため。

メモリプールを抽象化したことで、非永続でもメモリプールの実装の差分だけで変更できるようになるはず。ざっくり次のようなことを実装すればいいはず。参照カウント方式以外はとりあえず実装できた。

|操作|非永続|永続・履歴全保存|永続・参照カウント式|
|-|-|-|-|
|`allocate(t)`|領域再利用|末尾追加|領域再利用|
|`retain(t)`|不要(所有権の複製自体を禁止)|何もしない|参照数増加|
|`free(t)`|遅延解放|何もしない|参照数減少|
|`writable(t)`|そのまま返す|複製|COW|
|`operator[](t)`|ノード参照|ノード参照|ノード参照|

＊COW ... Copy on Write. 参照カウントが 1、つまり他からの参照がない場合、コピーせずにそれを直接書き換えること。

それぞれ

- `unique_allocator`
- `monotonic_allocator`
- `reference_count_allocator`
  
と呼ぶことにする

## 現在の実装状況

パスコピーを含むノードとリソース管理の責務を allocator へ分離。これにより ordered set/multiset とその永続を含む型すべてが統合された。
duplicate_node を手動で行っていた部分が、pool.writeble(node_ptr) として問い合わせる形になったことで、パスコピーをしない allocator では何もしないだけで対応できるようになったことが大きい。

今あるテストで動くのはこんな感じ。一時的に RBST の永続集合が動かなくなった。これから RBST の永続データ構造が随時動かなくなって、代わりに AVL 木で動くようになっていくはず。すべて動いたら RBST を改修する。

- AVL 木
  - [x] おそらくすべての実装
  - [ ] reversible ノード
- RBST
  - [x] すべての配列、集合のテストをパス
- 赤黒木
  - [ ] なにもできてない
- データ構造
  - [x] 配列
  - [x] 集合
  - [ ] 連想配列
- その他
  - [ ] ref count allocator
  - [ ] より良いテスト実行環境

今あるテストはすべてパス。ただしひとつにするにはファイルサイズが大きすぎるらしく、実行するには今のところ個別にオンオフするしかない。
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
}
```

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
