package pl.marcinchwedczuk.arduinousb.usb.api;

import org.junit.jupiter.api.Test;

import static org.assertj.core.api.Assertions.assertThat;

class UsbDeviceInfoTest {
    @Test
    void displayName_formats_vid_pid_as_4_digit_hex() {
        var info = new UsbDeviceInfo(0x16c0, 0x05dc, "Acme", "Widget", "1234");

        assertThat(info.displayName())
                .isEqualTo("16c0:05dc  Acme – Widget  [SN 1234]");
    }

    @Test
    void displayName_handles_missing_strings() {
        var info = new UsbDeviceInfo(0xffff, 0x0001, null, "", null);

        assertThat(info.displayName())
                .isEqualTo("ffff:0001  (unknown) – (unknown)");
    }
}
