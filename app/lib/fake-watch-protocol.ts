export const DEVICE_NAME = 'FakeWatch';

export const WATCH_SERVICE_UUID = '8f1d0000-6b2a-4c4e-9a2e-3f5a1c2b7d10';
export const TIME_CHAR_UUID = '8f1d0001-6b2a-4c4e-9a2e-3f5a1c2b7d10';
export const FIND_PHONE_CHAR_UUID = '8f1d0002-6b2a-4c4e-9a2e-3f5a1c2b7d10';
export const FIND_WATCH_CHAR_UUID = '8f1d0003-6b2a-4c4e-9a2e-3f5a1c2b7d10';

export const FIND_WATCH_STOP = 0x00;
export const FIND_WATCH_START = 0x01;

export function encodeEpoch(date: Date): string {
  const epoch = Math.floor(date.getTime() / 1000);
  return btoa(String(epoch));
}

// 1バイトの値を ble-plx が使う base64 にする
export function encodeByte(value: number): string {
  return btoa(String.fromCharCode(value & 0xff));
}
