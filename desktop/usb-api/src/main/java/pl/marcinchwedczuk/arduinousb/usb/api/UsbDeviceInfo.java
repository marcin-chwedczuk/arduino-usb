package pl.marcinchwedczuk.arduinousb.usb.api;

import java.util.Comparator;
import java.util.HexFormat;

/**
 * Immutable snapshot of a USB device, safe to pass to the UI thread.
 * <p>
 * Created by {@link UsbBackend} implementations. The rest of the application, including the UI
 * thread, only ever sees this record, never library-specific device objects.
 * </p>
 *
 * @param vendorId     16-bit USB vendor ID (VID)
 * @param productId    16-bit USB product ID (PID)
 * @param manufacturer manufacturer string descriptor, or {@code null} if the device has none
 * @param product      product string descriptor, or {@code null} if the device has none
 * @param serialNumber serial number string descriptor, or {@code null} if the device has none
 */
public record UsbDeviceInfo(
        int vendorId,
        int productId,
        String manufacturer,
        String product,
        String serialNumber) {

    public static final Comparator<UsbDeviceInfo> BY_VID_PID =
            Comparator.comparingInt(UsbDeviceInfo::vendorId)
                    .thenComparingInt(UsbDeviceInfo::productId);

    /**
     * @return a one-line description, e.g. {@code "16c0:05dc  Acme – Widget  [SN 1234]"}
     */
    public String displayName() {
        var hex = HexFormat.of();
        var sb = new StringBuilder()
                .append(hex.toHexDigits((short) vendorId))
                .append(':')
                .append(hex.toHexDigits((short) productId))
                .append("  ")
                .append(orUnknown(manufacturer))
                .append(" – ")
                .append(orUnknown(product));

        if (serialNumber != null && !serialNumber.isBlank()) {
            sb.append("  [SN ").append(serialNumber).append(']');
        }

        return sb.toString();
    }

    private static String orUnknown(String s) {
        return (s == null || s.isBlank()) ? "(unknown)" : s;
    }
}
