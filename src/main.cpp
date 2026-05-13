#include "Arduino.h"
#include "WiFi.h"
#include "Audio.h"
#include "WebServer.h" // Додаємо бібліотеку веб-сервера

#define I2S_BCLK      11
#define I2S_LRC       10
#define I2S_DOUT      12
#define PIN_SD        14

Audio audio;
WebServer server(80); // Створюємо веб-сервер на стандартному 80 порту

// Функція, яка віддає HTML-сторінку з кнопкою в браузер
void handleRoot() {
    String html = "<!DOCTYPE html><html><head><meta charset='UTF-8'>";
    html += "<meta name='viewport' content='width=device-width, initial-scale=1.0'>";
    html += "<title>ESP32 Audio Control</title>";
    html += "<style>body{font-family:Arial; text-align:center; margin-top:50px; background:#f0f0f0;} ";
    html += ".btn{padding:20px 40px; font-size:24px; cursor:pointer; background:#007bff; color:white; border:none; border-radius:10px;}</style>";
    html += "</head><body>";
    html += "<h1>Радіо Керування</h1>";
    html += "<button class='btn' onclick='togglePlay()'>Play / Pause</button>";
    
    // Скрипт, який тиснутиме на паузу без перезавантаження сторінки
    html += "<script>function togglePlay(){ fetch('/toggle'); }</script>";
    html += "</body></html>";
    
    server.send(200, "text/html", html);
}

// Функція, яка реагує на натискання кнопки
void handleToggle() {
    audio.pauseResume(); // Перемикає стан: Play -> Pause або Pause -> Play
    server.send(200, "text/plain", "OK");
}

void setup() {
    Serial.begin(115200);

    pinMode(PIN_SD, OUTPUT);
    digitalWrite(PIN_SD, HIGH); 

    if(psramInit()) {
        audio.setBufsize(64000, 252000); 
    }

    WiFi.begin("Admin-iPhone", "wifi1222");
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nWiFi Connected!");
    
    // Виводимо IP-адресу плати в консоль (її треба буде ввести в браузері)
    Serial.print("Перейдіть за адресою: http://");
    Serial.println(WiFi.localIP());

    audio.setPinout(I2S_BCLK, I2S_LRC, I2S_DOUT);
    audio.setVolume(12); 
    audio.connecttohost("http://100.cv.ua:8000/play2");

    // Налаштування логіки веб-сервера
    server.on("/", handleRoot);         // Головна сторінка
    server.on("/toggle", handleToggle); // Запит на паузу/плей
    server.begin();                     // Запуск сервера
}

void loop() {
    audio.loop();
    server.handleClient(); // Обов'язково додаємо обробку веб-запитів у цикл
}

void audio_info(const char *info){ Serial.print("Info: "); Serial.println(info); }
void audio_showstation(const char *info){ Serial.print("Station: "); Serial.println(info); }
