# 🔔 Smarte Türklingel Pro (ESP8266)

Eine autarke, smarte Türklingel-Erweiterung für den **ESP8266** (Wemos D1 Mini / NodeMCU), die beim Betätigen des Klingeltasters über die lokale **TR-064-Schnittstelle einer FRITZ!Box** (per speichersparendem HTTP-Digest ohne externe SOAP-Bibliothek) einen internen Rundruf (`**9`) auf allen DECT-/IP-Telefonen auslöst, nach einer einstellbaren Klingeldauer automatisch auflegt, Ereignisse auf einem **1,3" SH1106 OLED-Display** anzeigt, per **Drehencoder (KY-040)** bedient wird und ein umfangreiches **Web-Dashboard** inkl. Klingel-Protokoll, Nachtruhe und Push-Benachrichtigungen (**ntfy**) bereitstellt.

---

## ✨ Features

* **FRITZ!Box TR-064 Rundruf & automatisches Auflegen:** Wählt bei Klingelbetätigung vollautomatisch die hinterlegte interne Rufnummer (Standard: `**9` für alle Telefone oder gezielt z. B. `**610`) über das lokale Heimnetz und beendet den Ruf nach einer im Dashboard einstellbaren **Klingeldauer** (3–30 Sek., Standard: **7 Sek.**) automatisch via `X_AVM-DE_DialHangup`.
* **8 OLED-Ansichten & Drehgeber-Steuerung:** Direktes Blättern und Ändern von Rundruf-Modus, Sperrzeit (Cooldown), **Gong intern**, **Gong Extern (Relais)** und Nachtruhe am Gerät über den KY-040 Drehencoder (inkl. automatischem Display-Standby nach 5 Minuten).
* **Klingel-Protokoll & Tagesstatistik:** Speichert die letzten 40 Klingelereignisse dauerhaft mit Datum, Uhrzeit und Auslöser (Haustür-Taster / Web-Test) im EEPROM inklusive Tages-/Gesamtzähler und CSV-Export (`tuerklingel_protokoll.csv`).
* **Konfigurierbare Nachtruhe:** Schaltet lokal den Piezo-Gong und die Status-LED (sowie auf Wunsch auch den FRITZ!Box-Telefonrundruf) während festgelegter Ruhezeiten (z. B. 22:00–07:00 Uhr) automatisch stumm.
* **Push-Alarme via ntfy:** Benachrichtigt sofort auf das Smartphone (über `ntfy.sh` oder einen eigenen lokalen ntfy-Server), sobald es an der Tür klingelt.
* **Zero-Hardcode Setup & JSON-Backup:** Alle Zugangsdaten, Passwörter und FRITZ!Box-Parameter werden bequem über eine Einrichtungsseite im Browser konfiguriert, im EEPROM gespeichert und lassen sich als JSON-Backup (`tuerklingel_pro_backup.json`) sichern/wiederherstellen.
* **Komfortable Verwaltung im Web-Dashboard:** Passwortgeschützte Einstellungen inkl. **Test-Klingeln**, **Admin-/OTA-Passwortänderung**, **WLAN-Reset**, **Werks-Reset**, **ESP-Neustart** und direktem **Browser-Firmware-Update (`.bin`-Upload)**.
* **OTA-Updates & mDNS:** Erreichbar unter `http://klingel.local` (oder über die lokale IP-Adresse) sowie kabellose Firmware-Updates per ArduinoOTA und direkt im Web-Dashboard.
* **5 wählbare Piezo-Gong-Melodien:** Im Web-Dashboard lässt sich die gewünschte Klingelmelodie auswählen und sofort probehören (*Klassik Zweiklang*, *Westminster-Gong*, *Dreiklang Aufsteigend*, *Retro-Münze* oder *Dezent & Kurz*).

---

## 🛠️ Benötigte Hardware & Bibliotheken

### Hardware
* **ESP8266 Board** (z. B. Wemos D1 Mini oder NodeMCU v2/v3, **4 MB Flash**)
* **1,3" OLED-Display (SH1106, I2C, 128×64 Pixel)** *(optional – Code läuft auch ohne Display)*
* **KY-040 Drehencoder** (mit Taster) *(optional)*
* **Piezo-Buzzer** (passiv)
* **WS2812B RGB-LED (1 Pixel, optional)**
* **5V-Relaismodul (optional, Low-Level-Trigger)** – *für die Ansteuerung eines bestehenden externen Hausgongs über `D0`*
* **Optokoppler-Modul (z. B. PC817 / LTV-814 für AC/DC)** – *nur erforderlich beim Anschluss an eine bestehende Klingelanlage mit 8V–12V Klingeltrafo*

### Pin-Belegung (ESP8266 / Wemos D1 Mini / NodeMCU)

| Bauteil | Pin am Bauteil | ESP8266 Pin | GPIO |
| :--- | :--- | :--- | :--- |
| **1,3" OLED (SH1106)** | SCL | `D1` | GPIO 5 |
| **1,3" OLED (SH1106)** | SDA | `D2` | GPIO 4 |
| **KY-040 Encoder** | CLK | `D6` | GPIO 12 |
| **KY-040 Encoder** | DT | `D7` | GPIO 13 |
| **KY-040 Encoder** | SW (Button) | `D3` | GPIO 0 |
| **Piezo-Buzzer** | + (Signal) | `D8` | GPIO 15 |
| **WS2812B LED (optional)** | DIN | `D4` | GPIO 2 |
| **Klingeltaster / Optokoppler** | Signal (schaltet gegen GND) | `D5` | GPIO 14 |
| **5V-Relaismodul (optional, Low-Trigger)** | IN / VCC / GND | `D0` / `5V` / `G` | GPIO 16 |

### Schaltplan & Gesamtverkabelung (Variante B mit Optokoppler)

![Gesamtverkabelung](Anschlussplan.svg)

![Gesamtverkabelung](Stromversorgung.svg)

### Arduino-Bibliotheken
Bitte installiere folgende Bibliotheken über den Arduino Bibliotheksverwalter:
* `U8g2` (by oliver)
* `WiFiManager` (by tzapu)
* `ArduinoJson` (Version 7.x)
* `Adafruit NeoPixel` (by Adafruit)

*(Alle übrigen Bibliotheken inklusive `MD5Builder`, `ESP8266HTTPClient`, `ESP8266WebServer`, `ESP8266mDNS`, `EEPROM` und `ArduinoOTA` sind bereits im ESP8266-Boardpaket enthalten – eine externe `tr064`-Bibliothek wird **nicht** mehr benötigt.)*

---


## 🚀 Installation

Du musst den Quellcode **nicht** bearbeiten oder neu kompilieren. Alle Einstellungen (WLAN, API-Keys, Passwörter, Grenzwerte und `ntfy`-Push-Kanäle) werden nach dem Flashen bequem im Browser eingerichtet.

### Option 1: 1-Klick-Installation im Browser (Empfohlen)
1. Öffne den **[Circuit Boards & Grain Web-Flasher](https://mlin2133.github.io/Smart-Pro-Flasher/)** mit **Google Chrome**, **Microsoft Edge** oder **Brave**.
2. Verbinde deinen **Wemos D1 Mini (ESP8266)** per Daten-USB-Kabel mit dem Computer *(bei der **Smarten Spardose Pro** vorher `RX`/`TX` kurz abziehen)*.
3. Wähle dieses Projekt aus dem Dropdown-Menü, klicke auf **„Firmware jetzt per USB flashen“** und wähle den USB-COM-Port (`CH340` / `CP2102`) aus.

### Option 2: Fertige `.bin`-Datei herunterladen (für manuelles Flashen oder Browser-Update)
Falls du die Firmware lieber manuell einspielen möchtest, kannst du die aktuellste `.bin`-Datei direkt aus dem zentralen Firmware-Ordner herunterladen:
* 📥 **Direkt-Download:** (https://github.com/MLin2133/Smart-Pro-Flasher/raw/main/firmware/tuerklingel.bin)

### Ersteinrichtung nach dem Flashen
1. Verbinde dich nach dem Neustart mit dem offenen WLAN-Hotspot **`Tuerklingel-Setup`** und hinterlege im Portal (`http://192.168.4.1`) dein 2,4-GHz-Heimnetz.
2. Öffne anschließend **`http://klingel.local`** im Browser und durchlaufe den **Ersteinrichtungs-Assistenten**.


## 🚀 Ersteinrichtung

### 1. FRITZ!Box vorbereiten (TR-064, Benutzer, Wählhilfe & WLAN)
Damit die Klingel deine Telefone anrufen kann und sich zuverlässig mit dem Heimnetz verbindet, prüfe einmalig folgende Einstellungen unter **`http://fritz.box`**:

1. **TR-064-Schnittstelle aktivieren:**
   * Gehe auf **Heimnetz → Netzwerk → Netzwerkeinstellungen**.
   * Setze unten unter *Heimnetzfreigaben* den Haken bei **„Zugriff für Anwendungen zulassen“** (bzw. *„Zugriff für Apps erlauben“*) und klicke auf **Übernehmen**.
2. **Eigenen FRITZ!Box-Benutzer anlegen:**
   * Gehe auf **System → FRITZ!Box-Benutzer → Benutzer hinzufügen**.
   * Vergib einen **Benutzernamen** (z. B. `Tuerklingel`) und ein **Passwort** (notiere beides für das Web-Setup).
   * Deaktiviere alle unnötigen Rechte (wie *FRITZ!Box-Einstellungen* oder *Zugang aus dem Internet*) und aktiviere **nur**:  
     ✅ **„Sprachnachrichten, Faxnachrichten, FRITZ!App Fon und Anrufliste“** *(steuert auch die Wählhilfe)*.
3. **Wählhilfe einschalten & unbenutztes Ausgangsgerät wählen:**
   * Gehe auf **Telefonie → Telefonbuch → Wählhilfe** und setze den Haken bei **„Wählhilfe verwenden“**.
   * **Wichtig:** Wähle unter *„Verbindung mit dem Telefon“* **kein** aktives DECT-Telefon aus (sonst klingelt beim Auslösen nur dieses eine Gerät als Rückruf). Wähle stattdessen einen freien analogen Anschluss (`FON 1` oder `FON 2`) – oder lege unter **Telefonie → Telefoniegeräte** ein virtuelles **LAN/WLAN (IP-Telefon)** als Dummy-Gerät an und wähle dieses in der Wählhilfe aus. Dadurch klingeln beim Rundruf `**9` sofort alle FRITZ!Fons!
4. **WLAN-Kompatibilität prüfen:**
   * Der ESP8266 unterstützt **nur 2,4-GHz-WLAN** und **WPA2 (CCMP)**. Stelle unter **WLAN → Sicherheit** den WPA-Modus auf **„WPA2 (CCMP)“** (nicht *WPA2 + WPA3*).

### 2. Dateien vorbereiten & flashen (Wichtig: 4 MB Flash!)
1. Flashe die fertige Datei **`Smart_Tuerklingel_Pro.ino.bin`** auf deinen ESP8266.
2. Verbinde dich nach dem Start mit dem WLAN-Hotspot **`Tuerklingel-Setup`** (ohne Passwort) und hinterlege unter **`http://192.168.4.1`** deine Heimnetz-Zugangsdaten.
3. Öffne anschließend im Browser **`http://klingel.local`** (oder die auf dem OLED-Display unter *WLAN-INFO* angezeigte IP-Adresse).

### 3. WLAN & Basis-Setup durchführen
1. Nach dem ersten Start spannt der ESP8266 für 3 Minuten ein eigenes offenes WLAN auf: **`Tuerklingel-Setup`** (ohne Passwort).
2. Verbinde dich mit diesem WLAN und öffne im Browser **`http://192.168.4.1`**, um dein 2,4-GHz-Heimnetz einzurichten.
3. Öffne anschließend im Browser **`http://klingel.local`** (oder die im Router / auf dem OLED unter *WLAN-INFO* angezeigte IP-Adresse).
4. Es erscheint automatisch die **Ersteinrichtungs-Maske**:
   * **Admin- & OTA-Passwort** festlegen (schützt Einstellungen und Over-the-Air-Updates)
   * **FRITZ!Box IP-Adresse** prüfen (`192.168.178.1`)
   * **TR-064 Benutzername & Passwort** eintragen
   * **Ziel-Rufnummer** festlegen (`**9` für Rundruf)
   * *(Optional)* **ntfy-Kanalname** für Push-Benachrichtigungen hinterlegen
5. Klicke auf **„Einrichtung abschließen & starten“** – fertig!
---

## 🎛️ Bedienung am Gerät & im Browser

### Am Gerät (OLED & Drehencoder)
* **Standby & Aufwecken:** Nach 5 Minuten Inaktivität schaltet sich das Display automatisch ab. Der erste Dreh oder Klick weckt es auf, ohne versehentlich Einstellungen zu verändern.
* **Navigation:** Durch **Drehen** wechselst du durch die 8 Menü-Ansichten:

| Seite | Titel | Funktion & Taster-Aktion (`Klick`) |
| :--- | :--- | :--- |
| **1** | **KLINGEL** | Zeigt den Status (`BEREIT` / `NACHTRUHE` / `STUMM`), das letzte Klingelereignis und die Zielnummer (`**9`). **Klick:** Löst ein Test-Klingeln aus. |
| **2** | **VERLAUF** | Zeigt die letzten 4 Klingelereignisse mit Datum und Uhrzeit (`[T]` = Web-Test). |
| **3** | **RUNDRUF** | **Klick:** Schaltet den FRITZ!Box-Telefonrundruf dauerhaft `AN` oder `AUS`. |
| **4** | **SPERRZEIT** | **Klick & Drehen:** Passt die Cooldown-Sperrzeit zwischen zwei Klingelvorgängen (5–120 Sek.) dauerhaft an. |
| **5** | **GONG INT.** | **Klick:** Schaltet den lokalen Piezo-Gong dauerhaft `AN` oder `AUS`. |
| **6** | **GONG EXT.** | **Klick:** Schaltet den externen Hausgong über das 5V-Relais (`D0`) dauerhaft `AN` oder `AUS`. |
| **7** | **NACHTRUHE** | **Klick:** Schaltet die Nachtruhe dauerhaft `AN` oder `AUS` und zeigt darunter den eingestellten Zeitraum. |
| **8** | **WLAN-INFO** | Zeigt `http://klingel.local`, die IP-Adresse, den letzten TR-064-Status, die WLAN-Signalstärke und ein Icon bei aktiver Browser-Verbindung. |

### Im Web-Dashboard (`http://klingel.local` bzw. IP-Adresse)
* **Hauptkarte:** Live-Uhrzeit, Betriebsstatus, FRITZ!Box-Verbindungsstatus, letztes Klingelereignis samt Gesamtzähler sowie Buttons für **Test-Klingeln auslösen** und **Display aufwecken**.
* **Klingel-Protokoll:** Tages- und Gesamtzähler sowie die letzten 40 Klingelereignisse mit **CSV-Export** (`tuerklingel_protokoll.csv`).
* **Einstellungen (Passwortgeschützt):**
  * **FRITZ!Box-Parameter:** IP-Adresse, Port (`49000`), Benutzername, Passwort, **Ziel-Rufnummer** (`**9`), **Telefon-Klingeldauer** (3–30 Sek., Standard: 7 Sek.) und **Sperrzeit** (3–120 Sek., Standard: 20 Sek.).
  * **Benachrichtigungen & Zeit:** `ntfy`-Topic, eigener `ntfy`-Server (z. B. `http://ntfy.sh` oder lokale Server-IP), Nachtruhe-Uhrzeiten und NTP-Zeitserver.
  * **Schnellschalter, Melodie & Tests:** Rundruf, **Gong intern** (Piezo), **Gong Extern** (5V-Relais an `D0`), **Piezo-Gong Melodie (5 Varianten)**, Nachtruhe, Nachts-Anruf, ntfy-Push, Status-LED, **Gong Intern-Test**, **Test Extern-Gong** und LED-Test.
  * **Wartung & Backup:** JSON-Backup speichern (`tuerklingel_pro_backup.json`) & wiederherstellen, Passwort ändern, WLAN zurücksetzen, Werkseinstellungen, ESP-Neustart und direktes `.bin`-Firmware-Update.

---

## 🔄 Kabellose Firmware-Updates (OTA & Browser)

Künftige Updates lassen sich auf drei Wegen ohne USB-Kabel einspielen:
1. **Direkt im Web-Dashboard:** In der Arduino IDE über **Sketch → Kompilierte Binärdatei exportieren** eine `.bin`-Datei erzeugen, im entsperrten Einstellungsbereich unten auf den blauen Button **„Firmware-Update“** klicken und die `.ino.bin`-Datei auswählen.
2. **Über die Arduino IDE (ArduinoOTA):** Unter **Werkzeuge → Port → Netzwerk-Ports** (`klingel @ lokale IP`) auswählen und direkt flashen (Passwort = dein Admin-/OTA-Passwort).
3. **Über das WiFiManager-Portal (`http://192.168.4.1`):** Falls der Hotspot `Tuerklingel-Setup` aktiv ist, lässt sich dort unter **„Update“** ebenfalls eine `.bin`-Datei hochladen.

---

## 🔒 Datenschutz, Sicherheit & Systemverwaltung

* Alle Zugangsdaten (WLAN, FRITZ!Box-Passwort, Admin-Passwort, ntfy-Kanal) sowie dein Klingel-Protokoll werden ausschließlich lokal im **EEPROM** deines ESP8266 abgelegt.
* Über den Button **„Einstellungen sichern“** im entsperrten Einstellungsbereich kannst du deine gesamte Konfiguration jederzeit als `tuerklingel_pro_backup.json` sichern und über **„Einstellungen wiederherstellen“** wieder einspielen.

---

## 🖨️ 3D-Druck-Gehäuse (4-TE DIN-Hutschiene)

Für den sauberen Einbau im Kleinverteiler steht ein passgenaues **4-TE DIN-Hutschienen-Gehäuse** (`71,5 × 90 × 48 mm`, für 35-mm-Hutschienen nach DIN EN 60715) zur Verfügung (`tuerklingel_din_4te_kompakt.scad`):

* **Frontdeckel:** Ausschnitt für das **1,3" OLED-Display** (`30,0 × 16,5 mm` + rückseitige Montage-Pins), Bohrung für den **KY-040 Drehencoder** (`7,2 mm`), **5,2-mm-Öffnung** für die WS2812B-Status-LED sowie Schallschlitze + Haltering für den **12-mm-Piezo-Buzzer**.
* **Unterteil:** Integrierter **35-mm-Hutschienen-Clip**, getrennte Bodenfächer für den **Wemos D1 Mini** und die **Optokoppler-Platine (PC817)** sowie Kabeleinführungen oben (Micro-USB 5V) und unten (2 Klingeldrähte).
* **Druckempfehlung:**
  * **Material:** **PETG** oder **ASA** (wärmebeständiger und elastischer für den Hutschienen-Clip als PLA)
  * **Einstellungen:** `0,20 mm` Schichthöhe, `20–25 %` Infill, `3` Wandlinien – beide Teile liegen flach auf dem Druckbett und benötigen **keine Stützstrukturen (Supports)**.

---

## ⚡ Autarke 5V-Stromversorgung aus dem Klingeltrafo (optional)

Anstelle eines separaten USB-Steckernetzteils lässt sich die 5V-Versorgung für den Wemos D1 Mini direkt aus der dauerhaften **8V–12V AC-Ausgangsspannung des Klingeltrafos** (vor dem Klingeltaster abgreifen!) gewinnen:

### Benötigte Bauteile
* **4× Gleichrichterdiode `1N4007`** (als Brückengleichrichter verschaltet)
* **1× Elektrolytkondensator `470 µF / 50V`** (zur Spannungsglättung; auf Polung achten: weißer Streifen = Minus)
* **1× DC-DC Step-Down-Wandler `LM2596`** (eingestellt auf **5,0 V DC**)

### Aufbau & Inbetriebnahme (Wichtige Reihenfolge!)
1. **Gleichrichtung & Siebung:** Die 4× `1N4007`-Dioden als Graetz-Brücke an die Dauer-Wechselspannung (`8V–12V AC`) des Klingeltrafos anschließen und den `470 µF / 50V`-Elko an `+` und `-` des Gleichrichters löten (ergibt je nach Trafo ca. 10–18 V DC).
2. **LM2596 vorab auf 5,0 V einregeln:** Den Elko an `IN+` und `IN-` des LM2596 anschließen (**Wemos D1 Mini noch nicht verbinden!**). Mit einem Multimeter an `OUT+` und `OUT-` messen und die Spindel am blauen Potentiometer so lange drehen, bis exakt **5,0 V DC** anliegen.
3. **Wemos D1 Mini anschließen:** `OUT+` mit dem **`5V`-Pin** und `OUT-` mit **`G` (GND)** des Wemos D1 Mini verbinden.
4. **Sicherheitshinweise:**
   * Der **Optokoppler (`PC817`)** an `D5` bleibt trotzdem zwingend erforderlich, um den ESP8266 vor den hohen Induktions-Spannungsspitzen der Gong-Spule zu schützen.
   * Falls später einmal ein USB-Kabel an den Wemos D1 Mini angeschlossen wird, vorher die `5V`-Leitung vom LM2596 trennen (künftige Firmware-Updates laufen ohnehin bequem kabellos per Browser-`.bin`-Upload oder OTA).

---

## ☕ Unterstützung

Wenn dir dieses Projekt gefällt, du es erfolgreich nachgebaut hast und meine Arbeit freiwillig mit einem Kaffee unterstützen möchtest, freue ich mich sehr darüber:


[![GitHub Sponsors – Kaffee spendieren](https://img.shields.io/badge/GitHub%20Sponsors-Kaffee%20spendieren-EA4AAA?style=for-the-badge&logo=githubsponsors&logoColor=white)](https://github.com/sponsors/MLin2133)

---

## ⚠️ Haftungsausschluss & Sicherheitshinweis

Alle in diesem Repository bereitgestellten Schaltpläne, Quellcodes, 3D-Druckdateien und Anleitungen wurden nach bestem Wissen und Gewissen erstellt, dienen jedoch ausschließlich zu Informations- und Bastelzwecken.

* **Nachbau auf eigene Gefahr:** Der Nachbau, die Installation und der Betrieb der Hardware und Software erfolgen vollständig auf eigenes Risiko.
* **Elektrische Sicherheit:** Bei Projekten, die mit Kleinspannung (`bis 24V DC`), Wechselspannung (`8V–12V AC` Klingeltrafo) oder in der Nähe von Netzspannung (`230V AC`, z. B. im Sicherungskasten auf einer Hutschiene) betrieben werden, sind die geltenden VDE-Vorschriften und Sicherheitsregeln einzuhalten. Arbeiten an 230V-Anlagen dürfen ausschließlich von einer ausgebildeten Elektrofachkraft durchgeführt werden.
* **Keine Gewährleistung:** Es wird keinerlei Haftung oder Gewährleistung für die Richtigkeit, Vollständigkeit, Funktion sowie für eventuelle direkte oder indirekte Schäden an Personen, Geräten (z. B. ESP8266, FRITZ!Box, Uhrenmechanik) oder Gebäuden übernommen.
