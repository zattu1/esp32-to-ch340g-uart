# esp32-to-ch340g-uart

ESP32-S3 から CH340G 系 USB-UART 変換モジュールへ、UART で定期送信するだけのシンプルな確認用プロジェクトです。

このコードは UART1 を使い、ESP32 側から 1 秒ごとにテキストを送信します。CH340G 側で受信できることを確認する用途を想定しています。

## 概要

- ESP32-S3 DevKitC-1 向けの PlatformIO プロジェクト
- Arduino フレームワークを使用
- USB シリアルにはログを出力
- UART1 から CH340G 向けに定期メッセージを送信
- 受信処理やプロトコル処理は行わず、UART 接続確認に絞った実装

## 動作内容

起動後、ESP32 は以下を行います。

- USB シリアルを 115200 baud で開始
- UART1 を 115200 baud, 8N1 で初期化
- 1 秒ごとに `UART1 TX test ...` という文字列を UART1 から送信
- USB シリアルには `USB heartbeat ...` を出力

つまり、このプロジェクトは「ESP32 から CH340G を使って UART 接続するだけ」の最小動作確認コードです。

## 配線

CH340G モジュールは 3.3V 設定で使用してください。

- CH340G TXD -> ESP32 GPIO17
- CH340G RXD -> ESP32 GPIO18
- CH340G GND -> ESP32 GND

ESP32 側の設定は以下です。

- UART ポート: UART1
- TX ピン: GPIO17
- RX ピン: GPIO18
- 通信速度: 115200 baud

## 開発環境

[platformio.ini](platformio.ini) の設定:

- board: `esp32-s3-devkitc-1`
- framework: `arduino`
- monitor_speed: `115200`

## 使い方

1. PlatformIO で書き込みます。
2. USB シリアルモニタを 115200 baud で開きます。
3. CH340G 側の COM ポートを 115200 baud で開きます。
4. 1 秒ごとに UART 文字列が流れてくることを確認します。

## 実装ファイル

- [src/main.cpp](src/main.cpp): UART1 初期化と定期送信処理
- [platformio.ini](platformio.ini): PlatformIO のボード設定