# Sudachi

LR2、beatoraja、および近年登場したBMSプレイヤーの長所を取り込みつつ、
互換性、軽量性、拡張性を重視したBMSプレイヤーを制作するプロジェクトです。

最終的には、既存プレイヤーとの互換だけでなく、オンライン対戦、IR連携、
新しいスキン・難易度表・コース規格なども扱える基盤を目指します。

## 開発状況

現在は構想および技術選定段階です。

このREADMEに記載されている機能の多くは未実装であり、
内容、優先順位、名称、実装方式は今後変更される可能性があります。

最初からすべての機能を実装するのではなく、次の順番で開発する予定です。

1. BMS解析
2. タイムライン生成
3. 音声再生
4. 最小限のプレイ画面
5. 楽曲データベースと選曲画面
6. 互換機能、スキン、IR、オンライン機能の拡張

## 開発目的

- BMSプレイヤーを構成する技術を学ぶ
- LR2とbeatorajaの主要な仕様を可能な限り共存させる
- 互換性のために再現するバグと、通常の正しい挙動を選択可能にする
- 軽量な標準環境と、高度なカスタマイズ環境を両立する
- WindowsとLinuxで同じ譜面、リプレイ、スコアを扱えるようにする
- 将来的なIR、オンライン対戦、Android対応を妨げない設計にする

## 注意事項

個人による長期開発を想定しています。

大規模なBMSプレイヤーの開発経験はないため、設計や実装方針が途中で
大きく変更される可能性があります。

既存プレイヤーの仕様を参考にしますが、ソースコード、スキン、画像、
音声、譜面などの権利を侵害する形での実装は行わない方針です。

---

## 対象プラットフォーム

### 初期対象

- Windows 11

### 最終目標

- Windows
- Linux
  - 特にSurface Go 3上のArch Linuxを性能評価環境とする
- Android

### 対象外

- macOS
- iOS
- iPadOS

Apple系OSへの対応予定はありません。
天から槍が降ってきたら対応する可能性はあります。

### 開発環境

Windowsを主な開発・動作確認環境としつつ、Linuxでも継続的に
ビルドおよびテストできる状態を維持します。

想定する運用は次のとおりです。

- Windows
  - 通常の開発
  - デバッグ
  - 主な動作確認
- GitHub Actions
  - WindowsとLinuxでビルド
  - 単体テスト
  - 静的解析
- Surface Go 3 / Arch Linux
  - マイルストーンごとの実機確認
  - Linux固有機能の確認
  - 最終的な性能評価

Windows専用機能はコア部分から分離し、Linux版で代替実装できる構造にします。

---

## 技術構成案

現時点ではRustを主言語として検討しています。

### 主な候補

- 言語
  - Rust
- ウィンドウ・入力
  - SDL3
- 描画
  - wgpu
- 音声
  - 初期段階ではSDL3 Audioなどを検討
  - 必要に応じてWASAPI、PipeWireなどの専用バックエンドを追加
- 動画・BGA
  - FFmpeg
- データベース
  - SQLite
- 通信
  - HTTP、WebSocket
- 設定ファイル
  - TOML、JSONなど
- テスト
  - cargo test
- Windows固有機能
  - windows crateまたは薄いC/C++ブリッジ
- VST
  - 必要になった段階でC++またはJUCE製の別モジュールを検討

すべてをRustだけで実装することには固執せず、FFmpeg、Everything、
VSTなど、既存のC/C++資産が有効な部分ではFFIや別プロセスを利用します。

---

## 基本設計方針

### コアとプラットフォーム機能を分離する

次のような構成を想定しています。

```text
Sudachi
├─ sudachi-bms
├─ sudachi-hash
├─ sudachi-timeline
├─ sudachi-play
├─ sudachi-gauge
├─ sudachi-audio
├─ sudachi-render
├─ sudachi-input
├─ sudachi-database
├─ sudachi-skin
├─ sudachi-ir
├─ sudachi-platform
├─ sudachi-cli
└─ sudachi-player
