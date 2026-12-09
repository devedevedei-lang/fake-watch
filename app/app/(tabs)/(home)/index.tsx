import { Button } from '@/components/ui/button';
import { Card, CardDescription, CardHeader, CardTitle } from '@/components/ui/card';
import { Text } from '@/components/ui/text';
import { View } from '@/components/ui/view';
import { useColor } from '@/hooks/useColor';
import { useFakeWatch, WatchStatus } from '@/hooks/useFakeWatch';
import { BellOff, BellRing, Bluetooth, Clock, Unplug, Volume2 } from 'lucide-react-native';

const STATUS_LABEL: Record<WatchStatus, string> = {
  idle: '未接続',
  scanning: '時計を探しています…',
  connecting: '接続しています…',
  connected: '接続済み',
  error: 'エラー',
};

function formatTime(date: Date) {
  return date.toLocaleTimeString('ja-JP', { hour12: false });
}

export default function HomeScreen() {
  const {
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
  } = useFakeWatch();
  const red = useColor('red');

  const busy = status === 'scanning' || status === 'connecting';
  const connected = status === 'connected';

  return (
    <View style={{ flex: 1, gap: 16, padding: 24, justifyContent: 'center' }}>
      <Card>
        <CardHeader>
          <CardTitle>FakeWatch</CardTitle>
          <CardDescription>{STATUS_LABEL[status]}</CardDescription>
        </CardHeader>

        <Text variant='body'>
          前回の時刻合わせ：{lastSyncedAt ? formatTime(lastSyncedAt) : '―'}
        </Text>

        {error && (
          <Text variant='caption' style={{ color: red, marginTop: 8 }}>
            {error}
          </Text>
        )}
      </Card>

      {findingPhone && (
        <Card>
          <CardHeader>
            <CardTitle>スマホはここです</CardTitle>
            <CardDescription>時計のボタンで呼び出されました</CardDescription>
          </CardHeader>
          <Button icon={BellRing} variant='destructive' onPress={stopFindingPhone}>
            止める
          </Button>
        </Card>
      )}

      {connected ? (
        <>
          <Button icon={Clock} onPress={syncTime}>
            時刻を合わせる
          </Button>
          <View style={{ flexDirection: 'row', gap: 8 }}>
            <Button icon={Volume2} variant='secondary' onPress={ringWatch} style={{ flex: 1 }}>
              時計を鳴らす
            </Button>
            <Button icon={BellOff} variant='secondary' onPress={silenceWatch} style={{ flex: 1 }}>
              止める
            </Button>
          </View>
          <Button icon={Unplug} variant='outline' onPress={disconnect}>
            切断
          </Button>
        </>
      ) : (
        <Button icon={Bluetooth} loading={busy} onPress={connect}>
          時計を探して接続
        </Button>
      )}
    </View>
  );
}
