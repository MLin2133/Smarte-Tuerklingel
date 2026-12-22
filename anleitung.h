#pragma once
#include <Arduino.h>

const char anleitung_text[] PROGMEM = R"rawliteral(
Smarte Türklingel Pro – Projektbeschreibung & Bedienungsanleitung

1. Funktionsbeschreibung
Die Smarte Türklingel Pro ist eine autarke, vollständig lokal im Heimnetz arbeitende Türklingel-Erweiterung auf Basis eines Wemos D1 Mini (ESP8266). Beim Betätigen des Klingeltasters schaltet sie zuerst einen optionalen externen Hausgong (über ein 5V-Relais an D0), spielt anschließend eine von 5 wählbaren Piezo-Gong-Melodien ab und löst über die lokale TR-064-Schnittstelle einer FRITZ!Box (per speichersparendem HTTP-Digest ohne externe SOAP-Bibliothek) einen internen Rundruf (**9) auf allen DECT-/IP-Telefonen aus. Nach einer einstellbaren Klingeldauer (Standard: 7 Sekunden) legt sie automatisch wieder auf. Alle Ereignisse werden dauerhaft im EEPROM gespeichert, auf einem 1,3" SH1106 OLED-Display angezeigt, per Drehencoder (KY-040) bedient und über ein passwortgeschütztes Web-Dashboard sowie optional via ntfy-Push verwaltet.

Highlights & Ausstattung
• Zero-Code-Inbetriebnahme (Web-Setup-Assistent): Nach dem Flashen sind keinerlei Änderungen am Quellcode nötig – nach der WLAN-Verbindung startet automatisch ein geführter Einrichtungs-Assistent im Browser (http://klingel.local bzw. IP-Adresse) zur Festlegung von Admin-/OTA-Passwort, FRITZ!Box-IP, TR-064-Benutzerdaten, Ziel-Rufnummer (**9) und optionalem ntfy-Kanal.
• FRITZ!Box TR-064 Rundruf & automatisches Auflegen: Wählt bei Klingelbetätigung vollautomatisch die hinterlegte interne Rufnummer (z. B. **9 für alle Telefone oder **610 für ein einzelnes Gerät) und beendet den Ruf nach 3–30 Sekunden automatisch via X_AVM-DE_DialHangup.
• Externer Hausgong & 5 Piezo-Melodien: Schaltet bei Klingelbetätigung zuerst das 5V-Relais für den bestehenden Hausgong (D0) und spielt danach eine von 5 wählbaren Melodien auf dem internen Piezo-Buzzer (D8) ab (Klassik Zweiklang, Westminster-Gong, Dreiklang Aufsteigend, Retro-Münze oder Dezent & Kurz).
• Lokale Bedienung (8 Menüseiten): Kontrastreiches 1,3-Zoll-OLED-Display (SH1106) mit Drehgeber (KY-040), Startbildschirm inkl. ML-Logo (bootscreen.h), direktem Test-Klingeln, Ereignis-Verlauf, Rundruf-Umschaltung, Sperrzeit-Anpassung (5–120 Sek.), Umschaltung für internen und externen Gong sowie Nachtruhe-Schalter.
• Konfigurierbare Nachtruhe: Schaltet den internen Piezo-Gong und die Status-LED (sowie auf Wunsch auch den FRITZ!Box-Telefonrundruf) während festgelegter Ruhezeiten (Standard: 22:00–07:00 Uhr) automatisch stumm.
• Smartes Web-Dashboard & Backup: Live-Uhrzeit, Betriebs- und FRITZ!Box-Status, Klingel-Protokoll (letzte 40 Ereignisse mit CSV-Export als tuerklingel_protokoll.csv), JSON-Backup & Restore (tuerklingel_pro_backup.json) sowie kabellose Firmware-Updates per ArduinoOTA und direkt per .bin-Upload im Browser.

2. Inbetriebnahme & Erste Einrichtung

Schritt 1: FRITZ!Box vorbereiten (http://fritz.box)
1. TR-064 aktivieren: Unter Heimnetz -> Netzwerk -> Netzwerkeinstellungen den Haken bei „Zugriff für Anwendungen zulassen“ setzen und übernehmen.
2. Eigenen Benutzer anlegen: Unter System -> FRITZ!Box-Benutzer einen Benutzer (z. B. Tuerklingel) mit Passwort anlegen und ausschließlich das Recht „Sprachnachrichten, Faxnachrichten, FRITZ!App Fon und Anrufliste“ aktivieren.
3. Wählhilfe einschalten: Unter Telefonie -> Telefonbuch -> Wählhilfe den Haken bei „Wählhilfe verwenden“ setzen. Wähle unter „Verbindung mit dem Telefon“ kein aktives DECT-Mobilteil aus, sondern einen unbenutzten FON-Anschluss oder ein virtuelles IP-Telefon als Dummy – so klingeln beim Rundruf **9 sofort alle FRITZ!Fons.
4. WLAN prüfen: Unter WLAN -> Sicherheit den WPA-Modus auf „WPA2 (CCMP)“ stellen (der ESP8266 nutzt 2,4-GHz-WLAN).

Schritt 2: Firmware flashen & WLAN verbinden (WiFiManager)
1. Öffne Smart_Tuerklingel_Pro.ino in der Arduino IDE (bootscreen.h und anleitung.h müssen im selben Ordner liegen).
2. Wähle unter Werkzeuge: Board „LOLIN(WEMOS) D1 R2 & mini“, Flash Size „4MB (FS:2MB OTA:~1019KB)“ sowie bei Erstinstallation Erase Flash „All Flash Contents“.
3. Flashe den Sketch auf den Wemos D1 Mini. Nach dem Start öffnet das Gerät für 3 Minuten (180 Sekunden) den offenen WLAN-Hotspot „Tuerklingel-Setup“.
4. Verbinde dich mit „Tuerklingel-Setup“, öffne http://192.168.4.1, tippe auf „Configure WiFi“, wähle dein 2,4-GHz-Heimnetz aus und speichere das Passwort.

Schritt 3: Basis-Setup im Browser durchführen
1. Öffne http://klingel.local (oder die auf OLED-Seite 8 angezeigte IP-Adresse) im Browser.
2. Trage im Einrichtungs-Assistenten dein Admin-/OTA-Passwort, die FRITZ!Box-IP (Standard: 192.168.178.1), deinen TR-064-Benutzernamen samt Passwort, die Ziel-Rufnummer (**9) sowie optional deinen ntfy-Kanal ein und klicke auf „Einrichtung abschließen & starten“.

3. Bedienungsanleitung am Gerät (OLED & Drehgeber)
Nach 5 Minuten Inaktivität schaltet sich das Display automatisch ab – der erste Dreh oder Klick weckt es auf, ohne versehentlich Einstellungen zu verändern.
Durch Drehen wechselst du zwischen den 8 Menü-Ansichten:
1. KLINGEL: Zeigt den Status (BEREIT / NACHTRUHE / STUMM), das letzte Klingelereignis und die Zielnummer (**9). Klick: Löst ein Test-Klingeln aus.
2. VERLAUF: Zeigt die letzten 4 Klingelereignisse mit Datum und Uhrzeit ([T] = Web-Test).
3. RUNDRUF: Klick schaltet den FRITZ!Box-Telefonrundruf dauerhaft AN oder AUS.
4. SPERRZEIT: Klick & Drehen passt die Cooldown-Sperrzeit zwischen zwei Klingelvorgängen (5–120 Sek.) dauerhaft an.
5. GONG INT.: Klick schaltet den internen Piezo-Gong (D8) dauerhaft AN oder AUS.
6. GONG EXT.: Klick schaltet den externen Hausgong über das 5V-Relais (D0) dauerhaft AN oder AUS.
7. NACHTRUHE: Klick schaltet die Nachtruhe dauerhaft AN oder AUS und zeigt darunter den eingestellten Zeitraum.
8. WLAN-INFO: Zeigt http://klingel.local, die IP-Adresse, den letzten TR-064-Status, die WLAN-Signalstärke und ein Icon bei aktiver Browser-Verbindung.

4. Bedienung über das Web-Dashboard & OTA-Updates
Öffne im Browser http://klingel.local (oder die auf Seite 8 angezeigte IP-Adresse):
• Hauptkarte: Live-Uhrzeit, Betriebsstatus, FRITZ!Box-Verbindungsstatus, letztes Klingelereignis samt Gesamtzähler sowie Buttons für „Test-Klingeln auslösen“ und „Display aufwecken“.
• Klingel-Protokoll: Tages- und Gesamtzähler sowie die letzten 40 Klingelereignisse mit CSV-Export (tuerklingel_protokoll.csv).
• Einstellungen (Passwortgeschützt):
  • FRITZ!Box-Parameter: IP-Adresse, Port (49000), Benutzername, Passwort, Ziel-Rufnummer (**9), Telefon-Klingeldauer (3–30 Sek., Standard: 7 Sek.) und Sperrzeit (3–120 Sek., Standard: 20 Sek.).
  • Benachrichtigungen & Zeit: ntfy-Topic, eigener ntfy-Server (z. B. http://ntfy.sh oder lokale Server-IP), Nachtruhe-Uhrzeiten und NTP-Zeitserver.
  • Schnellschalter, Melodie & Tests: Rundruf, Gong intern (Piezo), Gong Extern (5V-Relais an D0), Piezo-Gong Melodie (5 Varianten), Nachtruhe, Nachts-Anruf, ntfy-Push, Status-LED, Gong Intern-Test, Test Extern-Gong und LED-Test.
  • Wartung & Backup: JSON-Backup speichern (tuerklingel_pro_backup.json) & wiederherstellen, Passwort ändern, WLAN zurücksetzen, Werkseinstellungen, ESP-Neustart und direktes .bin-Firmware-Update (auch per ArduinoOTA über Werkzeuge -> Port -> Netzwerk-Ports möglich).

5. Technischer Anschlussplan (Wemos D1 Mini / ESP8266)
• 1,3" OLED Display (SH1106): VCC / GND -> Wemos 3V3 / G | SCL / SDA -> Wemos D1 / D2 (I2C)
• Drehgeber (KY-040): + / GND -> Wemos 3V3 / G | CLK / DT / SW -> Wemos D6 / D7 / D3
• Piezo-Buzzer (passiv): + / - -> Wemos D8 (GPIO 15) / G
• WS2812B LED (1 Pixel, optional): DIN / 5V / GND -> Wemos D4 (GPIO 2) / 5V / G
• Klingeltaster / Optokoppler (PC817 / LTV-814): Signal -> Wemos D5 (GPIO 14) gegen GND (beim Anschluss an einen 8V–12V AC Klingeltrafo zwingend über Optokoppler galvanisch trennen!)
• 5V-Relaismodul (optional, Low-Level-Trigger für externen Gong): IN / VCC / GND -> Wemos D0 (GPIO 16) / 5V / G
• Optional 5V-Versorgung aus Klingeltrafo: 8V–12V AC Dauerstrom -> Brückengleichrichter (4x 1N4007) -> Glättungselko (470 µF / 50V) -> Step-Down-Wandler LM2596 (vorab auf exakt 5,0 V DC einregeln!) -> Wemos 5V / G.
)rawliteral";