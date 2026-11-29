package pl.marcinchwedczuk.arduinousb.domain.usb;

import org.junit.jupiter.api.Test;
import pl.marcinchwedczuk.arduinousb.usb.api.UsbDeviceInfo;
import pl.marcinchwedczuk.arduinousb.usb.fakes.FakeUsbBackend;

import java.util.concurrent.RejectedExecutionException;
import java.util.concurrent.TimeUnit;

import static org.assertj.core.api.Assertions.assertThat;
import static org.assertj.core.api.Assertions.assertThatThrownBy;

class UsbServiceTest {
    private static final UsbDeviceInfo DEVICE =
            new UsbDeviceInfo(0x16c0, 0x05dc, "Acme", "Widget", null);

    @Test
    void listDevices_calls_backend_on_worker_thread() throws Exception {
        var backend = new FakeUsbBackend(DEVICE);

        try (var service = new UsbService(backend)) {
            var devices = service.listDevices().get(5, TimeUnit.SECONDS);

            assertThat(devices).containsExactly(DEVICE);
            assertThat(backend.lastCallerThread().getName())
                    .isEqualTo(UsbService.WORKER_THREAD_NAME);
        }
    }

    @Test
    void listDevices_after_close_is_rejected() {
        var service = new UsbService(new FakeUsbBackend());
        service.close();

        assertThatThrownBy(service::listDevices)
                .isInstanceOf(RejectedExecutionException.class);
    }
}
