package pl.marcinchwedczuk.arduinousb.usb.api;

import java.util.List;

/**
 * Low-level USB operations used by the application.
 * <p>
 * This interface hides the concrete USB library, so that the rest of the application can be
 * tested with fakes. Only types from this module cross the boundary.
 * </p>
 * <p>
 * Methods may block. Callers are responsible for not calling them on the UI thread.
 * </p>
 */
public interface UsbBackend {
    /**
     * Lists all USB devices currently connected to the computer, sorted by VID and PID.
     * Devices are not opened.
     */
    List<UsbDeviceInfo> listDevices();
}
