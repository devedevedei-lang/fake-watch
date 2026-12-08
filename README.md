# fake-watch

## 進捗
- [x] ESP32でシリアル出力（hello world）
- [x] BLEでアドバタイズ（名前：FakeWatch）、nRF Connectで接続
- [ ] 心拍サービス（0x180D）でnotify
- [ ] 独自サービスでwrite
- [ ] Expoアプリから接続

## つまずいたこと
- Arduinoコアv4.0でBLEライブラリが作り直されていた
  - 旧：`BLEDevice.h` / `BLEDevice::init()` → 新：`BLE.h` / `BLE.begin()`
  - ネットのサンプルは旧APIが多いので注意
- VSCodeの補完がMac向けと勘違いして赤線が出た
  - `.vscode/settings.json` で `C_Cpp.default.intelliSenseMode` を `linux-gcc-arm` にして解決

## 分かったこと
- 接続されるとアドバタイズは止まる（nRF ConnectのRSSIが更新されなくなる）
- 切断されると、v4.0のBLEライブラリが自動でアドバタイズを再開する
  - ただし「タブを閉じる＝切断」かはまだ未確認。onConnect / onDisconnect のログで確認する
- 1台とだけつなぐか、複数台とつなぐかは設計の判断
  - 複数台にしたいなら、接続後に自分でアドバタイズを再開する（Server_multiconnect のサンプル参照）
  - イヤホンのマルチポイントは主にクラシックBluetoothの機能で、データ用のBLEとは別物
  - 時計は1対1が自然（書き込みの競合防止、安全性、電池とメモリの節約）