export const DEVICE_NAME = 'FakeWatch';

export const WATCH_SERVICE_UUID = '8f1d0000-6b2a-4c4e-9a2e-3f5a1c2b7d10';
export const TIME_CHAR_UUID = '8f1d0001-6b2a-4c4e-9a2e-3f5a1c2b7d10';
export const FIND_PHONE_CHAR_UUID = '8f1d0002-6b2a-4c4e-9a2e-3f5a1c2b7d10';

export function encodeEpoch(date: Date): string {
  const epoch = Math.floor(date.getTime() / 1000);
  return btoa(String(epoch));
}
