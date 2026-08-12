#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

//Definindo as proporções da tela
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

//COnfigura o display
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Nome e senha da rede Wi-Fi criada pelo ESP32
const char* ssid = "esp32";
const char* password = "password";

// LED interno do GPIO 4
const int LED_PIN = 4;

//Pino do Servo
const int SERVO_PIN = 15;

//Pino do Sensor Ultrasonico
const int TRIG = 5;

//Pino do Sensor Ultrasonico
const int ECHO = 18;

// Servidor Web na porta 80
WebServer server(80);

// Servo
Servo servo;

// Estado atual do sensor ultrassônico e da porta
float distanciaAtual = 0.0;
bool portaAberta = false;
unsigned long ultimaLeituraUltrassom = 0;

// Página HTML
String getHTML() {

  String html = R"rawliteral(
<!DOCTYPE html>
<html lang="pt-BR">

<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Controle LED IoT</title>

    <style>
        * {
            box-sizing: border-box;
            margin: 0;
            padding: 0;
        }

        :root {
            --bg: #10131a;
            --card: #1b202b;
            --card-light: #252b36;
            --text: #ffffff;
            --muted: #9299a8;
            --yellow: #ffd84d;
            --yellow-dark: #d4a900;
            --green: #35d07f;
            --red: #ff5252;
        }

        body {
            min-height: 100vh;
            min-height: 100dvh;

            display: flex;
            align-items: center;
            justify-content: center;

            padding: clamp(12px, 4vw, 40px);

            font-family:
                Inter,
                system-ui,
                -apple-system,
                BlinkMacSystemFont,
                "Segoe UI",
                sans-serif;

            background:
                radial-gradient(
                    circle at top,
                    #202634 0%,
                    var(--bg) 55%
                );

            color: var(--text);
        }


        /* ==========================================
           CONTROLE REMOTO
           ========================================== */

        .remote {
            width: 100%;
            max-width: 420px;

            padding: clamp(20px, 6vw, 32px);

            border-radius: clamp(20px, 6vw, 30px);

            background: rgba(27, 32, 43, 0.96);

            box-shadow:
                0 20px 60px rgba(0, 0, 0, 0.45);

            border: 1px solid rgba(255, 255, 255, 0.05);
        }


        /* ==========================================
           CABEÇALHO
           ========================================== */

        .header {
            text-align: center;
            margin-bottom: clamp(20px, 6vw, 30px);
        }

        .header h1 {
            font-size: clamp(22px, 6vw, 30px);
            line-height: 1.2;
            margin-bottom: 8px;
        }

        .header p {
            color: var(--muted);
            font-size: clamp(12px, 3.5vw, 14px);
        }


        /* ==========================================
           LED / CARINHA
           ========================================== */

        .led-container {
            display: flex;
            flex-direction: column;
            align-items: center;

            margin: clamp(20px, 7vw, 32px) 0;
        }

        .led {
            width: clamp(100px, 28vw, 130px);
            aspect-ratio: 1;

            display: flex;
            align-items: center;
            justify-content: center;

            border-radius: 50%;

            background: #303744;

            border:
                clamp(5px, 2vw, 8px)
                solid var(--card-light);

            box-shadow:
                inset 0 0 20px rgba(0, 0, 0, .5);

            transition:
                background .3s ease,
                box-shadow .3s ease,
                transform .2s ease;
        }


        /* LED LIGADO */

        .led.on {
            background: var(--yellow);

            box-shadow:
                0 0 20px var(--yellow),
                0 0 45px rgba(255, 216, 77, .65),
                0 0 80px rgba(255, 216, 77, .25);

            transform: scale(1.04);
        }


        /* ==========================================
           CARINHA
           ========================================== */

        .face {
            font-size: clamp(34px, 10vw, 52px);

            font-weight: 800;

            line-height: 1;

            color: #252525;

            user-select: none;

            transition:
                transform .25s ease,
                opacity .25s ease;
        }


        /* Carinha ligada */

        .face.happy {
            transform: scale(1.05);
        }


        /* Carinha desligada */

        .face.sad {
            transform: scale(1);
        }


        /* ==========================================
           STATUS
           ========================================== */

        .status {
            margin-top: 18px;

            text-align: center;

            font-size: clamp(15px, 4vw, 19px);

            font-weight: 700;

            letter-spacing: .5px;
        }

        .status.on {
            color: var(--yellow);
        }

        .status.off {
            color: var(--muted);
        }


        /* ==========================================
           BOTÕES
           ========================================== */

        .buttons {
            display: grid;

            grid-template-columns:
                repeat(2, minmax(0, 1fr));

            gap: clamp(10px, 3vw, 16px);
        }

        button {
            min-height: 58px;

            border: none;

            padding:
                clamp(14px, 4vw, 18px)
                clamp(10px, 3vw, 18px);

            border-radius: 16px;

            color: #fff;

            font-size: clamp(14px, 4vw, 17px);

            font-weight: 700;

            cursor: pointer;

            touch-action: manipulation;

            transition:
                transform .15s ease,
                opacity .15s ease,
                filter .15s ease;
        }

        button:hover {
            filter: brightness(1.08);
            transform: translateY(-2px);
        }

        button:active {
            transform: scale(.96);
        }

        button:disabled {
            opacity: .45;
            cursor: not-allowed;
        }

        .btn-on {
            background: var(--yellow-dark);
        }

        .btn-off {
            background: #3b4351;
        }


        /* ==========================================
           DISTÂNCIA / PORTA
           ========================================== */

        .sensor-info {
            display: grid;
            grid-template-columns: repeat(2, minmax(0, 1fr));
            gap: 12px;
            margin-top: 22px;
        }

        .sensor-card {
            padding: 16px 12px;
            border-radius: 16px;
            background: var(--card-light);
            text-align: center;
            border: 1px solid rgba(255, 255, 255, 0.05);
        }

        .sensor-label {
            color: var(--muted);
            font-size: 12px;
            margin-bottom: 6px;
        }

        .sensor-value {
            font-size: clamp(18px, 5vw, 24px);
            font-weight: 800;
        }

        .sensor-value.open {
            color: var(--green);
        }

        .sensor-value.closed {
            color: var(--red);
        }

        /* ==========================================
           CONEXÃO
           ========================================== */

        .connection {
            display: flex;

            align-items: center;
            justify-content: center;

            gap: 8px;

            margin-top: 24px;

            text-align: center;

            color: var(--muted);

            font-size: clamp(11px, 3.5vw, 14px);
        }

        .dot {
            width: 9px;
            height: 9px;

            flex-shrink: 0;

            border-radius: 50%;

            background: #777;
        }

        .dot.connected {
            background: var(--green);

            box-shadow:
                0 0 8px var(--green);
        }

        .dot.error {
            background: var(--red);

            box-shadow:
                0 0 8px var(--red);
        }


        /* ==========================================
           MENSAGEM
           ========================================== */

        .message {
            min-height: 20px;

            margin-top: 14px;

            text-align: center;

            font-size: clamp(11px, 3.5vw, 13px);

            color: #ff8d8d;

            line-height: 1.4;
        }


        /* ==========================================
           CELULAR PEQUENO
           ========================================== */

        @media (max-width: 360px) {

            body {
                padding: 10px;
            }

            .remote {
                padding: 18px;
                border-radius: 20px;
            }

            .buttons {
                grid-template-columns: 1fr;
            }

            button {
                min-height: 54px;
            }
        }


        /* ==========================================
           CELULAR NA HORIZONTAL
           ========================================== */

        @media (max-height: 520px) and (orientation: landscape) {

            body {
                align-items: flex-start;
                overflow-y: auto;
            }

            .remote {
                max-width: 600px;
                margin: 15px auto;
            }

            .header {
                margin-bottom: 12px;
            }

            .led-container {
                margin: 15px 0;
            }

            .led {
                width: 70px;
            }

            .face {
                font-size: 28px;
            }

            .status {
                margin-top: 10px;
            }

            .connection {
                margin-top: 15px;
            }
        }


        /* ==========================================
           TABLET
           ========================================== */

        @media (min-width: 600px) {

            .remote {
                max-width: 450px;
            }

            button {
                min-height: 64px;
            }
        }


        /* ==========================================
           DESKTOP
           ========================================== */

        @media (min-width: 1024px) {

            .remote {
                max-width: 460px;
            }

            button {
                min-height: 66px;
            }

            .led:hover {
                transform: scale(1.03);
            }
        }


        /* ==========================================
           ACESSIBILIDADE
           ========================================== */

        @media (prefers-reduced-motion: reduce) {

            *,
            *::before,
            *::after {
                transition: none !important;
                animation: none !important;
            }
        }


        /* ==========================================
           TELAS MUITO ALTAS
           ========================================== */

        @media (min-height: 800px) {

            .remote {
                padding-top: 35px;
                padding-bottom: 35px;
            }
        }
    </style>
</head>

<body>

    <main class="remote">

        <header class="header">

            <h1>Controle LED</h1>

            <p>
                ESP32 • IoT • REST API
            </p>

        </header>


        <section class="led-container">

            <!-- Indicador visual do LED -->

            <div id="led" class="led">

                <!-- Carinha -->

                <div id="face" class="face sad">
                    :(
                </div>

            </div>


            <div id="status" class="status off">
                LED DESLIGADO
            </div>

        </section>


        <!-- Informações do sensor e da porta -->
        <section class="sensor-info">

            <div class="sensor-card">
                <div class="sensor-label">
                    DISTÂNCIA
                </div>

                <div id="distance" class="sensor-value">
                    -- cm
                </div>
            </div>

            <div class="sensor-card">
                <div class="sensor-label">
                    PORTA
                </div>

                <div id="doorStatus" class="sensor-value closed">
                    FECHADA
                </div>
            </div>

        </section>


        <section class="buttons">

            <button
                id="btnOn"
                class="btn-on"
                onclick="setLed(true)">

                LIGAR

            </button>


            <button
                id="btnOff"
                class="btn-off"
                onclick="setLed(false)">

                DESLIGAR

            </button>

        </section>


        <div class="connection">

            <span
                id="connectionDot"
                class="dot">
            </span>

            <span id="connectionText">
                Verificando ESP32...
            </span>

        </div>


        <div
            id="message"
            class="message">
        </div>

    </main>


    <script>

        /*
         * ==========================================
         * CONFIGURAÇÃO
         * ==========================================
         */

        const ESP32_URL =
            "http://192.168.4.1";


        /*
         * ==========================================
         * ELEMENTOS DA INTERFACE
         * ==========================================
         */

        const led =
            document.getElementById("led");

        const face =
            document.getElementById("face");

        const status =
            document.getElementById("status");

        const btnOn =
            document.getElementById("btnOn");

        const btnOff =
            document.getElementById("btnOff");

        const connectionDot =
            document.getElementById("connectionDot");

        const connectionText =
            document.getElementById("connectionText");

        const message =
            document.getElementById("message");

        const distance =
            document.getElementById("distance");

        const doorStatus =
            document.getElementById("doorStatus");


        /*
         * ==========================================
         * ATUALIZA A INTERFACE
         * ==========================================
         */

        function updateInterface(data) {

            // LED
            if (data.led) {

                led.classList.add("on");

                face.textContent = ":D";

                face.classList.remove("sad");
                face.classList.add("happy");

                status.textContent =
                    "LED LIGADO";

                status.className =
                    "status on";

            } else {

                led.classList.remove("on");

                face.textContent = ":(";

                face.classList.remove("happy");
                face.classList.add("sad");

                status.textContent =
                    "LED DESLIGADO";

                status.className =
                    "status off";
            }


            // Distância
            if (typeof data.distance === "number") {

                distance.textContent =
                    data.distance.toFixed(1) + " cm";
            }


            // Estado da porta
            if (data.doorOpen) {

                doorStatus.textContent = "ABERTA";
                doorStatus.className =
                    "sensor-value open";

            } else {

                doorStatus.textContent = "FECHADA";
                doorStatus.className =
                    "sensor-value closed";
            }
        }


        /*
         * ==========================================
         * BLOQUEIA OS BOTÕES DURANTE A REQUISIÇÃO
         * ==========================================
         */

        function setLoading(loading) {

            btnOn.disabled = loading;
            btnOff.disabled = loading;
        }


        /*
         * ==========================================
         * STATUS DA CONEXÃO
         * ==========================================
         */

        function showConnection(connected) {

            if (connected) {

                connectionDot.className =
                    "dot connected";

                connectionText.textContent =
                    "ESP32 conectado";

            } else {

                connectionDot.className =
                    "dot error";

                connectionText.textContent =
                    "ESP32 offline";
            }
        }


        /*
         * ==========================================
         * LIGA / DESLIGA O LED
         * ==========================================
         */

        async function setLed(state) {

            setLoading(true);

            message.textContent = "";


            try {

                /*
                 * Define o endpoint
                 */

                const endpoint =
                    state
                        ? "/led/on"
                        : "/led/off";


                /*
                 * Envia a requisição para o ESP32
                 */

                const response =
                    await fetch(
                        ESP32_URL + endpoint,
                        {
                            method: "POST"
                        }
                    );


                /*
                 * Verifica se o ESP32 respondeu
                 */

                if (!response.ok) {

                    throw new Error(
                        "ESP32 retornou erro HTTP " +
                        response.status
                    );
                }


                /*
                 * Atualiza a interface
                 */

                // Atualiza o estado completo (LED + distância + porta)
                await checkESP32();

                showConnection(true);

            } catch (error) {

                console.error(error);

                showConnection(false);

                message.textContent =
                    "Não foi possível comunicar com o ESP32.";

            } finally {

                setLoading(false);
            }
        }


        /*
         * ==========================================
         * CONSULTA O ESP32
         * ==========================================
         */

        async function checkESP32() {

            try {

                const response =
                    await fetch(
                        ESP32_URL + "/status"
                    );


                if (!response.ok) {

                    throw new Error(
                        "ESP32 offline"
                    );
                }


                /*
                 * Converte a resposta para JSON
                 */

                const data =
                    await response.json();


                /*
                 * Atualiza a interface
                 * de acordo com o estado real
                 * informado pelo ESP32.
                 */

                updateInterface({
                    led: Boolean(data.led),
                    distance: Number(data.distance),
                    doorOpen: Boolean(data.doorOpen)
                });

                showConnection(true);

            } catch (error) {

                console.error(error);

                showConnection(false);
            }
        }


        /*
         * ==========================================
         * INICIALIZAÇÃO
         * ==========================================
         */

        // Consulta o estado imediatamente
        checkESP32();


        // Atualiza o estado a cada 5 segundos
        setInterval(
            checkESP32,
            5000
        );

    </script>

</body>

</html>
)rawliteral";

  return html;
}

void setup() {

    if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println("SSD1306 falhou");
        for(;;);
    }
    delay(2000);

    display.setTextSize(1);
    display.setTextColor(WHITE);

    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);

    pinMode(TRIG, OUTPUT);
    pinMode(ECHO, INPUT);

    servo.attach (SERVO_PIN);
    servo.write(0);

    Serial.begin(115200);

    Serial.println();
    Serial.println("------------------------");
    Serial.println("Criando Access Point...");
    Serial.println();

    // Cria a rede Wi-Fi
    WiFi.softAP(ssid, password);

    Serial.println("Wi-Fi criado com sucesso!");
    Serial.print("SSID: ");
    Serial.println(ssid);

    Serial.print("Senha: ");
    Serial.println(password);

    Serial.print("IP do ESP32: ");
    Serial.println(WiFi.softAPIP());

    // Página principal
    server.on("/", []() {
        server.send(200, "text/html", getHTML());
    });

    // Liga LED
    server.on("/led/on", []() {
        digitalWrite(LED_PIN, HIGH);

        Serial.println("LED LIGADO");

        server.send(200, "text/plain", "LED ON");
    });

    // Desliga LED
    server.on("/led/off", []() {
        digitalWrite(LED_PIN, LOW);

        Serial.println("LED DESLIGADO");

        server.send(200, "text/plain", "LED OFF");
    });

    server.on("/status", []() {

        bool estadoLed = digitalRead(LED_PIN);

        String json = "{\"led\":";
        json += estadoLed ? "true" : "false";

        json += ",\"distance\":";
        json += String(distanciaAtual, 1);

        json += ",\"doorOpen\":";
        json += portaAberta ? "true" : "false";

        json += "}";

        server.send(
            200,
            "application/json",
            json
        );
    });

    server.begin();

    Serial.println();
    Serial.println("Servidor iniciado.");
    Serial.println("Abra o navegador em:");
    Serial.println("http://192.168.4.1");
}

void ultrasom() {
    // Faz uma nova leitura a cada 250 ms.
    // Isso evita bloquear o servidor web por 1 segundo.
    if (millis() - ultimaLeituraUltrassom < 250) {
        return;
    }

    ultimaLeituraUltrassom = millis();

    digitalWrite(TRIG, LOW);
    delayMicroseconds(2);

    digitalWrite(TRIG, HIGH);
    delayMicroseconds(10);

    digitalWrite(TRIG, LOW);

    // Timeout de 30 ms para evitar travamento se não houver eco.
    long duracao = pulseIn(ECHO, HIGH, 30000);

    if (duracao == 0) {
        Serial.println("Sem leitura do sensor ultrassônico");
        return;
    }

    distanciaAtual = duracao * 0.01723;

    // Mantém a mesma regra do código original:
    // <= 15 cm = aberto
    // > 15 cm  = fechado
    if (distanciaAtual <= 15.0) {

        portaAberta = true;
        servo.write(90);

    } else {

        portaAberta = false;
        servo.write(0);
    }

    Serial.print("Distância: ");
    Serial.print(distanciaAtual, 1);
    Serial.print(" cm | Porta: ");
    Serial.println(portaAberta ? "ABERTA" : "FECHADA");


    // Atualiza o OLED
    display.clearDisplay();
    display.setCursor(0, 10);

    display.print("Dist: ");
    display.print(distanciaAtual, 1);
    display.println(" cm");

    display.print("Porta: ");
    display.println(portaAberta ? "ABERTA" : "FECHADA");

    display.display();
}

void loop() {
    ultrasom();
    server.handleClient();
}
