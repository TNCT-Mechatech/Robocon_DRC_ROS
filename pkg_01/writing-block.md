# SerialBridge 読解版 README

対象環境：Raspberry Pi 4 Model B / STM32F446RE  
言語：C++  
通信方式：UART

---

# 1. SerialBridgeって何？

## 1.1 概要

SerialBridgeは、PCやマイコンなどの異なる実行環境間で、構造体を利用したデータ通信を行うためのC++ライブラリである。

UART通信を利用し、送信したいデータを構造体として定義することで、データのパケット化・送信・受信・復元を行うことができる。

例えば、Raspberry PiからSTM32へロボットの目標速度を送信する場合、次のような構造体を用意する。

```cpp
typedef struct
{
    float x;
    float y;
    float theta;
} VelocityData;
```

この構造体をSerialBridgeのMessageとして登録することで、構造体単位でデータを送受信できる。

## 1.2 今回の使用環境

今回のロボットでは、以下の構成で使用する。

| 項目 | Raspberry Pi 4 Model B | STM32F446RE |
|---|---|---|
| 実行環境 | Linux | STM32 HAL |
| 通信クラス | LinuxHardwareSerial | STM32HardwareSerial |
| 通信方式 | UART | UART |
| データ管理 | SerialBridge | SerialBridge |

両者で同じデータ構造とメッセージIDを定義することで、相互にデータを送受信できる。

## 1.3 通信の基本的な流れ

SerialBridgeの通信は、次のような処理で構成される。

1. 送信するデータを構造体に格納する。
2. Messageを通じて構造体をパケット化する。
3. COBSによって通信向けにエンコードする。
4. UARTを通じて送信する。
5. 受信側でデータを取得する。
6. COBSをデコードする。
7. メッセージIDとチェックサムを確認する。
8. 構造体にデータを復元する。

---

# 2. SerialBridgeの基本機能：クラスで分類する

SerialBridgeのクラスは、役割によって大きく4つに分類できる。

## 2.1 通信デバイス関連

実際の通信デバイスを操作するクラス群。

### SerialDev

通信デバイスの共通インターフェースとなる抽象クラス。

実行環境によってUARTの操作方法が異なるため、それらを共通の関数で扱えるようにする。

主な関数：

| 関数 | 役割 |
|---|---|
| `read()` | 1バイト読み取る |
| `readable_len()` | 読み取り可能なデータ数を取得する |
| `write(data, len)` | 指定したデータを送信する |

### LinuxHardwareSerial

Linux環境でシリアル通信を行うためのクラス。

`SerialDev`を継承しており、Linuxのシリアルデバイスを操作する。

今回のRaspberry Pi 4側で使用する。

### STM32HardwareSerial

STM32環境でシリアル通信を行うためのクラス。

`SerialDev`を継承しており、STM32BufferedSerialを介してUARTを操作する。

今回のSTM32F446RE側で使用する。

### その他の通信デバイス

| クラス | 対象環境 |
|---|---|
| `InoHardwareSerial` | Arduino |
| `MbedHardwareSerial` | Mbed |

これらも`SerialDev`を継承している。

---

## 2.2 メッセージ関連

通信するデータの形式を定義・管理するクラス群。

### sb::MessageInterface

SerialBridgeで扱うメッセージの共通インターフェース。

異なる構造体を統一的に扱うための基底クラスである。

主な関数：

| 関数 | 役割 |
|---|---|
| `ptr()` | パケットへのポインターを取得する |
| `packing(id)` | IDと構造体をパケット化する |
| `unpacking()` | パケットから構造体を復元する |
| `size()` | パケットサイズを取得する |
| `was_updated()` | データが更新されたか確認する |

### sb::Message<DataStruct>

実際に通信するデータを保持するテンプレートクラス。

`DataStruct`に使用する構造体の型を指定する。

```cpp
typedef struct
{
    float x;
    float y;
    float theta;
} VelocityData;

typedef sb::Message<VelocityData> VelocityMessage;
```

実際のデータには`.data`からアクセスする。

```cpp
VelocityMessage velocity;

velocity.data.x = 0.5f;
velocity.data.y = 0.3f;
velocity.data.theta = 0.1f;
```

### sb::CANMessageInterface / sb::CANMessage

CAN FD用のメッセージクラス。

通常のUART通信で使用する`Message`とは別系統である。

---

## 2.3 通信管理・パケット処理関連

### SerialBridge

SerialBridgeの中心となるクラス。

通信デバイスとメッセージを関連付け、送受信を管理する。

主な関数：

| 関数 | 役割 |
|---|---|
| `add_frame(id, msg)` | メッセージをIDと関連付けて登録する |
| `rm_frame(id)` | 登録したメッセージを削除する |
| `write(id)` | 指定したIDのメッセージを送信する |
| `update()` | 受信データを確認・処理する |

メッセージIDは8ビットであり、0～255を指定できる。

ただし、同時に登録できるメッセージ数は最大10個である。

### CobsSerial

UART通信に使用するパケット処理クラス。

SerialBridgeから呼び出され、データのエンコード・デコードと受信バッファの管理を行う。

主な関数：

| 関数 | 役割 |
|---|---|
| `write(data, len)` | データをCOBS形式に変換して送信する |
| `read(data)` | 受信バッファからデコード済みデータを取得する |
| `update()` | シリアルデバイスからデータを取得する |

### ring_queue

固定長のリングバッファを実装するテンプレートクラス。

受信データを一時的に保存するために使用される。

主な関数：

- `push()`：データを追加する
- `front()`：先頭のデータを取得する
- `pop()`：先頭のデータを削除する
- `size()`：保存されているデータ数を取得する

### COBS

Consistent Overhead Byte Stuffingの略。

データ中に含まれる0x00を扱いやすくするためのエンコード方式。

SerialBridgeでは、パケットの開始・終了を0x00で区切るために使用される。

---

## 2.4 CAN FD関連

UART通信とは別に、CAN FD用の機能も実装されている。

| クラス | 役割 |
|---|---|
| `CANSerialBridge` | CAN FD通信の管理 |
| `CANMessageInterface` | CAN用メッセージの共通インターフェース |
| `CANMessage` | CAN用メッセージのデータ保持 |

CAN FDを利用する場合は`SB_CANFD`マクロを有効にする必要がある。

今回のPi 4とSTM32F446RE間のUART通信では、基本的に使用しない。

---

# 3. クラスとヘッダの対応関係

SerialBridgeのソースコードは、`src`以下にヘッダファイルと実装ファイルが分けられている。

## 3.1 ヘッダファイル一覧

| ヘッダファイル | 主なクラス・機能 | 用途 |
|---|---|---|
| `SerialBridge.hpp` | SerialBridge | 通信全体の管理 |
| `SerialDev.hpp` | SerialDev | 通信デバイスの共通化 |
| `Message.hpp` | MessageInterface / Message | メッセージの定義 |
| `CobsSerial.hpp` | CobsSerial / ring_queue | パケット処理・バッファ |
| `LinuxHardwareSerial.hpp` | LinuxHardwareSerial | Linux用通信 |
| `STM32HardwareSerial.hpp` | STM32HardwareSerial | STM32用通信 |
| `InoHardwareSerial.hpp` | InoHardwareSerial | Arduino用通信 |
| `MbedHardwareSerial.hpp` | MbedHardwareSerial | Mbed用通信 |
| `cobs.hpp` | cobsEncode / cobsDecode | COBS変換 |
| `CANSerialBridge.hpp` | CANSerialBridge | CAN FD通信 |

## 3.2 ヘッダと実装ファイルの対応

ヘッダファイル（`.hpp`）には、主にクラスの宣言や関数の定義が記述されている。

実装ファイル（`.cpp`）には、関数の具体的な処理が記述されている。

| ヘッダ | 実装 |
|---|---|
| `SerialBridge.hpp` | `source/SerialBridge.cpp` |
| `Message.hpp` | `source/Message.cpp` |
| `CobsSerial.hpp` | `source/CobsSerial.cpp` |
| `LinuxHardwareSerial.hpp` | `source/LinuxHardwareSerial.cpp` |
| `STM32HardwareSerial.hpp` | `source/STM32HardwareSerial.cpp` |
| `cobs.hpp` | `source/cobs.cpp` |
| `CANSerialBridge.hpp` | `source/CANSerialBridge.cpp` |
| `InoHardwareSerial.hpp` | `source/InoHardwareSerial.cpp` |
| `MbedHardwareSerial.hpp` | `source/MbedHardwareSerial.cpp` |

※ `Message<DataStruct>`などのテンプレートクラスは、ヘッダ内に実装が記述されている。

## 3.3 クラスの依存関係

主要な依存関係は次のとおり。

```text
SerialBridge
 ├── SerialDev
 │    ├── LinuxHardwareSerial
 │    └── STM32HardwareSerial
 │
 ├── MessageInterface
 │    └── Message<DataStruct>
 │
 └── CobsSerial
      ├── SerialDev
      ├── ring_queue
      └── cobsEncode / cobsDecode
```

この構成によって、SerialBridge本体は通信デバイスの違いを意識せずに送受信処理を行える。

---

# 4. 使う時の基本的な構文とイメージ図

## 4.1 基本的な使用手順

SerialBridgeを使用する際は、以下の順番で初期化する。

1. 通信デバイスを生成する。
2. SerialBridgeを生成する。
3. 通信する構造体をMessageとして定義する。
4. MessageをSerialBridgeに登録する。
5. `write()`で送信する。
6. `update()`で受信する。

## 4.2 通信デバイスの生成

### Raspberry Pi側

```cpp
#include <SerialBridge.hpp>
#include <LinuxHardwareSerial.hpp>

SerialDev *dev =
    new LinuxHardwareSerial("/dev/ttyAMA0", B115200);

SerialBridge serial(dev);
```

`LinuxHardwareSerial`の引数は次のとおり。

| 引数 | 意味 |
|---|---|
| `/dev/ttyAMA0` | 使用するシリアルデバイス |
| `B115200` | ボーレート |

※実際に使用するデバイス名はRaspberry PiのUART設定に合わせる。

### STM32側

```cpp
#include <SerialBridge.hpp>
#include <STM32BufferedSerial.hpp>
#include <STM32HardwareSerial.hpp>

STM32BufferedSerial *buf =
    new STM32BufferedSerial(&huart2);

SerialDev *dev =
    new STM32HardwareSerial(buf);

SerialBridge serial(dev);

buf->begin();
```

`huart2`はSTM32 HALで初期化されたUARTハンドルを指定する。

※STM32BufferedSerialは別途必要なライブラリである。

## 4.3 Messageの定義

通信するデータの構造体を定義する。

```cpp
// VelocityMessage.hpp

#ifndef VELOCITY_MESSAGE_HPP_
#define VELOCITY_MESSAGE_HPP_

#include <Message.hpp>

typedef struct
{
    float x;
    float y;
    float theta;
} VelocityData;

typedef sb::Message<VelocityData> VelocityMessage;

#endif
```

この例では、3つのfloat型の値をまとめて送受信する。

## 4.4 Messageの登録

```cpp
VelocityMessage velocity;

void setup()
{
    serial.add_frame(0, &velocity);
}
```

`add_frame()`の引数は次のとおり。

| 引数 | 意味 |
|---|---|
| `0` | メッセージID |
| `&velocity` | 登録するMessageのポインター |

メッセージIDは送信側と受信側で一致させる必要がある。

## 4.5 送信

```cpp
void loop()
{
    velocity.data.x = 0.5f;
    velocity.data.y = 0.3f;
    velocity.data.theta = 0.1f;

    serial.write(0);
}
```

`write(0)`を実行すると、ID 0に登録されているMessageがパケット化されて送信される。

## 4.6 受信

```cpp
void loop()
{
    serial.update();

    if (velocity.was_updated())
    {
        float x = velocity.data.x;
        float y = velocity.data.y;
        float theta = velocity.data.theta;
    }
}
```

`update()`で受信処理を実行する。

`was_updated()`は、前回確認してから新しいデータを受信したかどうかを返す。

一度確認すると更新フラグはfalseに戻る。

---

## 4.7 データの流れ

### 送信側

```text
      構造体
        │
        ▼
   Message.data
        │
        ▼
 SerialBridge.write(id)
        │
        ▼
   Message.packing()
        │
        ▼
    パケット化
        │
        ▼
   CobsSerial.write()
        │
        ▼
    COBSエンコード
        │
        ▼
  LinuxHardwareSerial
        │
        ▼
       UART
```

### 受信側

```text
       UART
        │
        ▼
  STM32HardwareSerial
        │
        ▼
   CobsSerial.update()
        │
        ▼
    受信バッファ
        │
        ▼
   COBSデコード
        │
        ▼
 SerialBridge.update()
        │
        ▼
   ID・サイズ・チェックサム確認
        │
        ▼
   Message.unpacking()
        │
        ▼
   Message.data
        │
        ▼
   was_updated()
```

## 4.8 パケットの構造

SerialBridgeでは、通常のUART通信において次の構造でデータを扱う。

### COBS変換前

| ID | DATA | CHECKSUM |
|---|---|---|
| 1 byte | 構造体のサイズ | 1 byte |

- ID：どのMessageに対応するデータかを識別する。
- DATA：送信する構造体の内容。
- CHECKSUM：IDとDATAの各バイトを加算した下位8ビット。

### COBS変換後

```text
0x00 | COBSエンコードされたデータ | 0x00
```

0x00をパケットの区切りとして使用する。

受信側ではCOBSをデコードし、ID・データサイズ・チェックサムを確認してからMessageにデータを復元する。

---

# 5. 使用上の注意

1. 送信側と受信側で構造体の定義を一致させること。
2. メッセージIDを送受信側で一致させること。
3. 同時登録できるMessageは最大10個であること。
4. UARTのボーレートを双方で一致させること。
5. `update()`を処理ループ内で繰り返し実行すること。
6. 受信データの更新確認には`was_updated()`を使用すること。
7. 構造体のサイズやメンバー配置が異なる環境間では、データの互換性に注意すること。

なお、今回のソースコードでは、`Message`の更新フラグや`CobsSerial`の受信状態フラグの初期化について確認・検証が必要である。実機運用前に初期化処理を確認すること。

---

# 6. まとめ

SerialBridgeは、通信デバイスの操作・データの管理・パケット処理をクラス単位で分離した通信ライブラリである。

今回の構成では、

- LinuxHardwareSerial：Raspberry Pi側のUART操作
- STM32HardwareSerial：STM32側のUART操作
- Message：通信するデータの定義
- SerialBridge：メッセージの登録・送受信管理
- CobsSerial：パケットのエンコード・デコード

という役割分担で使用する。

**基本的には、通信デバイスを初期化し、Messageを登録し、`write()`と`update()`を使用することで通信を行える。**