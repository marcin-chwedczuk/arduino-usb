package pl.marcinchwedczuk.arduinousb.gui;

import javafx.application.Application;
import javafx.stage.Stage;
import pl.marcinchwedczuk.arduinousb.domain.usb.UsbService;
import pl.marcinchwedczuk.arduinousb.gui.mainwindow.MainWindow;
import pl.marcinchwedczuk.arduinousb.usb.javadoesusb.JavaDoesUsbBackend;

/**
 * JavaFX App
 */
public class App extends Application {
    private UsbService usbService;

    @Override
    public void start(Stage stage) {
        usbService = new UsbService(new JavaDoesUsbBackend());
        MainWindow.showOn(stage, usbService);
    }

    @Override
    public void stop() {
        if (usbService != null) {
            usbService.close();
        }
    }

    public static void main(String[] args) {
        launch();
    }
}
