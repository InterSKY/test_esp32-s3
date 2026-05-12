#include "Arduino.h"
#include "WiFi.h"
#include "Audio.h"

// Твої робочі піни
#define I2S_BCLK      11
#define I2S_LRC       10
#define I2S_DOUT      12
#define PIN_SD        14 // Пін увімкнення підсилювача

Audio audio;

void setup() {
    Serial.begin(115200);

    // 1. Активуємо підсилювач (SD пін)
    pinMode(PIN_SD, OUTPUT);
    digitalWrite(PIN_SD, HIGH); 

    // 2. Налаштування пам'яті та буфера (важливо для 320k)
    if(psramInit()) {
        audio.setBufsize(64000, 252000); 
        Serial.println("PSRAM Buffer OK");
    }

    // 3. Підключення до Wi-Fi
    WiFi.begin("Admin-iPhone", "wifi1222");
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nWiFi Connected!");

    // 4. Ініціалізація аудіо
    audio.setPinout(I2S_BCLK, I2S_LRC, I2S_DOUT);
    audio.setVolume(5); // Збільшив до 12, щоб краще чути якість 320k
    
    // 5. Запуск потоку (Буковинська хвиля 320k)
    audio.connecttohost("http://100.cv.ua:8000/play2");
}

void loop() {
    audio.loop(); // Цього достатньо для відтворення
}

// Вивід назви пісні та інформації в консоль
void audio_info(const char *info){
    Serial.print("Info: "); Serial.println(info);
}

void audio_showstation(const char *info){
    Serial.print("Station: "); Serial.println(info);
}
