module pl.marcinchwedczuk.arduinousb.gui {
    requires pl.marcinchwedczuk.arduinousb.domain;

    requires javafx.controls;
    requires javafx.fxml;

    exports pl.marcinchwedczuk.arduinousb.gui;
    exports pl.marcinchwedczuk.arduinousb.gui.mainwindow;

    // Allow @FXML injection to private fields.
    opens pl.marcinchwedczuk.arduinousb.gui.mainwindow;
}