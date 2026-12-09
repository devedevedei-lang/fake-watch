import {
  DEVICE_NAME,
  encodeByte,
  encodeEpoch,
  FIND_WATCH_CHAR_UUID,
  FIND_WATCH_START,
  FIND_WATCH_STOP,
  FIND_PHONE_CHAR_UUID,
  TIME_CHAR_UUID,
  WATCH_SERVICE_UUID,
} from '@/lib/fake-watch-protocol';
import { useCallback, useEffect, useRef, useState } from 'react';
import { PermissionsAndroid, Platform, Vibration } from 'react-native';
import { BleManager, Device, State, Subscription } from 'react-native-ble-plx';

const manager = new BleManager();

const SCAN_TIMEOUT_MS = 10_000;
// 0ms待って600ms震え、400ms止まる、を繰り返す
const FIND_PHONE_VIBRATION = [0, 600, 400];

export type WatchStatus =
  | 'idle'
  | 'scanning'
  | 'connecting'
  | 'connected'
  | 'error';

async function requestPermissions(): Promise<boolean> {
  if (Platform.OS !== 'android') return true;

  if (Platform.Version >= 31) {
    const result = await PermissionsAndroid.requestMultiple([
      PermissionsAndroid.PERMISSIONS.BLUETOOTH_SCAN,
      PermissionsAndroid.PERMISSIONS.BLUETOOTH_CONNECT,
    ]);
    return Object.values(result).every(
      (r) => r === PermissionsAndroid.RESULTS.GRANTED
    );
  }

  const result = await PermissionsAndroid.request(
    PermissionsAndroid.PERMISSIONS.ACCESS_FINE_LOCATION
  );
  return result === PermissionsAndroid.RESULTS.GRANTED;
}

function scanForWatch(): Promise<Device> {
  return new Promise((resolve, reject) => {
    const timer = setTimeout(() => {
      manager.stopDeviceScan();
      reject(new Error(`${DEVICE_NAME} が見つかりませんでした`));
    }, SCAN_TIMEOUT_MS);

    manager.startDeviceScan(null, null, (error, device) => {
      if (error) {
        clearTimeout(timer);
        manager.stopDeviceScan();
        reject(error);
        return;
      }
      if (device && (device.name === DEVICE_NAME || device.localName === DEVICE_NAME)) {
        clearTimeout(timer);
        manager.stopDeviceScan();
        resolve(device);
      }
    });
  });
}

export function useFakeWatch() {
  const [status, setStatus] = useState<WatchStatus>('idle');
  const [error, setError] = useState<string | null>(null);
  const [lastSyncedAt, setLastSyncedAt] = useState<Date | null>(null);
  const [findingPhone, setFindingPhone] = useState(false);

  const deviceRef = useRef<Device | null>(null);
  const disconnectSub = useRef<Subscription | null>(null);
  const findPhoneSub = useRef<Subscription | null>(null);

  const stopFindingPhone = useCallback(() => {
    Vibration.cancel();
    setFindingPhone(false);
  }, []);

  const syncTime = useCallback(async () => {
    const device = deviceRef.current;
    if (!device) return;
    const now = new Date();
    await device.writeCharacteristicWithResponseForService(
      WATCH_SERVICE_UUID,
      TIME_CHAR_UUID,
      encodeEpoch(now)
    );
    setLastSyncedAt(now);
  }, []);

  const writeFindWatch = useCallback(async (value: number) => {
    const device = deviceRef.current;
    if (!device) return;
    try {
      await device.writeCharacteristicWithResponseForService(
        WATCH_SERVICE_UUID,
        FIND_WATCH_CHAR_UUID,
        encodeByte(value)
      );
    } catch (e) {
      setError(e instanceof Error ? e.message : String(e));
    }
  }, []);

  const ringWatch = useCallback(() => writeFindWatch(FIND_WATCH_START), [writeFindWatch]);
  const silenceWatch = useCallback(() => writeFindWatch(FIND_WATCH_STOP), [writeFindWatch]);

  const connect = useCallback(async () => {
    setError(null);
    try {
      if (!(await requestPermissions())) {
        throw new Error('Bluetoothの権限が許可されていません');
      }
      if ((await manager.state()) !== State.PoweredOn) {
        throw new Error('Bluetoothをオンにしてください');
      }

      setStatus('scanning');
      const found = await scanForWatch();

      setStatus('connecting');
      // Androidは前に見たGATTの一覧をキャッシュするので、ファームを更新したら古いまま見えることがある。
      // 接続のたびにキャッシュを捨てて、ESP32から一覧を取り直す。
      const device = await found.connect({ refreshGatt: 'OnConnected' });
      await device.discoverAllServicesAndCharacteristics();
      deviceRef.current = device;

      disconnectSub.current?.remove();
      disconnectSub.current = manager.onDeviceDisconnected(device.id, () => {
        deviceRef.current = null;
        findPhoneSub.current?.remove();
        findPhoneSub.current = null;
        setStatus('idle');
      });

      findPhoneSub.current?.remove();
      findPhoneSub.current = device.monitorCharacteristicForService(
        WATCH_SERVICE_UUID,
        FIND_PHONE_CHAR_UUID,
        (err, characteristic) => {
          if (err) {
            // 切断したときもここに来る。購読の失敗に気づけるよう、開発中だけログに出す
            if (__DEV__) {
              console.warn('[find-phone] monitor error:', err.errorCode, err.message);
            }
            return;
          }
          if (!characteristic?.value) return;
          setFindingPhone(true);
          Vibration.vibrate(FIND_PHONE_VIBRATION, true);
        }
      );

      setStatus('connected');
      await syncTime();
    } catch (e) {
      setStatus('error');
      setError(e instanceof Error ? e.message : String(e));
    }
  }, [syncTime]);

  const disconnect = useCallback(async () => {
    const device = deviceRef.current;
    if (device) {
      await device.cancelConnection();
    }
  }, []);

  useEffect(() => {
    return () => {
      manager.stopDeviceScan();
      disconnectSub.current?.remove();
      findPhoneSub.current?.remove();
      Vibration.cancel();
    };
  }, []);

  return {
    status,
    error,
    lastSyncedAt,
    findingPhone,
    connect,
    disconnect,
    syncTime,
    stopFindingPhone,
    ringWatch,
    silenceWatch,
  };
}
