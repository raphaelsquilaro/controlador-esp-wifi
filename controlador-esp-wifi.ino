#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>


// ======================================================
// CONFIGURAÇÃO DA REDE WI-FI
// ======================================================

const char* ssid = "esp32";
const char* password = "password";

WebServer server(80);


// ======================================================
// CONFIGURAÇÃO DOS COMPONENTES
// ======================================================

#define TRIG_PIN 12
#define ECHO_PIN 14

#define SERVO_PIN 23
#define LED_PIN 5

#define SOUND_SPEED 0.034


// ======================================================
// CONFIGURAÇÃO DO DISPLAY OLED
// ======================================================

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);


// ======================================================
// SERVO
// ======================================================

Servo myservo;


// ======================================================
// VARIÁVEIS
// ======================================================

int distancia = 0;

int anguloServo = 0;

bool ledLigado = false;


// ======================================================
// PÁGINA WEB
// ======================================================

String getHTML() {

  String html = R"rawliteral(

<!DOCTYPE html>

<html lang="pt-BR">

<head>

<meta charset="UTF-8">

<meta name="viewport"
content="width=device-width, initial-scale=1.0">

<title>ESP32 - Automação</title>


<style>

/* ============================= */
/* CONFIGURAÇÃO GERAL */
/* ============================= */

body {

    margin: 0;

    font-family: Arial, sans-serif;

    background: #101418;

    color: white;

    text-align: center;

}


/* ============================= */
/* CABEÇALHO */
/* ============================= */

header {

    background: #181e24;

    padding: 20px;

    box-shadow: 0 2px 10px #000;

}

h1 {

    margin: 0;

    font-size: 28px;

}

.subtitulo {

    color: #9aa4ad;

    margin-top: 8px;

}


/* ============================= */
/* CONTAINER */
/* ============================= */

.container {

    max-width: 600px;

    margin: auto;

    padding: 20px;

}


/* ============================= */
/* CARDS */
/* ============================= */

.card {

    background: #1b2229;

    border-radius: 15px;

    padding: 25px;

    margin-bottom: 20px;

    box-shadow: 0 5px 15px #000;

}

.card h2 {

    margin-top: 0;

}


/* ============================= */
/* DISTÂNCIA */
/* ============================= */

.distancia {

    font-size: 48px;

    font-weight: bold;

    color: #00bfff;

    margin: 15px;

}

.unidade {

    color: #9aa4ad;

    font-size: 18px;

}


/* ============================= */
/* STATUS */
/* ============================= */

.status {

    font-size: 22px;

    font-weight: bold;

    margin: 15px;

}


/* ============================= */
/* BOTÕES */
/* ============================= */

button {

    border: none;

    border-radius: 12px;

    padding: 18px 25px;

    margin: 8px;

    font-size: 18px;

    font-weight: bold;

    color: white;

    cursor: pointer;

    min-width: 180px;

    transition: 0.2s;

}

button:hover {

    transform: scale(1.05);

    opacity: 0.85;

}


/* BOTÃO LED LIGAR */

.ligar {

    background: #16a34a;

}


/* BOTÃO LED DESLIGAR */

.desligar {

    background: #dc2626;

}


/* BOTÃO SERVO ABRIR */

.abrir {

    background: #2563eb;

}


/* BOTÃO SERVO FECHAR */

.fechar {

    background: #9333ea;

}


/* ============================= */
/* ÍCONES */
/* ============================= */

.icone {

    font-size: 25px;

    margin-right: 8px;

}


/* ============================= */
/* RODAPÉ */
/* ============================= */

footer {

    color: #68737d;

    font-size: 14px;

    margin-top: 20px;

}

</style>

</head>


<body>


<header>

<h1>🤖 ESP32 - Automação</h1>

<div class="subtitulo">
Controle de LED e Microservo
</div>

</header>


<div class="container">


<!-- ================================== -->
<!-- DISTÂNCIA -->
<!-- ================================== -->

<div class="card">

<h2>📏 Distância</h2>

<div class="distancia">

<span id="distancia">0</span>

</div>

<div class="unidade">
centímetros
</div>

</div>


<!-- ================================== -->
<!-- LED -->
<!-- ================================== -->

<div class="card">

<h2>💡 Controle do LED</h2>

<div class="status">

<span id="statusLED">
DESLIGADO
</span>

</div>


<button
class="ligar"
onclick="ligarLED()">

<span class="icone">💡</span>

LIGAR

</button>


<button
class="desligar"
onclick="desligarLED()">

<span class="icone">🔴</span>

DESLIGAR

</button>

</div>


<!-- ================================== -->
<!-- SERVO -->
<!-- ================================== -->

<div class="card">

<h2>🚪 Controle do Microservo</h2>

<div class="status">

<span id="statusServo">
FECHADO
</span>

</div>


<button
class="abrir"
onclick="abrirServo()">

<span class="icone">🔓</span>

SUBIR

</button>


<button
class="fechar"
onclick="fecharServo()">

<span class="icone">🔒</span>

DESCER

</button>

</div>


<footer>

ESP32 • Wi-Fi • HC-SR04 • Servo • LED

</footer>


</div>


<script>


// ==========================================
// LIGAR LED
// ==========================================

function ligarLED() {

    fetch('/led/on')

    .then(() => {

        document.getElementById(
            "statusLED"
        ).innerHTML = "LIGADO 🟢";

    });

}


// ==========================================
// DESLIGAR LED
// ==========================================

function desligarLED() {

    fetch('/led/off')

    .then(() => {

        document.getElementById(
            "statusLED"
        ).innerHTML = "DESLIGADO 🔴";

    });

}


// ==========================================
// ABRIR SERVO
// ==========================================

function abrirServo() {

    fetch('/servo/open')

    .then(() => {

        document.getElementById(
            "statusServo"
        ).innerHTML = "ABERTO 🔓";

    });

}


// ==========================================
// FECHAR SERVO
// ==========================================

function fecharServo() {

    fetch('/servo/close')

    .then(() => {

        document.getElementById(
            "statusServo"
        ).innerHTML = "FECHADO 🔒";

    });

}


// ==========================================
// ATUALIZAR DISTÂNCIA
// ==========================================

function atualizarDistancia() {

    fetch('/distance')

    .then(response => response.text())

    .then(data => {

        document.getElementById(
            "distancia"
        ).innerHTML = data;

    });

}


// Atualiza a distância a cada 1 segundo

setInterval(
    atualizarDistancia,
    1000
);


// Primeira leitura

atualizarDistancia();


</script>


</body>

</html>

)rawliteral";


  return html;

}


// ======================================================
// MEDIR DISTÂNCIA
// ======================================================

int medirDistancia() {

  digitalWrite(TRIG_PIN, LOW);

  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);

  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);


  long duration = pulseIn(
    ECHO_PIN,
    HIGH,
    30000
  );


  if (duration == 0) {

    return 0;

  }


  int distance =
    duration * SOUND_SPEED / 2;


  return distance;

}


// ======================================================
// ATUALIZAR OLED
// ======================================================

void atualizarOLED() {

  display.clearDisplay();

  display.setTextSize(1);

  display.setTextColor(WHITE);

  display.setCursor(0, 0);

  display.println("ESP32 AUTOMACAO");

  display.println("----------------");


  display.setTextSize(2);

  display.setCursor(0, 20);

  display.print(distancia);

  display.println(" cm");


  display.setTextSize(1);

  display.setCursor(0, 50);

  display.print("Servo: ");

  if (anguloServo == 90) {

    display.print("ABERTO");

  } else {

    display.print("FECHADO");

  }


  display.display();

}


// ======================================================
// SETUP
// ======================================================

void setup() {

  Serial.begin(115200);


  // --------------------------------------
  // PINOS
  // --------------------------------------

  pinMode(TRIG_PIN, OUTPUT);

  pinMode(ECHO_PIN, INPUT);

  pinMode(LED_PIN, OUTPUT);


  digitalWrite(LED_PIN, LOW);


  // --------------------------------------
  // SERVO
  // --------------------------------------

  myservo.attach(SERVO_PIN);

  myservo.write(0);

  anguloServo = 0;


  // --------------------------------------
  // OLED
  // --------------------------------------

  if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        0x3C)) {

    Serial.println(
      "Erro ao iniciar OLED"
    );

    while (true);

  }


  atualizarOLED();


  // --------------------------------------
  // WI-FI ACCESS POINT
  // --------------------------------------

  Serial.println();

  Serial.println(
    "-----------------------------"
  );

  Serial.println(
    "CRIANDO REDE WI-FI"
  );

  Serial.println(
    "-----------------------------"
  );


  WiFi.softAP(
    ssid,
    password
  );


  Serial.println();

  Serial.println(
    "Wi-Fi criado com sucesso!"
  );


  Serial.print(
    "SSID: "
  );

  Serial.println(
    ssid
  );


  Serial.print(
    "Senha: "
  );

  Serial.println(
    password
  );


  Serial.print(
    "IP do ESP32: "
  );

  Serial.println(
    WiFi.softAPIP()
  );


  // ==================================================
  // ROTA PRINCIPAL
  // ==================================================

  server.on("/", []() {

    server.send(
      200,
      "text/html",
      getHTML()
    );

  });


  // ==================================================
  // LIGAR LED
  // ==================================================

  server.on("/led/on", []() {

    digitalWrite(
      LED_PIN,
      HIGH
    );

    ledLigado = true;


    Serial.println(
      "LED LIGADO"
    );


    server.send(
      200,
      "text/plain",
      "LED LIGADO"
    );

  });


  // ==================================================
  // DESLIGAR LED
  // ==================================================

  server.on("/led/off", []() {

    digitalWrite(
      LED_PIN,
      LOW
    );

    ledLigado = false;


    Serial.println(
      "LED DESLIGADO"
    );


    server.send(
      200,
      "text/plain",
      "LED DESLIGADO"
    );

  });


  // ==================================================
  // ABRIR SERVO - 90 GRAUS
  // ==================================================

  server.on("/servo/open", []() {

    myservo.write(90);

    anguloServo = 90;


    Serial.println(
      "SERVO: ABERTO - 90 graus"
    );


    atualizarOLED();


    server.send(
      200,
      "text/plain",
      "SERVO ABERTO"
    );

  });


  // ==================================================
  // FECHAR SERVO - 0 GRAUS
  // ==================================================

  server.on("/servo/close", []() {

    myservo.write(0);

    anguloServo = 0;


    Serial.println(
      "SERVO: FECHADO - 0 graus"
    );


    atualizarOLED();


    server.send(
      200,
      "text/plain",
      "SERVO FECHADO"
    );

  });


  // ==================================================
  // DISTÂNCIA
  // ==================================================

  server.on("/distance", []() {

    distancia = medirDistancia();


    Serial.print(
      "Distancia: "
    );

    Serial.print(
      distancia
    );

    Serial.println(
      " cm"
    );


    server.send(
      200,
      "text/plain",
      String(distancia)
    );

  });


  // ==================================================
  // INICIA SERVIDOR
  // ==================================================

  server.begin();


  Serial.println();

  Serial.println(
    "Servidor Web iniciado!"
  );

  Serial.println();

  Serial.println(
    "Conecte-se a:"
  );

  Serial.println(
    "SSID: esp32"
  );

  Serial.println(
    "Senha: password"
  );

  Serial.println();

  Serial.println(
    "Depois abra:"
  );

  Serial.println(
    "http://192.168.4.1"
  );

}


// ======================================================
// LOOP
// ======================================================

void loop() {

  // Mantém o servidor Web funcionando

  server.handleClient();


  // Mede a distância

  distancia = medirDistancia();


  // Atualiza OLED

  atualizarOLED();


  delay(500);

}
