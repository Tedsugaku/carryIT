#include <Arduino.h>

const uint8_t num_sensors = 8;
const uint8_t sensor_pins[num_sensors] = {A0, A1, A2, A3, A4, A5, 3, 4};
const uint8_t pin_emisor = 2;
const unsigned int timeout_us = 2500;
const unsigned int umbral_us = 1000;

unsigned int valores[num_sensors];

void leerSensores() {
    for (uint8_t i = 0; i < num_sensors; i++){
        valores[i] = timeout_us;
        pinMode(sensor_pins[i], OUTPUT);
        digitalWrite(sensor_pins[i], HIGH);
    }
    delayMicroseconds(10);

    for (uint8_t i =  0; i < num_sensors; i++){
        pinMode(sensor_pins[i], INPUT);
    }
    unsigned long inicio = micros();
    unsigned long tiempo;
    while ((tiempo = micros() - inicio) < timeout_us){
        for (uint8_t i = 0; i < num_sensors; i++){
            if (valores[i] == timeout_us && digitalRead(sensor_pins[i]) == LOW){
                valores[i] = tiempo;
            }
        }
    }
}

void setup() {
    Serial.begin(9600);
    pinMode(pin_emisor, OUTPUT);
    digitalWrite(pin_emisor, HIGH);
}

void loop() {
    leerSensores();
    for (uint8_t i = 0; i < num_sensors; i++){
        Serial.print(valores[i] > umbral_us ? 0 : 1);
        Serial.print("\t");
    }
    Serial.println();
    delay(100);
}