# fake-watch

## 構成
| フォルダ | 中身 |
|---|---|
| `esp32/` | 時計役のESP32（PlatformIO、Arduinoコアv4.0）。OLED表示、ボタン、BLEのペリフェラル |
| `app/` | スマホアプリ（Expo SDK 58、BNA UI、react-native-ble-plx）。BLEのセントラル |

## BLEの約束（ESP32とアプリで共有）
`esp32/include/protocol.h` と `app/lib/fake-watch-protocol.ts` は同じ内容にしておく。

| 名前 | UUID | 操作 | 中身 |
|---|---|---|---|
| デバイス名 | `FakeWatch` | アドバタイズ | ― |
| 時計サービス | `8f1d0000-6b2a-4c4e-9a2e-3f5a1c2b7d10` | ― | ― |
| 時刻 | `8f1d0001-6b2a-4c4e-9a2e-3f5a1c2b7d10` | read / write | UNIX時間（10進数の文字列、暫定）。2024年より前や数字以外は無視 |
| 携帯探索 | `8f1d0002-6b2a-4c4e-9a2e-3f5a1c2b7d10` | notify | 時計のボタンが押されたら `0x01` を1バイト |

## 配線（ESP32-DevKitC-VE）
| 部品 | 部品のピン | ESP32 |
|---|---|---|
| 電源の列 | ＋ / － | `3V3` / `GND` |
| OLED（SSD1306、I2C `0x3C`） | VCC / GND / SCL / SDA | ＋の列 / －の列 / `22` / `21` |
| ボタンモジュール（押すとLOW） | VCC / GND / SIG | ＋の列 / －の列 / `4` |

## 進捗
- [x] ESP32でシリアル出力（hello world）
- [x] BLEでアドバタイズ（名前：FakeWatch）、nRF Connectで接続
- [x] 接続・切断のログと、切断の理由コードの確認
- [x] OLEDに時刻を表示（JST）
- [x] 時刻合わせ（write）：nRF Connectから → アプリから接続時に自動で
- [x] コードを役割ごとのファイルに分割、不正な値の無視
- [x] Expoアプリ（BNA UI）から接続
- [x] 携帯探索（notify）：時計のボタンでスマホが震える
- [ ] リロード・強制終了で残った古い接続への対策（ESP32側で古い接続を切る）
- [ ] 時計を探す（write）：アプリからブザーを鳴らす
- [ ] 本物の心拍（MAX30102）
- [ ] 時刻をバイナリ形式で送る

## つまずいたこと
- Arduinoコアv4.0でBLEライブラリが作り直されていた
  - 旧：`BLEDevice.h` / `BLEDevice::init()` → 新：`BLE.h` / `BLE.begin()`
  - ネットのサンプルは旧APIが多いので注意
- VSCodeの補完がMac向けと勘違いして赤線が出た
  - `.vscode/settings.json` で `C_Cpp.default.intelliSenseMode` を `linux-gcc-arm` にして解決
- `app` がサブモジュール扱いになっていた
  - Expoのひな形が作った `app/.git` を残したままコミットしたため。`git rm --cached app` → `git add app` で通常のフォルダに戻した
- BNA UIのひな形がSDK 57で、Expo Goが開けなかった
  - SDK 58に上げた。古い `node_modules` が残っているとぶつかるので、消してから入れ直す
- GitHubへのpushで認証が通らない
  - GitHub CLI（`gh`）の設定がグローバルにあり、キーチェーンより優先されていた。このリポジトリだけ `credential.helper` を osxkeychain に戻した

### 携帯探索で詰まったこと
1. notifyだけのキャラクタリスティックの権限
   - `BLEPermission::ReadOpen` で作ったら、エラーも出ずに作成されていなかった
   - notify / indicate だけなら `BLEPermission::None` にする（v4.0のドキュメントに記載）
2. AndroidのGATTキャッシュ
   - ファームを更新しても、スマホが古いサービス一覧を使うことがある
   - 接続時に `refreshGatt: 'OnConnected'` を指定して、毎回取り直すようにした
3. アプリをリロードすると接続できなくなる
   - JSは作り直されるが、Androidのネイティブ側で接続が残る。ESP32は接続中だと思いアドバタイズを止めたまま
   - 回避策：ESP32のENボタンでリセット。根本対策はESP32側で古い接続を切る（未対応）
4. 購読の失敗に気づけなかった
   - 購読のエラーを黙って無視していた。開発中はログに出すようにして、`404 Characteristic not found` で原因が分かった

## 分かったこと
- 接続されるとアドバタイズは止まる（nRF ConnectのRSSIが更新されなくなる）
- 切断されると、v4.0のBLEライブラリが自動でアドバタイズを再開する
  - 「タブを閉じる＝切断」も onDisconnect のログで確認できた
- 1台とだけつなぐか、複数台とつなぐかは設計の判断
  - 複数台にしたいなら、接続後に自分でアドバタイズを再開する（Server_multiconnect のサンプル参照）
  - イヤホンのマルチポイントは主にクラシックBluetoothの機能で、データ用のBLEとは別物
  - 時計は1対1が自然（書き込みの競合防止、安全性、電池とメモリの節約）

### 切断の理由コード（onDisconnect の reason）
| 操作 | reason | ラグ | 意味 |
|---|---|---|---|
| nRF Connectでタブを閉じる | `0x13` | 少しある | アプリが切断を頼み、Androidが少し待ってから切った |
| スマホのBluetoothをオフ | `0x15` | すぐ | OSが電源オフを理由に、その場で切った |
| （未検証）電波の届かない所へ離れる | `0x08` の予想 | 長い | タイムアウトで切断と判断する |

- Bluetoothオフは「突然いなくなる」と予想したが、実際はOSが理由付きで切断していた

### 時刻合わせ
- ESP32のシステム時計は、合わせるまで1970年から数える。UTC 0時をJSTで表示するので 09:00:00 から始まる
- 書き込まれた値は、数字以外が混ざっていたり2024年より前なら無視する（不正な値で時計が1970年に戻るのを防ぐ）
- 本物の時計アプリと同じく、アプリは接続したら自動で時刻を合わせる

### ボタン
- 押した直後は接点が跳ねてON/OFFを繰り返す（チャタリング）。30ms変化がなければ確定とみなす
