#include <WiFi.h>
#include <WebServer.h>
#define TONE_PITCH_DEFAULT 
#include <TonePitch.h> 
#include <string>
#include <FastLED.h>


// Parametri della striscia
#define LED_PIN     5         
#define NUM_LEDS    144       // Numero di LED
#define LED_TYPE    WS2812B  // Tipo di LED
#define COLOR_ORDER GRB  
#define BUZZER_PIN 15        //pin buzzer    
CRGB leds[NUM_LEDS];

int SceltaLED = 0;


//GESTIONE CANZONI CON BUZZER
const float velocitasuono=2.5;
#define NOTE_B0  31
#define NOTE_C1  33
#define NOTE_CS1 35
#define NOTE_D1  37
#define NOTE_DS1 39
#define NOTE_E1  41
#define NOTE_F1  44
#define NOTE_FS1 46
#define NOTE_G1  49
#define NOTE_GS1 52
#define NOTE_A1  55
#define NOTE_AS1 58
#define NOTE_B1  62
#define NOTE_C2  65
#define NOTE_CS2 69
#define NOTE_D2  73
#define NOTE_DS2 78
#define NOTE_E2  82
#define NOTE_F2  87
#define NOTE_FS2 93
#define NOTE_G2  98
#define NOTE_GS2 104
#define NOTE_A2  110
#define NOTE_AS2 117
#define NOTE_B2  123
#define NOTE_C3  131
#define NOTE_CS3 139
#define NOTE_D3  147
#define NOTE_DS3 156
#define NOTE_E3  165
#define NOTE_F3  175
#define NOTE_FS3 185
#define NOTE_G3  196
#define NOTE_GS3 208
#define NOTE_A3  220
#define NOTE_AS3 233
#define NOTE_B3  247
#define NOTE_C4  262
#define NOTE_CS4 277
#define NOTE_D4  294
#define NOTE_DS4 311
#define NOTE_E4  330
#define NOTE_F4  349
#define NOTE_FS4 370
#define NOTE_G4  392
#define NOTE_GS4 415
#define NOTE_A4  440
#define NOTE_AS4 466
#define NOTE_B4  494
#define NOTE_C5  523
#define NOTE_CS5 554
#define NOTE_D5  587
#define NOTE_DS5 622
#define NOTE_E5  659
#define NOTE_F5  698
#define NOTE_FS5 740
#define NOTE_G5  784
#define NOTE_GS5 831
#define NOTE_A5  880
#define NOTE_AS5 932
#define NOTE_B5  988
#define NOTE_C6  1047
#define NOTE_CS6 1109
#define NOTE_D6  1175
#define NOTE_DS6 1245
#define NOTE_E6  1319
#define NOTE_F6  1397
#define NOTE_FS6 1480
#define NOTE_G6  1568
#define NOTE_GS6 1661
#define NOTE_A6  1760
#define NOTE_AS6 1865
#define NOTE_B6  1976
#define NOTE_C7  2093
#define NOTE_CS7 2217
#define NOTE_D7  2349
#define NOTE_DS7 2489
#define NOTE_E7  2637
#define NOTE_F7  2794
#define NOTE_FS7 2960
#define NOTE_G7  3136
#define NOTE_GS7 3322
#define NOTE_A7  3520
#define NOTE_AS7 3729
#define NOTE_B7  3951
#define NOTE_C8  4186
#define NOTE_CS8 4435
#define NOTE_D8  4699
#define NOTE_DS8 4978


int SceltaMusica = -1;
// Jingle Bells


int melody[] = {
  NOTE_E5, NOTE_E5, NOTE_E5,
  NOTE_E5, NOTE_E5, NOTE_E5,
  NOTE_E5, NOTE_G5, NOTE_C5, NOTE_D5,
  NOTE_E5,
  NOTE_F5, NOTE_F5, NOTE_F5, NOTE_F5,
  NOTE_F5, NOTE_E5, NOTE_E5, NOTE_E5, NOTE_E5,
  NOTE_E5, NOTE_D5, NOTE_D5, NOTE_E5,
  NOTE_D5, NOTE_G5
};

int tempo[] = {
  125, 125, 250,
  125, 125, 250,
  125, 125, 125, 125,
 500,
  125, 125, 125, 125,
  125, 125, 125, 60, 60,
  125, 125, 125, 125,
  250, 250
};

// We wish you a merry Christmas

int wish_melody[] = {
  NOTE_B3, 
  NOTE_F4, NOTE_F4, NOTE_G4, NOTE_F4, NOTE_E4,
  NOTE_D4, NOTE_D4, NOTE_D4,
  NOTE_G4, NOTE_G4, NOTE_A4, NOTE_G4, NOTE_F4,
  NOTE_E4, NOTE_E4, NOTE_E4,
  NOTE_A4, NOTE_A4, NOTE_B4, NOTE_A4, NOTE_G4,
  NOTE_F4, NOTE_D4, NOTE_B3, NOTE_B3,
  NOTE_D4, NOTE_G4, NOTE_E4,
  NOTE_F4
};

int wish_tempo[] = {
  250,
  250, 125, 125, 125, 125,
  250, 250, 250,
  250, 125, 125, 125, 125,
  250, 250, 250,
  250, 125, 125, 125, 125,
  250, 250, 125, 125,
  250, 250, 250,
  500
};
// Santa Claus is coming to town

int santa_melody[] = {
  NOTE_G4,
  NOTE_E4, NOTE_F4, NOTE_G4, NOTE_G4, NOTE_G4,
  NOTE_A4, NOTE_B4, NOTE_C5, NOTE_C5, NOTE_C5,
  NOTE_E4, NOTE_F4, NOTE_G4, NOTE_G4, NOTE_G4,
  NOTE_A4, NOTE_G4, NOTE_F4, NOTE_F4,
  NOTE_E4, NOTE_G4, NOTE_C4, NOTE_E4,
  NOTE_D4, NOTE_F4, NOTE_B3,
  NOTE_C4
};

int santa_tempo[] = {
  125,
  125, 125, 250, 250, 250,
  125, 125, 250, 250, 250,
  125, 125, 250, 250, 250,
  125, 125, 250, 500,
  250, 250, 250, 250,
  250, 500, 250,
  1000
};

int avanzamentoMusica = 0;


//GESTIONE WIFI
const char* ssid     = "SSID(nome della tua wi-fi)";
const char* password = "Password wi-fi";


// Server HTTP sulla porta 80
WebServer server(80);

// GET /api/hello
void handleHello() {
  String json = "{\"message\":\"Hello from ESP32\"}";
  server.send(200, "application/json", json);
}

// GET /api/status
void handleStatus() {
  String json = "{";
  json += "\"wifi_ssid\":\"" + String(ssid) + "\",";
  json += "\"ip\":\"" + WiFi.localIP().toString() + "\"";
  json += "}";
  server.send(200, "application/json", json);
}


// POST /api/led
// Corpo (raw) es: "on" o "off"
void handleLed() {
  if (server.method() != HTTP_PUT) {
    server.send(405, "application/json", "{\"error\":\"Method Not Allowed\"}");
    return;
  }

  String body = server.arg("plain"); // corpo grezzo della richiesta
  body.trim();
  SceltaLED = body.toInt();
  String json = "{\"message\":\"Richiesta è andata \"}";
  server.send(200, "application/json", json);
}

void handleBuzzer() {
  if (server.method() != HTTP_PUT) {
    server.send(405, "application/json", "{\"error\":\"Method Not Allowed\"}");
    return;
  }

  String body = server.arg("plain"); // corpo grezzo della richiesta
  body.trim();
  SceltaMusica = body.toInt();
  String json = "{\"message\":\"Hello from ESP32\"}";
  server.send(200, "application/json", json);
}

void handleNotFound() {
  String message = "{";
  message += "\"error\":\"Not Found\",";
  message += "\"path\":\"" + server.uri() + "\"";
  message += "}";
  server.send(404, "application/json", message);
}

void setup() {
 Serial.begin(115200);
  delay(1000);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial.println();
  Serial.println("Connessione al WiFi...");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Connesso!");
  Serial.print("IP ESP32: ");
  Serial.println(WiFi.localIP());

  server.on("/api/hello", HTTP_GET, handleHello);
  server.on("/api/status", HTTP_GET, handleStatus);
  server.on("/esp32/led", HTTP_PUT, handleLed);
  server.on("/esp32/buzzer/canzone", HTTP_PUT, handleBuzzer);

  server.onNotFound(handleNotFound);

  server.begin();
  Serial.println("Server HTTP REST avviato");

  //BUZZER
  pinMode(BUZZER_PIN, OUTPUT);//buzzer

  //LED
  FastLED.addLeds<LED_TYPE, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS);
  FastLED.setBrightness(128);  // Luminosità (0–255)
}

void loop() {
  // put your main code here, to run repeatedly:
  server.handleClient();
  if(SceltaLED == 1 && SceltaMusica < 0){
    animazioneLed();
  }
  
  if(SceltaLED == 0){
    FastLED.clear();     // imposta tutti i LED a 0
    FastLED.show();      // invia i dati
  }


  handlePitch();
}

void handlePitch(){
  float durata;
  int i;

  switch(SceltaMusica){
    case -1:{
      avanzamentoMusica = 0;
      return;
      break;
    }
    case 1:{
        durata=velocitasuono * tempo[avanzamentoMusica];
        tone(BUZZER_PIN,melody[avanzamentoMusica],durata); 
        delay(durata);
        if(SceltaLED == 1){
          animazioneLed();
          }
        if(avanzamentoMusica>=26){
          avanzamentoMusica = 0;
        }
        avanzamentoMusica++;
        
    }
    break;
    case 2:{
        durata=velocitasuono * santa_tempo[avanzamentoMusica];
        tone(BUZZER_PIN,santa_melody[avanzamentoMusica],durata); 
        delay(durata);

        if(SceltaLED == 1){
          animazioneLed();
          }

        if(avanzamentoMusica>=28){
          avanzamentoMusica = 0;
        }
        avanzamentoMusica++;
    }
    break;
    case 3:{
        durata=velocitasuono * wish_tempo[avanzamentoMusica];
        tone(BUZZER_PIN,wish_melody[avanzamentoMusica],durata); 
        delay(durata);
          
        if(SceltaLED == 1){
          animazioneLed();
        }
        if(avanzamentoMusica>=30){
          avanzamentoMusica = 0;
        }
        avanzamentoMusica++;
      
    }
    break;
  }
}

void animazioneLed() {
  for (int i = 0; i < NUM_LEDS; i++) {
    leds[i].fadeToBlackBy(20);
  }

  int p = random(NUM_LEDS);
  CRGB palette[] = {CRGB::Red, CRGB::Green, CRGB::Gold, CRGB::White};
  leds[p] = palette[random(4)];

  FastLED.show();
  delay(40);
}
