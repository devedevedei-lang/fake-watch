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