// minimal Beispiel um den UV-Index zu messen.
// für eine Anleitung schaue in die readme.md Datei.

// modified by Victor
// to calculate UV index directly

// Analog Pin, an dem der Sensor angeschlossen ist
const int sensorPin = A0;
// so viele Messungen werden für den Mittelwert verwendet
const int anzahlMessungen = 1024;

void setup() {
    delay(500);
    Serial.begin(115200);
    unsigned long startZeit = millis();
    while ((!Serial) && ((millis() - startZeit) < 6000)) {
        // warte bis der computer sich mit dem Arduino Seriell verbunden hat.
        // oder mache nach über 6s warten ohne Verbindung weiter.
        1;
    }
    delay(500);
    Serial.println("Grove_UV_Sensor_minimal.ino");
}

void loop() {
    // messe oft und addiere die Werte
    long summe = 0;
    for (int i = 0; i < anzahlMessungen; i++) {
        summe = summe + analogRead(sensorPin);
        delay(2);
    }
    // berechne den Mittelwert
    long mittelwert = summe / anzahlMessungen;
    // rechne den Wert in den UV-Index um (Formel laut Schaltplan des Sensors)
    float uvIndex = (mittelwert * 1000 / 4.3 - 83) / 21;

    Serial.print("Sensor: ");
    Serial.print(mittelwert);
    Serial.print(" → UV-Index: ");
    Serial.println(uvIndex);
    delay(20);
}
