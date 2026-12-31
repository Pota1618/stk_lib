# STK Lib

色々なアルゴリズムやデータ構造を集めたヘッダーオンリーライブラリ。最近は二分木をずっと改良しているみたい。

すべての `std` を `stk` にするのが夢。

あんまりドキュメントを整備できていないのでサンプルを見てね。

- `cpp/examples`
- `cpp/tests/library_checker`

に動くコードがあります。

[ドキュメント書き始めました](./docs/index.md)

## 幻のデータ構造？

### **融合永続的反転可能遅延伝播平衡二分探索木配列**

とにかくこれを使いやすい形で、かつ現実的な速度で提供するのが今の第一の目標です。これを基底として多くの問題が解けるからです。

英語に無理やり訳すと Confluently persistent reversible lazy balanced binary search tree-based array です。つまり、以下のクエリを大体 $O(\log N)$ で処理できるということです。

- 任意の配列の区間からの同じまたは別の配列への挿入・上書き (insert/replace)
- 区間削除 (erase)
- 区間積 (prod)
- 区間作用 (apply)
- 分割・結合 (split/merge)

このすべてに加えて、**全履歴の保存, 世界線の分岐・併合** を変更クエリ一回あたりほぼ $O(\log N)$ の追加のメモリで行います。

配列に関して機能を盛りに持ったものである代わりに、現実的にはなかなか定数も実装も重く、**多くの競技プログラミング入門者にとっての夢の代物**です。

### 完全永続畳込可能順序付集合 & 完全永続順序付連想配列

ほとんど副産物ですが、ごくまれに欲しくなる集合・多重集合・連想配列ももちろん完全永続対応しました。

例えば [こんな問題](https://atcoder.jp/contests/abc339/tasks/abc339_g) が解けます。完全永続畳込可能順序付集合で i 個目まで入れた状態をすべての i で構築して、適切に X 以下の総和を求めればよいです。

もっと無駄に長くてまがまがしい名前募集中です。

## ほかのライブラリとの比較

[こちら](./docs/comparison.md)


## 利用規約的なところ
特別細かい縛りは設けませんが、できれば Twitter とか YouTube 宣伝してください。商用利用されるとバグったときに責任とれないので禁止しておきます。

個人の非商用の競技プログラミング用途には自由に使ってください。ただしバグが原因でレートが削られても責任はとれません。提出コードの中になんかのリンクとかおいてくれるとうれしいです。

C++ の標準ライブラリ以外にはひとつも依存していません。AI にすら一切リポジトリに触れさせない縛りで楽しんでいます。自分で考えて書くのが楽しみなので、そうする理由がないといったほうが正確です。つまるところ、AtCoder の AI 規約にひっかかることはまずないはずです。

## 今やってること

Top Tree による動的木・森に対するクエリ及び有名問題の実装。

遅延評価による部分木及びパス作用を先に実装しないと面倒なことになるかもしれないのでそれが最優先。

Top Tree のインターフェース策定中。Splay ベースのものを実装しとりあえず Library Checker の以下の問題と重み付き直径や距離が手元のランダムテストを通過することを確認。

- Library Checker
  - Dynamic Tree Vertex Add Path Sum
  - Dynamic Tree Vertex Set Path Composite
  - Dynamic Tree Vertex Add Subtree Sum
- 手元のランダムテスト
  - 動的重み付き直径
  - 動的距離
  - 動的連結性

dp を載せることに向けた問題の分類及び Concepts の策定中。現在の問題ごとに特殊化された実装を順次一般化予定。

```mermaid
flowchart LR
    A["Top Tree Core"]
    A --> B["汎用クラスタ DP"]

    B --> C["パスの集約"]
    B --> D["部分木の集約"]
    B --> E["問題固有の木 DP"]

    C --> F["頂点・辺のパス積"]
    D --> G["頂点・辺の部分木積"]

    E --> H["直径"]
    E --> I["最近傍の印付き頂点"]
    E --> J["最大重み独立集合"]
    E --> K["最大マッチング"]
```

当面のロードマップはこんな感じ。
| 順番 | 内容 |
|---:|---|
| 1 | 頂点の値と遅延作用の保持方法の検討 |
| 2 | 内部頂点数の管理 |
| 3 | 加算専用の `apply` の実装 |
| 4 | 葉・内部ノードへの遅延伝播 |
| 5 | `rotate_up`、`expose`、`deexpose` の修正 |
| 6 | `link`、`cut`、頂点更新との整合性の確認 |
| 7 | `subtree_add` の実装 |
| 8 | ランダムテスト・Library Checker での検証 |
| 9 | パス作用への拡張可能性と計算量の確認 |
| 10 | DP と遅延作用の一般化 |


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
