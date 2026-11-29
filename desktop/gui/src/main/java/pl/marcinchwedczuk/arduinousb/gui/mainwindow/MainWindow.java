package pl.marcinchwedczuk.arduinousb.gui.mainwindow;

import javafx.application.Platform;
import javafx.fxml.FXML;
import javafx.fxml.FXMLLoader;
import javafx.scene.Scene;
import javafx.scene.control.Button;
import javafx.scene.control.ListCell;
import javafx.scene.control.ListView;
import javafx.stage.Stage;
import pl.marcinchwedczuk.arduinousb.usb.api.UsbDeviceInfo;
import pl.marcinchwedczuk.arduinousb.domain.usb.UsbService;

import java.io.IOException;
import java.util.concurrent.CompletionException;

public class MainWindow {
    public static MainWindow showOn(Stage window, UsbService usbService) {
        try {
            FXMLLoader loader = new FXMLLoader(MainWindow.class.getResource("MainWindow.fxml"));

            Scene scene = new Scene(loader.load());
            MainWindow controller = loader.getController();
            controller.usbService = usbService;

            window.setTitle("Arduino USB");
            window.setScene(scene);
            window.show();

            return controller;
        } catch (IOException e) {
            throw new RuntimeException(e);
        }
    }

    private UsbService usbService;

    @FXML
    private Button refreshButton;

    @FXML
    private ListView<UsbDeviceInfo> deviceList;

    @FXML
    private void initialize() {
        deviceList.setCellFactory(listView -> new ListCell<>() {
            @Override
            protected void updateItem(UsbDeviceInfo item, boolean empty) {
                super.updateItem(item, empty);
                setText((empty || item == null) ? null : item.displayName());
            }
        });
    }

    @FXML
    private void refreshDevices() {
        refreshButton.setDisable(true);

        usbService.listDevices()
                // Runs on the JavaFX thread, not on the USB worker thread.
                .whenCompleteAsync((devices, error) -> {
                    refreshButton.setDisable(false);

                    if (error != null) {
                        deviceList.getItems().clear();
                        var cause = (error instanceof CompletionException && error.getCause() != null)
                                ? error.getCause() : error;
                        UiService.errorDialog("Cannot list USB devices: " + cause);
                    } else {
                        deviceList.getItems().setAll(devices);
                    }
                }, Platform::runLater);
    }
}
