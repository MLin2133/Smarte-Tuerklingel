/*
Smarter Türklingel Pro – Projektbeschreibung & Bedienungsanleitung

1. Funktionsbeschreibung
Der Smarter Türklingel Pro ist eine intelligente, vollständig lokal im Heimnetz arbeitende Türklingel-Erweiterung auf Basis eines Wemos D1 Mini (ESP8266) und eines 1,3-Zoll-OLED-Displays. Sobald jemand den Klingeltaster betätigt, löst der Mikrocontroller über die lokale TR-064-Schnittstelle deiner FRITZ!Box (per direktem, speicherschonendem HTTP-Digest-Verfahren ohne externe SOAP-Bibliothek) einen internen Rundruf (**9) auf allen angeschlossenen DECT- und IP-Telefonen aus, legt nach Ablauf der eingestellten Telefon-Klingeldauer (Standard: 7 Sekunden) automatisch wieder auf, spielt auf Wunsch einen lokalen Zweiklang-Gong über einen Piezo-Buzzer ab(inklusive 5 im Web-Dashboard auswählbarer Melodien: Klassik Zweiklang, Westminster-Gong, Dreiklang Aufsteigend, Retro-Münze oder Dezent & Kurz), lässt die Status-LED aufblinken, sendet eine Push-Mitteilung (ntfy) aufs Smartphone und protokolliert das Ereignis mit Datum und Uhrzeit dauerhaft im EEPROM.

1.0 Highlights & Ausstattung
- Zero-Code-Inbetriebnahme (Web-Setup-Assistent): Nach dem Flashen sind keinerlei Änderungen am Quellcode nötig – nach der WLAN-Verbindung startet automatisch ein geführter Einrichtungs-Assistent im Browser (http://klingel.local bzw. IP-Adresse) zur Festlegung von Admin-Passwort, FRITZ!Box-IP, TR-064-Benutzerdaten, Ziel-Rufnummer (**9) und optionalem ntfy-Push-Kanal.
- Lokale Bedienung (8 Menüseiten): Kontrastreiches 1,3-Zoll-OLED-Display (SH1106) mit Drehgeber (Rotary Encoder), individueller Startgrafik (bootscreen.h) inklusive Autoren-Monogramm, Live-Statusanzeige („BEREIT“ / „NACHTRUHE“ / „STUMM“ / „ES KLINGELT!“), Klingel-Verlauf der letzten Ereignisse, Schnellschalter für Rundruf, Sperrzeit (Cooldown), Gong intern, Gong Extern (5V-Relais) und Nachtruhe sowie einer optionalen WS2812B-Status-LED (Grün = aktiv & bereit, Gelb = Rundruf deaktiviert, Blau = Setup/WLAN fehlt, Cyan-Blitz = es klingelt).
- Smartes Web-Dashboard: Live-Datum & Uhrzeit, farbcodierter Betriebszustand („AKTIV & BEREIT“ / „NACHTRUHE AKTIV“ / „STUMM“), FRITZ!Box-Verbindungsstatus, Anzeige des letzten Klingelereignisses samt Gesamtzähler, 1-Klick-Button „Test-Klingeln auslösen“, Klingel-Protokoll (letzte 40 Ereignisse mit Tageszähler und CSV-Export), JSON-Backup & Restore sowie passwortgeschützte Einstellungen für FRITZ!Box-Zugangsdaten, Ziel-Rufnummer, Telefon-Klingeldauer (3–30 Sek., Standard: 7 Sek.), Sperrzeit (3–120 Sek., Standard: 20 Sek.), Auswahl der Piezo-Gong-Melodie (5 Varianten inkl. Sofort-Vorschau), getrennter Steuerung für internen Piezo-Gong („Gong intern“ / „Gong Intern-Test“) und externen Hausgong über ein 5V-Relais an D0 („Gong Extern“ / „Test Extern-Gong“), ntfy-Kanal, ntfy-Server, Nachtruhe-Zeiten (inkl. Option „Nachts Anruf: AN/AUS“), NTP-Zeitserver, Passwort-Änderung, WLAN-/Werks-Reset, ESP-Neustart und direktem Browser-Firmware-Update (.bin).
- Flexible Push-Mitteilungen (ntfy.sh oder eigener lokaler ntfy-Server): Sofortige Benachrichtigung aufs Smartphone bei jeder Klingelbetätigung inklusive Zeitstempel und Rundruf-Status – ideal, wenn man sich im Garten, im Keller oder unterwegs befindet.
- WLAN & kabellose Updates (OTA & Web-Updater): Integrierter WiFiManager (WLAN: Tuerklingel-Setup / IP: 192.168.4.1), automatische Uhrzeit-Synchronisation (NTP) inklusive Nachtruhe (Standard: 22:00–07:00 Uhr) sowie kabellose Firmware-Updates sowohl direkt aus der Arduino IDE (ArduinoOTA) als auch per .bin-Upload direkt im Web-Dashboard.

1.1 Warum eine eigene smarte Türklingel statt einer Cloud-Klingel? (Pro & Kontra)
Vorteile der eigenen smarten Türklingel (Pros)
- 100 % lokal & ohne Cloud-Zwang: Die Kommunikation mit der FRITZ!Box erfolgt ausschließlich direkt im eigenen Heimnetz per TR-064 – keine Abhängigkeit von Hersteller-Servern, keine monatlichen Abo-Gebühren und voller Datenschutz.
- Bestehende Telefone als Klingelerweiterung: Alle vorhandenen FRITZ!Fon-Handteile, DECT-Telefone und Smartphones mit FRITZ!App Fon klingeln sofort mit – perfekt für große Häuser, Werkstätten oder den Garten.
- Bestehende Klingelanlage bleibt erhalten: Durch den Anschluss über einen Optokoppler arbeitet der Monitor parallel zur vorhandenen Haustürklingel; selbst bei einem WLAN-Ausfall funktioniert der klassische Hausgong unverändert weiter.
- Volle Kontrolle & Nachtruhe: Individuell einstellbare Klingeldauer und Ruhezeiten verhindern zuverlässig, dass es endlos läutet oder abends/nachts versehentlich das ganze Haus geweckt wird.

Vorteile einer fertigen Video-Türklingel (Kontras des DIY-Monitors)
- Kein Live-Video / Gegensprechen: Der Fokus liegt auf zuverlässiger akustischer, telefonischer und mobiler Signalisierung sowie Protokollierung, nicht auf Video-Streaming.
- Einmaliger Aufbau nötig: Während fertige WLAN-Klingeln sofort einsatzbereit sind, fallen hier ca. 10–15 € Materialkosten (Wemos D1 Mini, OLED, Drehgeber, Buzzer, Optokoppler) und einmaliger Zusammenbau an.

2. Inbetriebnahme & Erste Einrichtung

Schritt 1: FRITZ!Box einrichten (TR-064, Benutzer, Wählhilfe & WLAN)
1. Öffne http://fritz.box und aktiviere unter Heimnetz -> Netzwerk -> Netzwerkeinstellungen (Abschnitt Heimnetzfreigaben) den Punkt „Zugriff für Anwendungen zulassen“ (bzw. „Zugriff für Apps erlauben“) -> Übernehmen.
2. Erstelle unter System -> FRITZ!Box-Benutzer -> Benutzer hinzufügen einen eingeschränkten Benutzer (z. B. „Tuerklingel“) mit eigenem Passwort. Entferne alle Haken bei anderen Berechtigungen (insbesondere Internetzugang und FRITZ!Box-Einstellungen) und setze ausschließlich den Haken bei „Sprachnachrichten, Faxnachrichten, FRITZ!App Fon und Anrufliste“ -> Übernehmen.
3. Gehe auf Telefonie -> Telefonbuch -> Wählhilfe, aktiviere „Wählhilfe verwenden“. WICHTIG: Wähle unter „Verbindung mit dem Telefon“ kein aktives FRITZ!Fon aus (sonst klingelt nur dieses Gerät als Rückruf), sondern einen freien analogen Anschluss (z. B. FON 1) oder lege unter Telefonie -> Telefoniegeräte ein virtuelles LAN/WLAN (IP-Telefon) als Dummy-Gerät an und wähle dieses in der Wählhilfe aus -> Übernehmen.
4. WLAN-Hinweis: Der ESP8266 unterstützt ausschließlich 2,4-GHz-WLAN mit „WPA2 (CCMP)“. Falls der Modus „WPA2 + WPA3“ aktiv ist und sich das Gerät nicht verbindet, unter WLAN -> Sicherheit auf „WPA2 (CCMP)“ umstellen.

Schritt 2: Firmware flashen & WLAN verbinden (WiFiManager)
1. Öffne Smart_Tuerklingel_Pro.ino in der Arduino IDE (bootscreen.h muss im selben Ordner liegen).
2. Stelle unter Werkzeuge zwingend die richtige Flash-Größe ein: Board „LOLIN(WEMOS) D1 R2 & mini“, Flash Size „4MB (FS:2MB OTA:~1019KB)“ sowie bei Erstinstallation Erase Flash „All Flash Contents“ (bei zu kleinem Flash wie 1MB entsteht ein Bootloop).
3. Flashe den Sketch auf deinen Wemos D1 Mini. Nach dem Start öffnet das Gerät automatisch für 3 Minuten (180 Sekunden) den WLAN-Hotspot „Tuerklingel-Setup“.
4. Verbinde dich mit „Tuerklingel-Setup“ (ohne Passwort), öffne im Browser http://192.168.4.1, tippe auf „Configure WiFi“, wähle dein 2,4-GHz-Heimnetz aus, gib das WLAN-Passwort ein und bestätige mit „Save“.

Schritt 3: Ersteinrichtung im Browser (Setup-Assistent)
1. Sobald der Monitor mit deinem WLAN verbunden ist, zeigt das OLED-Display den Hinweis „Ersteinrichtung: http://klingel.local“.
2. Öffne http://klingel.local (oder die im Router / auf Menüseite 7 angezeigte IP-Adresse) im Browser:
  - Lege dein persönliches Admin- & OTA-Passwort fest (mindestens 4 Zeichen).
  - Prüfe die FRITZ!Box IP-Adresse (Standard: 192.168.178.1).
  - Trage deinen TR-064 Benutzernamen und das zugehörige FRITZ!Box-Passwort ein.
  - Lege die Ziel-Rufnummer fest (Standard: **9 für Rundruf an alle Telefone).
  - Optional: Trage deinen persönlichen ntfy-Kanalnamen (Topic) für Smartphone-Push ein.
3. Klicke auf „Einrichtung abschließen & starten“ – alle Daten werden dauerhaft im EEPROM gespeichert und das normale Web-Dashboard öffnet sich.

3. Bedienungsanleitung am Gerät (OLED & Drehgeber)
Beim Einschalten zeigt das Display für 3,0 Sekunden den Startbildschirm („SMARTE KLINGEL – KLINGEL PRO“) mit Glockensymbol und dem Autoren-Logo unten rechts. Nach 5 Minuten Inaktivität schaltet sich das Display automatisch ab – der erste Dreh oder Klick weckt es auf.
Durch Drehen wechselst du zwischen den 8 Menü-Ansichten (oben links Uhrzeit, oben rechts Datum):

1. KLINGEL (Hauptansicht):
  - Zeigt den aktuellen Betriebszustand („BEREIT“, „NACHTRUHE“ oder „STUMM“), Datum und Uhrzeit des letzten Klingelns sowie die hinterlegte Zielnummer (**9). Ein Klick löst sofort ein Test-Klingeln aus.
2. VERLAUF:
  - Zeigt die letzten 4 Klingelereignisse untereinander mit Datum und Uhrzeit ([T] kennzeichnet ein über das Web-Dashboard oder den Drehgeber ausgelöstes Test-Klingeln).
3. RUNDRUF:
  - Klick schaltet den FRITZ!Box-Telefonrundruf dauerhaft AN oder AUS.
4. SPERRZEIT:
  - Klick aktiviert den Bearbeitungsmodus, Drehen verändert die Cooldown-Sperrzeit (5 bis 120 Sekunden) gegen Mehrfachauslösungen, erneuter Klick speichert im EEPROM.
5. GONG INTERN:
  - Klick schaltet den lokalen Gong des Piezo-Buzzers dauerhaft AN oder AUS.
6. GONG EXTERN:
  - Klick schaltet den externen Hausgong über das 5V-Relais (D0) dauerhaft AN oder AUS.
7. NACHTRUHE:
  - Klick schaltet die Nachtruhe dauerhaft AN oder AUS und zeigt darunter den konfigurierten Zeitraum (z. B. 22:00 - 07:00 Uhr).
8. WLAN-INFO:
  - Zeigt die lokale Webadresse (http://klingel.local), die IP-Adresse, den Status des letzten TR-064-Aufrufs, die WLAN-Signalstärke in dBm inklusive 4-Ring-Fächersymbol sowie rechts ein Smartphone-Symbol mit Häkchen bei aktiver Browser-Verbindung.

4. Technischer Anschlussplan (Wemos D1 Mini / ESP8266)
A. Pin-Belegung am Wemos D1 Mini
- 1,3" OLED Display (SH1106): VCC / GND -> Wemos 3V3 / G (Stromversorgung 3,3V)
- 1,3" OLED Display (SH1106): SCL / SDA -> Wemos D1 / D2 (I2C Takt- und Datenleitung, normale Ausrichtung: U8G2_R0)
- Drehgeber (KY-040): + / GND -> Wemos 3V3 / G (Stromversorgung 3,3V)
- Drehgeber (KY-040): CLK / DT / SW -> Wemos D6 / D7 / D3 (Drehrichtung A/B und Tastendruck)
- Piezo-Buzzer (passiv, intern): + / - -> Wemos D8 / GND (PWM-Signal fuer Klick-Toene & Zweiklang-Gong)
- WS2812B LED (1 Pixel, optional): DIN / 5V / GND -> Wemos D4 / 5V / G (farbliche Statusanzeige & Klingel-Blitz)
- Klingeltaster / Optokoppler-Ausgang: Signal / GND -> Wemos D5 / G (interner Pull-Up aktiv, loest bei Verbindung nach GND aus)
- 5V-Relaismodul (optional, Low-Level-Trigger): IN / VCC / GND -> Wemos D0 (GPIO 16) / 5V / G (schaltet für 500 ms den externen Hausgong; Schließer-Kontakte COM & NO parallel zum Klingeltaster anschließen)

B. Anschluss an bestehende Klingelanlage (Sicherheitshinweis!)
- Potenzialfreier Taster: Ein reiner Taster ohne Fremdspannung kann direkt zwischen Pin D5 (GPIO 14) und GND (G) angeschlossen werden.
- Klingelanlage mit Klingeltrafo (8V–12V AC/DC): Niemals direkt an den ESP8266 anschließen! Schalte zwingend ein Optokoppler-Modul (z. B. PC817 / LTV-814 mit Vorwiderstand und Schutzdiode) dazwischen: Die Eingangsseite des Optokopplers wird parallel zum bestehenden Gong/Klingeltrafo angeschlossen, der galvanisch getrennte Ausgang (Kollektor/Emitter) wird an D5 und GND des Wemos D1 Mini geklemmt.
*/