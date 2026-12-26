#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Servo.h>

// Konfigurasi Wi-Fi Access Point (tanpa password)
const char* AP_SSID = "ESP8266_Servo_Test";

ESP8266WebServer server(80);

// Pin sinyal (aman untuk ESP8266 NodeMCU, menghindari D4/GPIO2)
const int PIN_BASE  = D1; // GPIO5
const int PIN_ARM_A = D2; // GPIO4
const int PIN_ARM_B = D5; // GPIO14
const int PIN_GRIP  = D6; // GPIO12

Servo servoBase;
Servo servoArmA;
Servo servoArmB;
Servo servoGrip;

// Sudut logis (0 - 180)
int angBase = 90;
int angArm  = 90; // Sudut utama pasangan servo sejajar (Arm A & Arm B)
int angGrip = 90;

// Kalibrasi pasangan servo sejajar (sesuaikan setelah tes fisik)
const bool REV_ARM_B    = true; // Ubah ke false jika arah Arm A dan Arm B sudah searah
const int  OFFSET_ARM_A = 0;    // Koreksi kecil misal -3 atau +4
const int  OFFSET_ARM_B = 0;    // Koreksi kecil misal -2 atau +3

// Mode operasi: 0 = Manual, 1 = Otomatis
int autoMode = 0;
unsigned long lastAutoStep = 0;
int autoPhase = 0;

int clampAngle(int v) {
if (v < 0) return 0;
if (v > 180) return 180;
return v;
}

void applyServos() {
angBase = clampAngle(angBase);
angArm  = clampAngle(angArm);
angGrip = clampAngle(angGrip);

servoBase.write(angBase);

int realA = clampAngle(angArm + OFFSET_ARM_A);
int rawB  = REV_ARM_B ? (180 - angArm) : angArm;
int realB = clampAngle(rawB + OFFSET_ARM_B);

servoArmA.write(realA);
servoArmB.write(realB);

servoGrip.write(angGrip);
}

// Gerakan bertahap agar rangka lengan tidak menyentak
void moveArmSmooth(int targetArm, int stepDelayMs = 12) {
targetArm = clampAngle(targetArm);
while (angArm != targetArm) {
if (angArm < targetArm) angArm++;
else angArm--;
applyServos();
delay(stepDelayMs);
}
}

void handleRoot() {
String html = R"rawliteral(

<!DOCTYPE html>  <html>  
<head>  
<meta name="viewport" content="width=device-width, initial-scale=1">  
<title>4 DOF Arm Control</title>  
<style>  
  body { font-family: Arial, sans-serif; margin: 16px; background: #121212; color: #eee; }  
  .card { background: #1e1e1e; padding: 14px; border-radius: 10px; margin-bottom: 12px; }  
  input[type=range] { width: 100%; }  
  button { padding: 10px 14px; margin: 4px 4px 4px 0; border: none; border-radius: 8px; cursor: pointer; font-weight: bold; }  
  .btn-main { background: #2e7d32; color: #fff; }  
  .btn-warn { background: #c62828; color: #fff; }  
  .btn-sec  { background: #37474f; color: #fff; }  
  .row { display: flex; justify-content: space-between; align-items: center; }  
</style>  
</head>  
<body>  
  <h2>Kontrol Lengan Robot 4 DOF</h2>    <div class="card">  
    <div class="row">  
      <span><b>Mode Otomatis</b></span>  
      <span id="modeLabel">OFF</span>  
    </div><br>  
    <button class="btn-main" onclick="setMode(1)">Aktifkan Auto</button>  
    <button class="btn-warn" onclick="setMode(0)">Stop / Manual</button>  
    <button class="btn-sec" onclick="centerAll()">Posisi Netral (90°)</button>  
  </div>    <div class="card">  
    <div class="row"><span>Base (D1)</span><span id="vBase">90°</span></div>  
    <input id="sBase" type="range" min="10" max="170" value="90" oninput="sendVal('base', this.value, 'vBase')">  
  </div>    <div class="card">  
    <div class="row"><span>Arm Sejajar (D2 + D5)</span><span id="vArm">90°</span></div>  
    <input id="sArm" type="range" min="30" max="150" value="90" oninput="sendVal('arm', this.value, 'vArm')">  
  </div>    <div class="card">  
    <div class="row"><span>Grip / Tip (D6)</span><span id="vGrip">90°</span></div>  
    <input id="sGrip" type="range" min="20" max="160" value="90" oninput="sendVal('grip', this.value, 'vGrip')">  
  </div>  <script>  
function sendVal(ch, val, labelId) {  
  document.getElementById(labelId).innerText = val + "°";  
  fetch("/set?" + ch + "=" + val).catch(() => {});  
}  
function setMode(m) {  
  fetch("/mode?auto=" + m).then(() => {  
    document.getElementById("modeLabel").innerText = (m == 1) ? "ON" : "OFF";  
  }).catch(() => {});  
}  
function centerAll() {  
  setMode(0);  
  document.getElementById("sBase").value = 90; document.getElementById("vBase").innerText = "90°";  
  document.getElementById("sArm").value  = 90; document.getElementById("vArm").innerText  = "90°";  
  document.getElementById("sGrip").value = 90; document.getElementById("vGrip").innerText = "90°";  
  fetch("/center").catch(() => {});  
}  
</script>  </body>  
</html>  
)rawliteral";  
  server.send(200, "text/html", html);  
}  void handleSet() {
autoMode = 0; // Geser slider manual langsung ambil alih
if (server.hasArg("base")) angBase = server.arg("base").toInt();
if (server.hasArg("arm"))  angArm  = server.arg("arm").toInt();
if (server.hasArg("grip")) angGrip = server.arg("grip").toInt();
applyServos();
server.send(200, "text/plain", "OK");
}

void handleMode() {
if (server.hasArg("auto")) {
autoMode = server.arg("auto").toInt();
autoPhase = 0;
lastAutoStep = 0;
}
server.send(200, "text/plain", autoMode ? "AUTO" : "MANUAL");
}

void handleCenter() {
autoMode = 0;
angBase = 90;
angArm  = 90;
angGrip = 90;
applyServos();
server.send(200, "text/plain", "CENTER");
}

void runAutoSequence() {
unsigned long now = millis();
if (now - lastAutoStep < 1400) return;
lastAutoStep = now;

switch (autoPhase % 4) {
case 0:
angBase = 60;
angGrip = 50;
applyServos();
moveArmSmooth(115, 10);
break;
case 1:
angGrip = 120;
applyServos();
moveArmSmooth(85, 10);
break;
case 2:
angBase = 120;
applyServos();
moveArmSmooth(110, 10);
break;
case 3:
default:
angBase = 90;
angGrip = 80;
applyServos();
moveArmSmooth(90, 10);
break;
}
autoPhase++;
}

void setup() {
Serial.begin(115200);

servoBase.attach(PIN_BASE);
servoArmA.attach(PIN_ARM_A);
servoArmB.attach(PIN_ARM_B);
servoGrip.attach(PIN_GRIP);

applyServos();

WiFi.mode(WIFI_AP);
WiFi.softAP(AP_SSID); // Tanpa password

server.on("/", handleRoot);
server.on("/set", handleSet);
server.on("/mode", handleMode);
server.on("/center", handleCenter);
server.begin();
}

void loop() {
server.handleClient();
if (autoMode == 1) {
runAutoSequence();
}
}