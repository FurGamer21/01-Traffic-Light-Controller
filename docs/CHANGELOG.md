# Changelog

## Nach v1.0.0

- GitHub-Links und Portfolio-/Bewerbungsnotizen auf main ergaenzt.
  Der validierte Tag und das Quellpaket bleiben unveraendert.

## 1.0.0 - 2026-12-08

Erster Portfolio-Quellrelease. [GitHub-Release](https://github.com/FurGamer21/01-Traffic-Light-Controller/releases/tag/v1.0.0).

### Funktion

- Tastergesteuerte Ampel: Gruen -> Gelb (1 s) -> Rot (5 s) -> Rot-Gelb (1 s) -> Gruen.
- Nicht blockierende FSM, 50-ms-Entprellung und einmaliges Druckereignis.
- Tastendruecke waehrend eines Zyklus werden nicht gespeichert; Halten
  loest keinen zweiten Zyklus aus. Beim Start gehaltener Taster startet
  nach Entprellung einmalig einen Zyklus.
- Ampel, Taster und Anwendungsschleife in getrennten C-Modulen.

### Qualitaet und Nachweise

- GPIO-Konfiguration und LED-Ausgaben mit ESP_ERROR_CHECK geprueft.
- Benannte Zeitkonstanten, const fuer unveraenderliche lokale Werte und
  versionierte Vorgaben fuer 100 Hz und die erkannte 4-MB-Flashgroesse.
- 13 Host-Testfaelle bei 100 Hz und 1000 Hz in Debug/Release bestanden:
  52 Testfallausfuehrungen, einschliesslich Ueberlauf und GPIO-Fehlerbehandlung.
- Statische Analyse der Produktionsmodule ohne Befund; frischer ESP-IDF-
  Build erfolgreich, Flashdaten verifiziert und sechs Hardware-
  Funktionspruefungen vom Nutzer bestaetigt.
- Anforderungen, Architektur, Schnittstellen, Build-/Flash-/Testanleitung,
  Entwicklungsumgebung und technische Entscheidungen dokumentiert.
- Stueckliste, Pinout, drei Originalfotos, Herstellerlinks und KiCad-
  Anschlussplan mit PDF, Netzliste und fehlerfreiem ERC vorhanden.

Bekannte Grenzen: [Release-Notizen](release-v1.0.0.md) und
[Validierungsbericht](validation-report.md). Keine quantitativen
elektrischen oder Echtzeit-Nachweise und keine PCB-Fertigungsfreigabe.

## Entwicklung vor 1.0.0

Die bisherige Git-Historie bleibt unveraendert erhalten:

| Commit | Aenderung laut Git-Historie |
| --- | --- |
| `3096467` | Ampel und Taster in getrennte Module ausgelagert. |
| `9ccfe8b` | Nicht blockierende FSM und Tasterentprellung implementiert. |
| `328af30` | Wiederholten Ampelzyklus bei gehaltenem Taster korrigiert. |
| `451895c` | Tastergesteuerte Ampel implementiert. |
| `1549895` | Projekt eingerichtet und GPIO-/Tastertest umgesetzt. |
