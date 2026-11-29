# Arduino USB — desktop app

JavaFX GUI for the ATmega1284 software-USB device. Based on the [javafx-template](https://github.com/marcin-chwedczuk/javafx-template).

* JDK 25 + JavaFX 25, with Java modules (JPMS)
* Multi-module Maven project by default
* Sass used instead of CSS
* assertJ and jUnit 5 used for unit testing
* TestFX used for integration testing

### Modules
| Module | Contents | Depends on |
|---|---|---|
| `usb-api` | `UsbBackend` interface and value types (`UsbDeviceInfo`) | – |
| `usb-javadoesusb` | `UsbBackend` implemented with [java-does-usb](https://github.com/manuelbl/JavaDoesUSB) — the only module that uses the library | `usb-api` |
| `usb-fakes` | In-memory `UsbBackend` for tests | `usb-api` |
| `domain` | `UsbService`: runs all USB calls on a single `usb-worker` thread | `usb-api` (tests: `usb-fakes`) |
| `gui` | JavaFX app; wires `JavaDoesUsbBackend` into `UsbService` | `domain`, `usb-javadoesusb` |

### How to run application
```
./mvnw javafx:run -pl gui
```

### How to rebuild `.css` files from `.scss`
```
./mvnw nl.geodienstencentrum.maven:sass-maven-plugin:update-stylesheets -pl gui
```

### How to watch for SCSS changes and regenerate them when they change
```
fswatch --exclude='.*' --include='.*[.]scss$' --print0 . | while read -d "" event; do
    ./mvnw nl.geodienstencentrum.maven:sass-maven-plugin:update-stylesheets -pl gui 
done
```
You need to install `fswatch` command for this to work.

### How to generate `jlink` image
```
./mvnw javafx:jlink -pl gui 
```
You can now send `./gui/target/gui.zip` to your friends :tada:

### How to run integration tests (TestFX)
```
./mvnw verify -Dskip.integration.tests=false -Dskip.unit.tests=true
```

### How to run single integration test
```
./mvnw clean verify -Dskip.integration.tests=false -Dskip.unit.tests=true \
    -pl gui -Dit.test=MainWindowIT
```

### How to run integration tests in the headless mode
```
_JAVA_OPTIONS="-Djava.awt.headless=true \
-Dtestfx.robot=glass \
-Dtestfx.headless=true \
-Dprism.order=sw \
-Dprism.verbose=true" ./mvnw verify -Dskip.integration.tests=false -pl gui 
```

On macOS you must allow IntelliJ or the terminal app that you are using,
to "take over your computer":
![macOS settings needed for IT](docs/macOS-it-perm.png)


