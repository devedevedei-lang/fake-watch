import {
  DEVICE_NAME,
  encodeEpoch,
  TIME_CHAR_UUID,
  WATCH_SERVICE_UUID,
} from '@/lib/fake-watch-protocol';
import { useCallback, useEffect, useRef, useState } from 'react';
import { PermissionsAndroid, Platform } from 'react-native';
import { BleManager, Device, State, Subscription } from 'react-native-ble-plx';

const manager = new BleManager();

const SCAN_TIMEOUT_MS = 10_000;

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

  const deviceRef = useRef<Device | null>(null);
  const disconnectSub = useRef<Subscription | null>(null);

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
      const device = await found.connect();
      await device.discoverAllServicesAndCharacteristics();
      deviceRef.current = device;

      disconnectSub.current?.remove();
      disconnectSub.current = manager.onDeviceDisconnected(device.id, () => {
        deviceRef.current = null;
        setStatus('idle');
      });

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
    };
  }, []);

  return { status, error, lastSyncedAt, connect, disconnect, syncTime };
}
