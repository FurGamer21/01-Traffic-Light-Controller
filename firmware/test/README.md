# Separate ESP-IDF-Unity-Test-App

Noch keine Testfaelle vorhanden. Testdateien mit TEST_CASE in
../components/<modul>/test/ hinzufuegen und dort per idf_component_register
registrieren (REQUIRES unity <modul>). Der Test-Runner ist vorbereitet.

In einer ESP-IDF-Shell aus firmware/test/ ausfuehren:
```powershell
idf.py set-target esp32 # an den tatsaechlichen SoC anpassen
idf.py build
idf.py -p COMx flash monitor
```
Die Test-App ersetzt beim Flashen die normale Firmware. Im seriellen Unity-Menue
Tests auswaehlen; danach bei Bedarf die normale Firmware erneut flashen.
Die normale Anwendung aus firmware/ und die Test-App haben getrennte Build-Ordner.
## Host-Unit-Tests

PC-Tests fuer Ampel und Taster liegen separat unter [host/](host/README.md).
Die Aussage "Noch keine Testfaelle vorhanden" oben bezieht sich auf diese
ESP-IDF-Unity-Test-App. Die Host-Tests werden mit eigenem CMake-Aufruf gebaut.
Anleitung, Testumfang und aktueller Pruefstand stehen in `host/README.md`.
