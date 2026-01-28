# Client mit den Display verbinden

Nach dem Öffnen des TCP Servers muss man sich mit dem Display verbinden. Dafür muss clientseitig folgende statische IP gesetzt werden:

|Einstellung | Wert|
|------------|-----:|
| IPv4 | 192.168.4.2 |
| Netzmaske | 255.255.255.0 |
| Gateway | 192.168.4.1 |

Das angebotene Netzwerk heißt 'Display'

# Daten an das Display senden

Zur Kommunikation muss nur das Python Skript ausgeführt werden. Es gibt flgende Kommandozeilenparameter:
```
 -f  Pfad zur Bilddatei, muss gesetzt werden |
 -g  Wenn gesetzt, wird das Bild mit vier Graustufen gezeichnet
```

# Texte and das Display senden

Soll alternatic ein Text auf dem Display angezeigt werden, kann als Datei auch eine .txt Datei angegeben werden. Diese muss folgendes Format haben:
* 1.Zeile: Text der angezeigt werden soll.
* 2.Zeile: Autor (kann auch leer sein).