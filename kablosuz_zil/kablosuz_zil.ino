
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ---------------------------------
// WIFI AYARLARI
// ---------------------------------
const char* ssid = "asd";
const char* password = "12345...,";

// ---------------------------------
// WEB SUNUCUSU
// ---------------------------------
ESP8266WebServer server(80);

// ---------------------------------
// PIN TANIMLAMALARI
// ---------------------------------
const int BUTON_PIN = D5;
const int LED_PIN = D1;

// ---------------------------------
// BUTON DEBOUNCE
// ---------------------------------
int fizikselButonDurumu = HIGH;
int sonOkunanDeger = HIGH;

unsigned long sonDegisimZamani = 0;
const unsigned long debounceSuresi = 30;

// ---------------------------------
// WEB SAYFASI
// ---------------------------------
String htmlSayfasi() {

  String sayfa = "<!DOCTYPE html><html lang='tr'>";
  sayfa += "<head>";
  sayfa += "<meta charset='UTF-8'>";
  sayfa += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  sayfa += "<title>Kablosuz Zil</title>";

  sayfa += "<style>";
  sayfa += "body{font-family:Arial;text-align:center;background:#eee;padding:25px 10px;}";
  sayfa += "h1{color:#222;}";
  sayfa += "#zil{width:250px;margin:40px auto;padding:30px 10px;";
  sayfa += "background:black;color:white;border-radius:15px;";
  sayfa += "font-size:23px;font-weight:bold;}";
  sayfa += "#durum{font-size:18px;margin-top:25px;}";
  sayfa += ".bilgi{color:#666;font-size:14px;}";
  sayfa += "</style>";

  sayfa += "</head><body>";

  sayfa += "<h1>🔔 Kablosuz Kapı Zili</h1>";

  sayfa += "<div id='zil'>ZİL BEKLEMEDE</div>";

  sayfa += "<p id='durum'>Buton bekleniyor...</p>";

  sayfa += "<p class='bilgi'>";
  sayfa += "Bu ekran fiziksel butonun durumunu gösterir.";
  sayfa += "</p>";

  // JavaScript ile buton durumunu kontrol et
  sayfa += "<script>";

  sayfa += "async function durumKontrol(){";

  sayfa += "try{";

  sayfa += "const cevap=await fetch('/durum?t='+Date.now(),";
  sayfa += "{cache:'no-store'});";

  sayfa += "if(!cevap.ok) throw new Error('Sunucu hatasi');";

  sayfa += "const veri=await cevap.json();";

  sayfa += "const zil=document.getElementById('zil');";
  sayfa += "const durum=document.getElementById('durum');";

  sayfa += "if(veri.pressed){";

  sayfa += "zil.style.backgroundColor='green';";
  sayfa += "zil.innerHTML='ZİL ÇALIYOR';";
  sayfa += "durum.innerHTML='Fiziksel butona basıldı!';";

  sayfa += "}else{";

  sayfa += "zil.style.backgroundColor='black';";
  sayfa += "zil.innerHTML='ZİL BEKLEMEDE';";
  sayfa += "durum.innerHTML='Butona basılmıyor.';";

  sayfa += "}";

  sayfa += "}catch(hata){";

  sayfa += "document.getElementById('durum').innerHTML=";
  sayfa += "'Wemos bağlantısı kesildi!';";

  sayfa += "}";

  sayfa += "}";

  // Her 200 milisaniyede bir kontrol
  sayfa += "setInterval(durumKontrol,200);";

  // Sayfa açıldığında ilk kontrol
  sayfa += "durumKontrol();";

  sayfa += "</script>";

  sayfa += "</body></html>";

  return sayfa;
}

// ---------------------------------
// ANA SAYFA
// ---------------------------------
void anaSayfa() {

  server.send(
    200,
    "text/html; charset=utf-8",
    htmlSayfasi()
  );

}

// ---------------------------------
// BUTON DURUMUNU GÖNDER
// ---------------------------------
void butonDurumu() {

  bool basildi = (fizikselButonDurumu == LOW);

  String cevap = "{\"pressed\":";

  if (basildi) {
    cevap += "true";
  } else {
    cevap += "false";
  }

  cevap += "}";

  server.sendHeader("Cache-Control", "no-store");

  server.send(
    200,
    "application/json",
    cevap
  );

}

// ---------------------------------
// SETUP
// ---------------------------------
void setup() {

  Serial.begin(115200);
  delay(500);

  Serial.println();
  Serial.println("================================");
  Serial.println("       KABLOSUZ ZIL");
  Serial.println("================================");

  // Pin ayarlari
  pinMode(BUTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);

  // Wi-Fi baglantisi
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.println();
  Serial.print("Wi-Fi agina baglaniliyor: ");
  Serial.println(ssid);

  while (WiFi.status() != WL_CONNECTED) {

    delay(500);
    Serial.print(".");

  }

  Serial.println();
  Serial.println("Wi-Fi BAGLANTISI BASARILI!");

  // Ag bilgileri
  Serial.print("IP Adresi      : ");
  Serial.println(WiFi.localIP());

  Serial.print("Ag Gecidi      : ");
  Serial.println(WiFi.gatewayIP());

  Serial.print("Sinyal Gucu    : ");
  Serial.print(WiFi.RSSI());
  Serial.println(" dBm");

  // Web adresleri
  server.on("/", anaSayfa);
  server.on("/durum", butonDurumu);

  // Sunucuyu baslat
  server.begin();

  Serial.println();
  Serial.println("WEB SUNUCUSU BASLATILDI!");

  Serial.print("Ana Sayfa      : http://");
  Serial.print(WiFi.localIP());
  Serial.println("/");

  Serial.print("Buton Durumu   : http://");
  Serial.print(WiFi.localIP());
  Serial.println("/durum");

  Serial.println();
  Serial.println("Fiziksel buton bekleniyor...");
  Serial.println("================================");

}

// ---------------------------------
// LOOP
// ---------------------------------
void loop() {

  // Fiziksel butonu oku
  int okunanDeger = digitalRead(BUTON_PIN);

  // Ham deger degisti mi?
  if (okunanDeger != sonOkunanDeger) {

    sonDegisimZamani = millis();

    sonOkunanDeger = okunanDeger;

  }

  // Buton kararlı hale geldi mi?
  if (millis() - sonDegisimZamani > debounceSuresi) {

    if (sonOkunanDeger != fizikselButonDurumu) {

      fizikselButonDurumu = sonOkunanDeger;

      if (fizikselButonDurumu == LOW) {

        Serial.println("BUTONA BASILDI - ZIL CALIYOR");

      } else {

        Serial.println("BUTON BIRAKILDI - ZIL BEKLEMEDE");

      }

    }

  }

  // LED kontrolu
  if (fizikselButonDurumu == LOW) {

    digitalWrite(LED_PIN, HIGH);

  } else {

    digitalWrite(LED_PIN, LOW);

  }

  // Web isteklerini karsila
  server.handleClient();

}
