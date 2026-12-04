# STK Lib

色々なアルゴリズムやデータ構造を集めたヘッダーオンリーライブラリ。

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
