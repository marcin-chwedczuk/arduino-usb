package pl.marcinchwedczuk.arduinousb.usb.fakes;

import pl.marcinchwedczuk.arduinousb.usb.api.UsbBackend;
import pl.marcinchwedczuk.arduinousb.usb.api.UsbDeviceInfo;

import java.util.List;

/**
 * In-memory {@link UsbBackend} for tests. Safe to use from multiple threads.
 */
public class FakeUsbBackend implements UsbBackend {
    private volatile List<UsbDeviceInfo> devices;
    private volatile Thread lastCallerThread;

    public FakeUsbBackend(UsbDeviceInfo... devices) {
        setDevices(devices);
    }

    /**
     * Simulates plugging/unplugging devices: replaces the list returned by {@link #listDevices()}.
     */
    public void setDevices(UsbDeviceInfo... devices) {
        this.devices = List.of(devices);
    }

    @Override
    public List<UsbDeviceInfo> listDevices() {
        lastCallerThread = Thread.currentThread();
        return devices.stream()
                .sorted(UsbDeviceInfo.BY_VID_PID)
                .toList();
    }

    /**
     * @return the thread that most recently called a backend method, or {@code null} if none did
     */
    public Thread lastCallerThread() {
        return lastCallerThread;
    }
}
