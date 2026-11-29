package pl.marcinchwedczuk.arduinousb.usb.javadoesusb;

import net.codecrete.usb.Usb;
import pl.marcinchwedczuk.arduinousb.usb.api.UsbBackend;
import pl.marcinchwedczuk.arduinousb.usb.api.UsbDeviceInfo;

import java.util.List;

/**
 * {@link UsbBackend} implemented with
 * <a href="https://github.com/manuelbl/JavaDoesUSB">java-does-usb</a>.
 * <p>
 * This is the only place in the application that uses the library directly.
 * </p>
 */
public class JavaDoesUsbBackend implements UsbBackend {
    @Override
    public List<UsbDeviceInfo> listDevices() {
        return Usb.getDevices().stream()
                .map(d -> new UsbDeviceInfo(
                        d.getVendorId(),
                        d.getProductId(),
                        d.getManufacturer(),
                        d.getProduct(),
                        d.getSerialNumber()))
                .sorted(UsbDeviceInfo.BY_VID_PID)
                .toList();
    }
}
