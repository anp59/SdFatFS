*[English version below](#english)*

---

### 🇩🇪 Deutsch

## ESP32 SdFatFS Bibliothek

Die **SdFatFS** Bibliothek dient als Wrapper für die SdFat-Dateisystem-Bibliothek (https://github.com/greiman/SdFat) von Bill Greiman, der das FS-Interface (fs::FS) des ESP32 Arduino Cores implementiert.  
Sie bietet gegenüber dem Standard-`SD`-Treiber einige zusätzliche Funktionalitäten:
* exFAT-Unterstützung
* höhere SPI-Geschwindigkeiten: über `DEDICATED_SPI` mit bis zu 50 MHz auf ESP32-S3 Boards und `USE_SPI_ARRAY_TRANSFER=1`
* schnellen Zugriff auf Dateien und Ordner über sogenannte Directory-Indizes
* Relative Pfade über Working directories `chdir()`
* direkter Low-Level-Zugriff auf das Speichermedium
* Vorab Datei-Allokation (Pre-Allocation) für Echtzeit-Logging



### Warum SdFatFS?

Einige ESP32-Bibliotheken z.B. [`ESP32-audioI2S`](https://github.com/schreibfaul1/ESP32-audioI2S), [`ESPAsyncWebServer`](https://github.com/ESP32Async/ESPAsyncWebServer) oder [`WebServer`](https://github.com/espressif/arduino-esp32/tree/master/libraries/WebServer) erwarten ein Dateisystem-Objekt vom Typ `fs::FS` (z.B. `SD`, `SD_MMC`, `SPIFFS`, `FFat` oder `LittleFS`).  
Die SdFat-Bibliothek ist jedoch von Haus aus nicht direkt mit dem ESP32 `fs::FS`-Interface kompatibel.  
### SdFatFS schließt diese Lücke!  
Der Wrapper stellt analog zu `SD` FFat oder SD_MMC das globale Objekt **`SDF`** (vom Typ `fs::SDFATFS`) bereit. Über dieses Objekt, welches als Argument an Funktionen mit einem Parameter vom Typ  FS::fs, übergeben  werden kann, wird die SdFat für den Zugriff auf das Speichermedium genutzt. 

Über den Operator **`SDF()`** kann direkt auf das zugrundeliegende `SdFat`-Objekt zugegriffen werden, so dass bei Bedarf `fs::FS`- und native `SdFat`-APIs in einem Programm gemischt werden können.
SD_SDFAT implementiert auch die Standard-Hilfsmethoden der SD-Bibliothek `cardType()`, `cardSize()`, `totalBytes()`, `usedBytes()`, `numSectors()`, `sectorSize()`, `readRAW()` und `writeRAW()`.
Hinweis:  
Anders als bei reiner Anwendung der SdFat unterstützt der Wrapper aktuell nur eine SD-Karte, da `sd_obj` in SD_SDFAT als statisches Objekt deklariert ist.

Durch das Einbinden von FS.h über SDFatFS.h steht auch der Datentyp `File` zur Verfügung. 
Der SdFat-File Typ von `File` wird über das globale Define `-D SDFAT_FILE_TYPE=x` festgelegt (als `build_flags` in platformio.ino oder bei Nutzung der Arduino-IDE über eine Datei `build_opt.h` im Sketch-Verzeichnis oder über die Datei `platform.local.txt`):
* x=1 für File32 (Fat16/Fat32), 
* x=2 für exFile (exFat) und 
* x=3 für FsFile (exFat/Fat16/Fat32). 

Zu empfehlen sind zudem zwei weitere Defines:  
* -D USE_SPI_ARRAY_TRANSFER=1  
   Wenn USE_SPI_ARRAY_TRANSFER gesetzt ist und die Standard SPI-Bibliothek benutzt wird, wird die array transfer function `transfer(buf, count)` verwendet, und damit ein höheres Tempo im Dateihandling erreicht
* -D DISABLE_FS_H_WARNING  
   Neu ab SdFat-Version 2.2.3, Deteils dazu siehe [SdFat.h](https://github.com/greiman/SdFat/blob/master/src/SdFat.h)



## Beispiele 
Das **Beispiel SdFatFS_Test** entspricht dem der SD-Bibliothek des ESP32-Kerns.  
Damit wird gezeigt, dass mit der SDFatFS Bibliothek der gleiche Quelltext zu gleichen Ergebnissen führt.  
Ergebnisse mit einer Sandisc Extreme PLUS SDCard, 32GB (3) A1:
* Mit SdFatFS und benötigte listDir() 612 ms für 754 files in 30 Verzeichnissen, mit SD waren 20975 ms. Die Ausgabe der Dateinamen über den Monitor wurde hierfür deaktiviert (PRINT_FNAMES = 0).
* Beim Lesen und Schreiben einer 1 MB großen Datei wurden mit SdFatFS 1117 ms / 3561 ms erreicht, mit SD  waren es 2373 ms / 6042 ms
  
<br>

Das **Beispiel SDPlayer_SdFatFS** (PlatformIO) zeigt die Verwendung von SdFatFS mit der bekannten Bibliothek [`ESP32-audioI2S Bibliothek`](https://github.com/schreibfaul1/ESP32-audioI2S) von Schreibfaul1.
Hier wird  das Objekt SDF an die Methode connectToSD als Argument des Typs fs::FS übergeben und damit innerhalb der ESP32-audioI2S Bibliothek die SdFat genutzt.

Das Beispiel implementiert das Grundgerüst eines einfachen SD-Players, der das native SdFat Interface über SdFatFS nutzt.
Damit bietet der Player im /lib Verzeichnis folgende Funktionen:
* Aufbau einer internen Liste (Playlist) mit den Musikdateien der SD-Karte. 
* Die Wiedergabe der Titel erfolgt dann automatisch in der Reihenfolge oder zufällig.
* Der für die zufällige Wiedergabe verwendete Shuffle-Algorithmus stellt sicher, dass keine Wiederholungen einzelner Titel der Liste je Durchlauf auftreten.
* Durch Eingaben über den seriellen Monitor kann innerhalb aller Titel der Liste beliebig navigiert werden. Ein Verzeichnismodus erlaubt die gleiche Navigation innerhalb aller Verzeichnisse der Playlist(siehe Kommentare in main.cpp).

Durch die Verwendung von sogenannten Verzeichnis-Indizes (uint16_t Werte) anstelle von Pfad- oder Dateinamen reduziert sich der Speicherbedarf für die Playlist erheblich. In der vorliegenden Lösung wird jeder  Verzeichnsspfad jedoch einmal als String gespeichert. Die Ermittlung des vollständigen Dateipfads für die Audio-Bibliothek erfolgt erst bei Widergabe. 
Mit der SD-Karte des Autors  betrug der Zeitbedarf für den Aufbau der Playlist nur 311 ms bei 54 Verzeichnissen mit insgesamt 1098 Musikdateien.

<br>
<br>
 
### 🇬🇧 English <a name="english"></a>

## ESP32 SdFatFS Library

The **SdFatFS** library serves as a wrapper for the SdFat file system library (https://github.com/greiman/SdFat) by Bill Greiman, which implements the FS interface (fs::FS) of the ESP32 Arduino core.
It offers several additional features compared to the standard `SD` driver:
* exFAT support
* higher SPI speeds: via `DEDICATED_SPI` with up to 50 MHz on ESP32-S3 boards and `USE_SPI_ARRAY_TRANSFER=1`
* Fast access to files and folders via so-called directory indexes
* Relative paths via working directories `chdir()`
* Direct low-level access to the storage medium
* Pre-allocation of files for real-time logging



### Why SdFatFS?

Some ESP32 libraries (e.g., [`ESP32-audioI2S`](https://github.com/schreibfaul1/ESP32-audioI2S), [`ESPAsyncWebServer`](https://github.com/ESP32Async/ESPAsyncWebServer), or [`WebServer`](https://github.com/espressif/arduino-esp32/tree/master/libraries/WebServer)) expect a file system object of type `fs::FS` (e.g., `SD`, `SD_MMC`, `SPIFFS`, `FFat`, or `LittleFS`).
However, the SdFat library is not natively compatible with the ESP32 `fs::FS` interface.
### SdFatFS bridges this gap!
Similar to `SD`, `FFat`, or `SD_MMC`, the wrapper provides the global object **`SDF`** (of type `fs::SDFATFS`). This object, which can be passed as an argument to functions with a parameter of type `fs::fs`, is used to access the storage medium via SdFat.

The **`SDF()`** operator provides direct access to the underlying `SdFat` object, allowing `fs::FS` and native `SdFat` APIs to be mixed within a single program as needed.
SD_SDFAT also implements the standard helper methods of the SD library: `cardType()`, `cardSize()`, `totalBytes()`, `usedBytes()`, `numSectors()`, `sectorSize()`, `readRAW()`, and `writeRAW()`.
Note:
Unlike when using SdFat directly, the wrapper currently supports only one SD card, since `sd_obj` is declared as a static object in SD_SDFAT.

By including FS.h via SDFatFS.h, the `File` data type is also available.
The SdFat file type of `File` is set via the global define `-D SDFAT_FILE_TYPE=x` (as `build_flags` in `platformio.ino`, or—if using the Arduino IDE—via a file named `build_opt.h` in the sketch directory or via the file `platform.local.txt`):
* x=1 for File32 (FAT16/FAT32),
* x=2 for exFile (exFAT), and
* x=3 for FsFile (exFAT/FAT16/FAT32).

Two additional defines are also recommended:
* -D USE_SPI_ARRAY_TRANSFER=1
   If USE_SPI_ARRAY_TRANSFER is set and the standard SPI library is used, the array transfer function `transfer(buf, count)` is used, resulting in faster file handling
* -D DISABLE_FS_H_WARNING
   New as of SdFat version 2.2.3; for details, see [SdFat.h](https://github.com/greiman/SdFat/blob/master/src/SdFat.h)



## Examples

The **example SdFatFS_Test** corresponds to the example of SD library of the ESP32 core. This demonstrates that the same source code produces the same results when using the SDFatFS library.  
Results with a Sandisc Extreme PLUS SDCard, 32GB (3) A1:
* With SdFatFS, the `listDir()` function took 612 ms for 754 files in 30 directories; with SD, it took 20,975 ms. The display of filenames on the monitor was disabled for this test (PRINT_FNAMES = 0).
* When reading and writing a 1 MB file, SdFatFS took 1117 ms / 3561 ms, while SD took ,373 ms / 6042 ms.

<br>

The **example SDPlayer_SdFatFS** (PlatformIO) demonstrates how to use SdFatFS with the well-known [`ESP32-audioI2S Lib`](https://github.com/schreibfaul1/ESP32-audioI2S) by Schreibfaul1.

Here, the SDF object is passed to the connectToSD() method as an argument of type fs::FS, thereby utilizing SdFat within the ESP32-audioI2S library.

The example implements the basic framework of a simple SD player that uses the native SdFat interface via SdFatFS.
The player in the /lib directory offers the following functions:
* Creation of an internal list (playlist) containing the music files on the SD card.
* Tracks are then played automatically in order or at random.
* The shuffle algorithm used for random playback ensures that no individual track in the list is repeated during any single playback cycle.
* By entering commands via the serial monitor, you can navigate freely among all tracks in the list. A directory mode allows the same navigation within all directories of the playlist (see comments in main.cpp).

By storing so-called directory indices (uint16_t values) in the list instead of path or file names, the memory requirements for the playlist are significantly reduced. In the current solution, however, each directory path is stored once as a string. The complete file path for the audio library is determined only during playback.
Using the author’s SD card, the time required to build the playlist was only 311 ms for 54 directories containing a total of 1,098 music files.

