#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// 1. Ağ Bilgileri (Sınıftaki Wi-Fi veya telefon internet paylaşımı bilgilerini girin)
const char* ssid = "asd";
const char* password = "12345...,";

// 80 portu üzerinden web sunucusu başlatıyoruz
ESP8266WebServer server(80);

// Wemos D1 Mini dahili LED pini (D4 = GPIO 2)
const int ledPin = LED_BUILTIN; 

// Öğrencilerin telefon veya bilgisayardan göreceği basit HTML sayfası
String htmlSayfasi(String durum) {
  String sayfa = "<!DOCTYPE html><html><head><meta charset='UTF-8'>";
  sayfa += "<meta name='viewport' content='width=device-width, initial-scale=1.0'>";
  sayfa += "<title>Havva'nın Wemos D1 Mini Kontrol Çalışması</title>";
  sayfa += "<style>body{font-family:sans-serif; text-align:center; margin-top:50px;}";
  sayfa += ".buton{display:inline-block; padding:15px 30px; font-size:20px; color:white; text-decoration:none; border-radius:8px; margin:10px;}";
  sayfa += ".ac{background-color:#28a745;} .kapat{background-color:#dc3545;}</style></head><body>";
  sayfa += "<h1>Havva'nın Wemos D1 Mini Kontrol Çalışması</h1>";
  sayfa += "<p>Şu anki LED Durumu: <b>" + durum + "</b></p>";
  sayfa += "<a href='/ac' class='buton ac'>LED'i YAK</a>";
  sayfa += "<a href='/kapat' class='buton kapat'>LED'i SÖNDÜR</a>";
  sayfa += "</body></html>";
  return sayfa;
}

// Ana sayfaya (/) girildiğinde çalışacak fonksiyon
void anaSayfa() {
  String durum = (digitalRead(ledPin) == LOW) ? "AÇIK ": "KAPALI";
  server.send(200, "text/html", htmlSayfasi(durum));
}

// /ac adresine gidildiğinde çalışacak fonksiyon
void ledAc() {
  digitalWrite(ledPin, LOW); // Dahili LED LOW ile yanar
  server.send(200, "text/html", htmlSayfasi("<font color='green'>AÇIK</font>"));
}

// /kapat adresine gidildiğinde çalışacak fonksiyon
void ledKapat() {
  digitalWrite(ledPin, HIGH); // Dahili LED HIGH ile söner
  server.send(200, "text/html", htmlSayfasi("<font color='red'>KAPALI</font>"));
}

void setup() {
  Serial.begin(115200);
  
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, HIGH); // Başlangıçta LED kapalı olsun

  // Wi-Fi bağlantısını başlat
  WiFi.begin(ssid, password);
  Serial.print("Ağa bağlanılıyor");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nBağlantı Başarılı!");
  Serial.print("Tarayıcıya yazılacak IP Adresi: ");
  Serial.println(WiFi.localIP());

  // Web adreslerini (URL) fonksiyonlara bağlıyoruz
  server.on("/", anaSayfa);
  server.on("/ac", ledAc);
  server.on("/kapat", ledKapat);

  server.begin(); // Sunucuyu başlat
}

void loop() {
  server.handleClient(); // Gelen tarayıcı isteklerini sürekli dinle
}
