package pl.marcinchwedczuk.arduinousb.domain.usb;

import pl.marcinchwedczuk.arduinousb.usb.api.UsbBackend;
import pl.marcinchwedczuk.arduinousb.usb.api.UsbDeviceInfo;

import java.util.List;
import java.util.concurrent.CompletableFuture;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;
import java.util.concurrent.TimeUnit;

/**
 * Entry point for all USB operations.
 * <p>
 * Every {@link UsbBackend} call runs on a single dedicated thread ({@value #WORKER_THREAD_NAME}).
 * This serializes access to the device (tasks run one at a time, in submission order) and keeps
 * blocking USB calls off the UI thread. Results are delivered as {@link CompletableFuture}s;
 * the caller decides on which thread to consume them.
 * </p>
 */
public class UsbService implements AutoCloseable {
    static final String WORKER_THREAD_NAME = "usb-worker";

    private final ExecutorService worker = Executors.newSingleThreadExecutor(runnable -> {
        var thread = new Thread(runnable, WORKER_THREAD_NAME);
        // Never keep the JVM alive because of this thread, even if close() is not called.
        thread.setDaemon(true);
        return thread;
    });

    private final UsbBackend backend;

    public UsbService(UsbBackend backend) {
        this.backend = backend;
    }

    /**
     * Lists all USB devices currently connected to the computer, sorted by VID and PID.
     * Devices are not opened.
     */
    public CompletableFuture<List<UsbDeviceInfo>> listDevices() {
        return CompletableFuture.supplyAsync(backend::listDevices, worker);
    }

    /**
     * Stops accepting new tasks and waits briefly for the running one to finish.
     */
    @Override
    public void close() {
        worker.shutdown();
        try {
            if (!worker.awaitTermination(2, TimeUnit.SECONDS)) {
                worker.shutdownNow();
            }
        } catch (InterruptedException e) {
            worker.shutdownNow();
            Thread.currentThread().interrupt();
        }
    }
}
