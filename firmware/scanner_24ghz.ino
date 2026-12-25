// Scanner real de 2,4 GHz para ESP32 LAB (AR INFORTECH)
// Varredura passiva das redes Wi-Fi ao redor: canal, RSSI, seguranca, SSID.
// Saida no Serial 115200. O ESP32 LAB (pagina web) le os marcadores @AP/@END.
//
// Formato por varredura:
//   @BEGIN
//   @AP|<canal>|<rssi>|<seguranca>|<ssid>
//   ...
//   @END|<quantidade>

#include <WiFi.h>

const uint32_t INTERVALO_MS = 5000;  // tempo entre varreduras

const char* seguranca(wifi_auth_mode_t m) {
  switch (m) {
    case WIFI_AUTH_OPEN:          return "aberta";
    case WIFI_AUTH_WEP:           return "WEP";
    case WIFI_AUTH_WPA_PSK:       return "WPA";
    case WIFI_AUTH_WPA2_PSK:      return "WPA2";
    case WIFI_AUTH_WPA_WPA2_PSK:  return "WPA/WPA2";
    case WIFI_AUTH_WPA3_PSK:      return "WPA3";
    case WIFI_AUTH_WPA2_WPA3_PSK: return "WPA2/WPA3";
    default:                      return "outra";
  }
}

void setup() {
  Serial.begin(115200);
  delay(300);
  WiFi.mode(WIFI_STA);   // modo estacao: so escuta, nao cria rede
  WiFi.disconnect();
  Serial.println("\nESP32 LAB - Scanner 2,4 GHz iniciado");
}

void loop() {
  int n = WiFi.scanNetworks();  // bloqueante; retorna qtd de redes
  Serial.println("@BEGIN");
  for (int i = 0; i < n; i++) {
    // ssid por ultimo: pode conter espacos, nunca o separador |
    Serial.printf("@AP|%d|%d|%s|%s\n",
                  WiFi.channel(i),
                  WiFi.RSSI(i),
                  seguranca(WiFi.encryptionType(i)),
                  WiFi.SSID(i).c_str());
  }
  Serial.printf("@END|%d\n", n < 0 ? 0 : n);

  WiFi.scanDelete();      // libera a memoria do resultado
  delay(INTERVALO_MS);
}
