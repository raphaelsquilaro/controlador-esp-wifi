\
# Controle LED IoT com ESP32

Projeto de um controle remoto web responsivo para ligar e desligar um LED conectado a um **ESP32**. O ESP32 cria uma rede Wi-Fi própria em modo **Access Point**, hospeda a interface HTML e disponibiliza uma pequena API HTTP para controle e consulta do estado do LED.

> **Status do projeto:** protótipo funcional de controle local via Wi-Fi.

## 1. Visão geral

A aplicação combina três camadas:

- **C++ / Arduino:** executado no ESP32, responsável pelo Wi-Fi, servidor HTTP e GPIO.
- **HTML + CSS:** interface visual do controle remoto.
- **JavaScript:** comunicação HTTP com o ESP32 e atualização da interface.

Fluxo:

```text
Celular / Computador
        │
        │ Wi-Fi
        ▼
   ESP32 Access Point
      192.168.4.1
        │
        ├── GET  /
        ├── POST /led/on
        ├── POST /led/off
        └── GET  /status
        │
        ▼
      GPIO 4
        │
        ▼
       LED
```

O código original define a rede `esp32`, a senha `password` e o GPIO 4 para o LED. fileciteturn2file0L4-L12

---

## 2. Funcionalidades

- Criação de uma rede Wi-Fi diretamente pelo ESP32.
- Interface web responsiva.
- Botão para ligar o LED.
- Botão para desligar o LED.
- Consulta do estado atual do LED.
- Indicador visual de conexão.
- Atualização automática do estado a cada 5 segundos.
- API HTTP local.
- Interface com suporte a celular, tablet e desktop.
- Tratamento básico de erro de comunicação.
- Feedback visual do estado do LED.

---

## 3. Requisitos

### Hardware

- ESP32 compatível com Arduino.
- LED no GPIO 4, caso essa seja a ligação utilizada.
- Resistor apropriado se estiver usando LED externo.
- Cabo USB para programação.

### Software

- Arduino IDE.
- Pacote/board ESP32 instalado na Arduino IDE.
- Cabo USB de dados.
- Navegador moderno em um celular ou computador.

O sketch utiliza as bibliotecas `WiFi.h` e `WebServer.h`. fileciteturn2file0L1-L2

---

## 4. Arquitetura de comunicação

O projeto utiliza o ESP32 como **Access Point**.

Isso significa que o ESP32 não depende de um roteador para este protótipo. Ele cria sua própria rede Wi-Fi com:

```text
SSID: esp32
Senha: password
```

A rede é criada por:

```cpp
WiFi.softAP(ssid, password);
```

O código também imprime no Serial Monitor o endereço IP fornecido pelo Access Point. fileciteturn2file0L659-L670

Por padrão, o projeto espera que a interface seja acessada em:

```text
http://192.168.4.1
```

---

## 5. Endpoints da API

| Método | Endpoint | Função |
|---|---|---|
| GET | `/` | Retorna a interface web |
| POST | `/led/on` | Liga o LED |
| POST | `/led/off` | Desliga o LED |
| GET | `/status` | Retorna o estado do LED |

As rotas estão registradas no `setup()`. fileciteturn2file0L672-L707

### Exemplo de resposta `/status`

Quando ligado:

```json
{
  "led": true
}
```

Quando desligado:

```json
{
  "led": false
}
```

---

## 6. Como instalar

### Passo 1 — Instalar a Arduino IDE

Instale a Arduino IDE no computador.

### Passo 2 — Instalar suporte ao ESP32

Na Arduino IDE, adicione o pacote de placas ESP32 e depois selecione o modelo correspondente à sua placa.

### Passo 3 — Conectar o ESP32

Conecte o ESP32 ao computador utilizando um cabo USB de dados.

### Passo 4 — Selecionar a placa

Na Arduino IDE:

```text
Tools
→ Board
→ ESP32
→ modelo da sua placa
```

O nome exato varia conforme o modelo do ESP32.

### Passo 5 — Selecionar a porta

Selecione a porta serial correspondente ao ESP32.

### Passo 6 — Colar o código

Abra o arquivo `.cpp` deste projeto e copie o conteúdo para um sketch da Arduino IDE.

### Passo 7 — Compilar

Clique em **Verify/Compile**.

### Passo 8 — Gravar

Clique em **Upload**.

Se a placa exigir, pressione o botão **BOOT** durante o início do processo de gravação.

### Passo 9 — Abrir o Serial Monitor

Configure:

```text
Baud rate: 115200
```

O programa informa que está criando o Access Point e depois mostra o IP do ESP32. fileciteturn2file0L652-L670

### Passo 10 — Conectar ao Wi-Fi

No celular ou computador:

```text
Wi-Fi → esp32
Senha → password
```

### Passo 11 — Abrir a interface

No navegador:

```text
http://192.168.4.1
```

O próprio programa informa esse endereço no Serial Monitor. fileciteturn2file0L709-L714

---

# 7. Explicação do código C++

## 7.1 Bibliotecas

```cpp
#include <WiFi.h>
```

Importa a biblioteca responsável pelas funções de Wi-Fi do ESP32.

```cpp
#include <WebServer.h>
```

Importa a implementação do servidor HTTP utilizado pelo projeto.

Essas são as duas dependências principais declaradas pelo código. fileciteturn2file0L1-L2

---

## 7.2 Configuração do Wi-Fi

```cpp
const char* ssid = "esp32";
```

Cria uma constante contendo o nome da rede Wi-Fi que será criada pelo ESP32.

```cpp
const char* password = "password";
```

Define a senha utilizada para acessar essa rede.

Essas informações aparecem nas linhas de configuração do projeto. fileciteturn2file0L4-L6

> **Segurança:** para um projeto real, troque a senha padrão por uma senha forte.

---

## 7.3 Definição do GPIO

```cpp
const int LED_PIN = 4;
```

Define que o programa utilizará o GPIO 4 para controlar o LED.

O arquivo identifica esse GPIO como o pino do LED. fileciteturn2file0L8-L9

> Se o seu LED estiver em outro GPIO, altere esse valor e confirme o esquema elétrico da sua placa.

---

## 7.4 Criação do servidor

```cpp
WebServer server(80);
```

Cria um servidor HTTP utilizando a porta 80, que é a porta HTTP padrão.

O objeto `server` será utilizado posteriormente para registrar as rotas e atender as requisições. fileciteturn2file0L11-L12

---

# 8. Interface HTML

A função:

```cpp
String getHTML()
```

é responsável por montar e devolver a página web. fileciteturn2file0L14-L17

O uso de:

```cpp
R"rawliteral(
```

permite armazenar um bloco grande de texto dentro de uma `String` sem precisar escapar continuamente aspas e outros caracteres.

A página contém:

- HTML;
- CSS;
- JavaScript.

---

## 8.1 Meta viewport

```html
<meta name="viewport"
      content="width=device-width, initial-scale=1.0">
```

Faz a página se adaptar corretamente à largura da tela em dispositivos móveis. fileciteturn2file0L21-L24

---

# 9. Responsividade do CSS

O projeto utiliza `clamp()` para ajustar tamanhos dinamicamente.

Exemplo:

```css
font-size: clamp(22px, 6vw, 30px);
```

Isso permite que o tamanho da fonte varie conforme a tela, respeitando um mínimo e um máximo.

Também existem media queries para:

- telas pequenas;
- celular em orientação horizontal;
- tablets;
- desktop;
- preferência por redução de movimento. fileciteturn2file0L311-L437

---

# 10. Interface do LED

O elemento:

```html
<div id="led" class="led"></div>
```

representa visualmente o LED.

Quando o JavaScript adiciona:

```javascript
led.classList.add("on");
```

a classe `.led.on` aplica brilho e alteração visual ao indicador. fileciteturn2file0L127-L155

---

# 11. Botões

O botão de ligar executa:

```html
onclick="setLed(true)"
```

O botão de desligar executa:

```html
onclick="setLed(false)"
```

Assim, o JavaScript recebe `true` ou `false` para determinar qual endpoint deve chamar. fileciteturn2file0L460-L468

---

# 12. Comunicação JavaScript → ESP32

A URL base é:

```javascript
const ESP32_URL = "http://192.168.4.1";
```

Esse endereço corresponde ao Access Point utilizado pelo projeto. fileciteturn2file0L481-L490

A função:

```javascript
async function setLed(state)
```

é responsável por enviar o comando ao ESP32.

Quando `state` é `true`:

```javascript
const endpoint = "/led/on";
```

Quando `state` é `false`:

```javascript
const endpoint = "/led/off";
```

Depois, o código executa:

```javascript
fetch(ESP32_URL + endpoint, {
    method: "POST"
});
```

Isso envia uma requisição HTTP POST para o ESP32. fileciteturn2file0L552-L570

---

# 13. Atualização visual

Depois de uma resposta HTTP válida:

```javascript
updateInterface(state);
showConnection(true);
```

A primeira função atualiza o indicador do LED.

A segunda informa visualmente que o ESP32 está conectado. fileciteturn2file0L577-L578

---

# 14. Consulta do estado

A função:

```javascript
async function checkESP32()
```

faz:

```javascript
fetch(ESP32_URL + "/status")
```

O ESP32 responde com JSON.

O JavaScript então executa:

```javascript
const data = await response.json();
```

e usa:

```javascript
updateInterface(Boolean(data.led));
```

para atualizar a interface. fileciteturn2file0L596-L620

---

# 15. Atualização automática

Ao carregar a página:

```javascript
checkESP32();
```

consulta imediatamente o estado.

Depois:

```javascript
setInterval(checkESP32, 5000);
```

repete a consulta a cada 5 segundos. fileciteturn2file0L631-L635

---

# 16. `setup()`

O `setup()` é executado uma vez quando o ESP32 inicia.

## Configuração do GPIO

```cpp
pinMode(LED_PIN, OUTPUT);
```

Configura o pino do LED como saída.

```cpp
digitalWrite(LED_PIN, LOW);
```

Inicialmente deixa o LED desligado. fileciteturn2file0L647-L650

## Serial

```cpp
Serial.begin(115200);
```

Inicia a comunicação serial em 115200 baud para mensagens de diagnóstico. fileciteturn2file0L652-L654

## Access Point

```cpp
WiFi.softAP(ssid, password);
```

Faz o ESP32 criar sua própria rede Wi-Fi. fileciteturn2file0L659-L670

---

# 17. Rota principal

```cpp
server.on("/", []() {
    server.send(200, "text/html", getHTML());
});
```

Quando o navegador solicita `/`, o ESP32 envia:

1. código HTTP `200`;
2. tipo `text/html`;
3. conteúdo retornado por `getHTML()`.

Assim, a interface web é entregue diretamente pelo ESP32. fileciteturn2file0L672-L675

---

# 18. Rota para ligar

```cpp
server.on("/led/on", []() {
```

Registra o endpoint `/led/on`.

Depois:

```cpp
digitalWrite(LED_PIN, HIGH);
```

coloca o GPIO em nível alto.

Em seguida:

```cpp
server.send(200, "text/plain", "LED ON");
```

retorna uma resposta HTTP de sucesso para o navegador. fileciteturn2file0L677-L684

---

# 19. Rota para desligar

```cpp
server.on("/led/off", []() {
```

Registra o endpoint de desligamento.

```cpp
digitalWrite(LED_PIN, LOW);
```

coloca o GPIO em nível baixo.

Depois:

```cpp
server.send(200, "text/plain", "LED OFF");
```

confirma a operação para o cliente. fileciteturn2file0L686-L692

---

# 20. Rota `/status`

```cpp
server.on("/status", []() {
```

Cria o endpoint utilizado pelo JavaScript para descobrir o estado atual.

```cpp
bool estado = digitalRead(LED_PIN);
```

lê o nível lógico do GPIO.

O programa então constrói um JSON:

```cpp
String json = "{\"led\":";
json += estado ? "true" : "false";
json += "}";
```

Por fim:

```cpp
server.send(
    200,
    "application/json",
    json
);
```

informa que o conteúdo é JSON e envia o estado para o navegador. fileciteturn2file0L695-L707

---

# 21. Inicialização do servidor

```cpp
server.begin();
```

inicia o servidor HTTP. fileciteturn2file0L709-L714

---

# 22. `loop()`

```cpp
void loop() {
    server.handleClient();
}
```

O `loop()` é executado continuamente.

`server.handleClient()` verifica se existe uma requisição HTTP aguardando e processa a rota correspondente. fileciteturn2file0L717-L719

---

# 23. Teste manual da API

Depois de conectar ao Wi-Fi do ESP32, é possível testar:

### Interface

```text
GET http://192.168.4.1/
```

### Ligar

```text
POST http://192.168.4.1/led/on
```

### Desligar

```text
POST http://192.168.4.1/led/off
```

### Estado

```text
GET http://192.168.4.1/status
```

Para os endpoints POST, use uma ferramenta que permita escolher o método HTTP, como as ferramentas de desenvolvimento do navegador, Postman, curl ou equivalente.

---

# 24. Fluxo completo de execução

Quando o ESP32 liga:

```text
1. setup()
      ↓
2. Configura GPIO
      ↓
3. Inicia Serial
      ↓
4. Cria Access Point
      ↓
5. Registra rotas HTTP
      ↓
6. Inicia servidor
      ↓
7. loop()
      ↓
8. Aguarda requisições
```

Quando o usuário toca em **LIGAR**:

```text
Botão
  ↓
setLed(true)
  ↓
POST /led/on
  ↓
ESP32 recebe requisição
  ↓
digitalWrite(GPIO, HIGH)
  ↓
LED ligado
  ↓
HTTP 200
  ↓
Interface atualizada
```

---

# 25. Solução de problemas

## Não encontro a rede `esp32`

Verifique:

- ESP32 ligado;
- código gravado corretamente;
- Serial Monitor em 115200;
- mensagens de inicialização.

## Consigo conectar ao Wi-Fi, mas a página não abre

Verifique se o navegador está acessando:

```text
http://192.168.4.1
```

e não `https://`.

## O botão não liga o LED

Verifique:

1. GPIO utilizado;
2. ligação elétrica;
3. alimentação;
4. rota `/led/on`;
5. mensagens do Serial Monitor.

## A interface mostra ESP32 offline

Verifique se:

- o celular está conectado à rede do ESP32;
- `192.168.4.1` é acessível;
- `/status` está respondendo.

## O LED funciona invertido

Algumas placas/circuitos utilizam lógica invertida. Nesse caso, o significado de `HIGH` e `LOW` precisará ser adaptado ao hardware utilizado.

---

# 26. Segurança

Este projeto foi desenvolvido para **controle local e prototipagem**.

A configuração atual utiliza:

```text
SSID: esp32
Senha: password
```

Essa senha é fraca e deve ser substituída antes de qualquer uso real. fileciteturn2file0L4-L6

Também não existe autenticação de usuário na API. Portanto, qualquer dispositivo conectado à rede criada pelo ESP32 pode tentar acessar os endpoints.

Para uma versão de produção, considere:

- senha Wi-Fi forte;
- autenticação da API;
- HTTPS quando aplicável;
- controle de permissões;
- validação das requisições;
- atualização segura do firmware;
- tratamento de perda de conectividade;
- watchdog;
- armazenamento seguro de configurações.

---

# 27. Melhorias futuras

O projeto possui uma base adequada para evoluir para um controle IoT mais completo.

Possíveis funcionalidades:

- Controle PWM de brilho.
- Controle RGB.
- Slider de intensidade.
- Presets de iluminação.
- Timer.
- Agendamento.
- Múltiplos LEDs.
- Múltiplos ESP32.
- Dashboard de sensores.
- MQTT.
- Autenticação.
- OTA para atualização do firmware.
- PWA para instalação no celular.
- Persistência do estado após reinicialização.
- Histórico de comandos.
- Modo automático.

Uma evolução natural seria:

```text
                    ┌──────────────┐
                    │  Interface   │
                    │     Web      │
                    └──────┬───────┘
                           │
                           ▼
                    ┌──────────────┐
                    │ REST / API   │
                    └──────┬───────┘
                           │
                           ▼
                    ┌──────────────┐
                    │    ESP32     │
                    ├──────────────┤
                    │ GPIO         │
                    │ PWM          │
                    │ Sensores     │
                    │ Wi-Fi        │
                    └──────────────┘
```

---

## 28. Estrutura atual do projeto

O código atual está concentrado em um único arquivo:

```text
controle-led-esp32/
└── Código colado(2).cpp
```

A interface HTML, CSS e JavaScript são incorporadas ao firmware através da função `getHTML()`. fileciteturn2file0L14-L17

Para um projeto maior, recomenda-se separar posteriormente:

```text
controle-led-esp32/
├── src/
│   └── main.cpp
├── data/
│   └── index.html
├── README.md
└── platformio.ini
```

Isso facilita manutenção, versionamento e evolução da aplicação.

---

## 29. Licença

Nenhuma licença específica foi definida no código fornecido.

Se este projeto for publicado, escolha uma licença apropriada, como MIT, Apache-2.0 ou outra compatível com os objetivos do projeto.

---

## 30. Resumo

Este projeto implementa um controle LED IoT local utilizando:

```text
ESP32
  +
Wi-Fi Access Point
  +
Servidor HTTP
  +
API REST
  +
HTML/CSS
  +
JavaScript
  +
GPIO
```

O resultado é uma interface web responsiva capaz de controlar o LED e consultar seu estado diretamente pelo navegador.

**Ponto principal para entender o projeto:** o ESP32 não é apenas o controlador eletrônico; neste projeto ele também funciona simultaneamente como **Access Point, servidor HTTP e backend da aplicação web**.
