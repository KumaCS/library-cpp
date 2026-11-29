---
name: library-doc-style
description: Write or revise Markdown documentation for this C++ competitive programming library in the established local style. Use when creating, editing, reviewing, or translating files under docs/ or similar library documentation so the result matches the repository's concise Japanese prose, math notation, API bullets, headings, and reference conventions.
---

# Library Doc Style

## 手順

1. 対象のヘッダと同じカテゴリの既存 docs を読んでから書く．
2. まとまった追加・修正を行うときは `references/style-guide.md` を読む．
3. 文書の先頭に，何を扱うライブラリかを示す簡潔な一文を置く．
4. 新しい用語を作らず，既存 docs とヘッダ内の命名を優先する．
5. 説明は簡潔かつ数式寄りにし，読者は競技プログラミングと C++ ライブラリ API に慣れている前提にする．
6. 編集後に見出し，箇条書きのネスト，inline code，LaTeX の読みやすさを確認する．

## 文書の形

対象を説明できる最小の構造にする．

- 先頭の一文で何を扱うライブラリかを簡潔に説明し，必要なら用途や解く問題を短く補う．
- 操作やメソッドを説明するときは API 箇条書きを置く．
- `## 使い方`, `## アルゴリズム`, `## 仕組み`, `## 計算量`, `## 資料` は必要な場合だけ置く．
- 用途，API，入出力の意味を優先する．実装内部の状態管理や短い入力での最適化など，利用に不要な説明は原則として省く．利用に必要な前提条件は API の近くに置く．
- 参考になる実装，記事，論文は docs にまとめる．用途の理解に役立つ場合は冒頭付近にリンクを置き，複数ある場合や補足的な資料は末尾にまとめる．

## 文体

- 確立した英語の技術用語を除き，日本語で書く．
- 句読点は `，` と `．` を使う．
- コード識別子，計算量，コード内の記号，ファイル名，API 名は半角 ASCII を使う．
- 数式は既存 docs に合わせて `$...$` と `$$...$$` を使う．
- 原則として太字などの強調は使わず，文章と数式で注意点を示す．
- 宣伝調，長い導入，初心者向けに寄せすぎた説明を避ける．
- 簡潔な既存 docs を過剰に膨らませない．自明な説明や「〜とする」の反復を省き，短いメモも許容する．
- 計算量は原則として「計算量は前計算 $O(\dots)$ 時間，クエリ $O(\dots)$ 時間」の形でまとめる．空間計算量は必要な場合だけ記す．入力サイズによる表記と情報の取捨選択は `references/style-guide.md` に従う．
