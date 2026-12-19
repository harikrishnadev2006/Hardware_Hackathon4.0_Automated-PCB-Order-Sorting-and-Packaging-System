// ARTYX dashboard: the ESP32-S3 makes its own Wi-Fi and shows live box counts.
// Join Wi-Fi "ARTYX-Sorter", then open http://192.168.4.1
#include <WiFi.h>
#include <WebServer.h>

const char* WIFI_NAME = "ARTYX-Sorter";
const char* WIFI_PASS = "artyx-demo-30";     // at least 8 characters, change it if you like

const char NAME[3]  = {'A', 'B', 'C'};
int  ordered[3]     = {2, 2, 2};             // boards each order needs: A, B, C
int  inBox[3]       = {0, 0, 0};
int  rejects        = 0;
bool startPressed   = false;

WebServer server(80);

const char PAGE[] = R"HTML(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ARTYX</title>
<style>
body{font-family:sans-serif;margin:0;padding:20px;text-align:center;color:#181a1c;background:#fff}
h1{margin:0 0 12px;font-size:28px}
#alert{font-size:40px;font-weight:bold;padding:22px;background:#e9eef0}
#alert.full{background:#d62d20;color:#fff}
#boxes{display:flex;gap:12px;margin:16px 0}
.box{flex:1;border:3px solid #181a1c;padding:14px 4px;font-size:22px}
.box b{display:block;font-size:44px;margin-top:6px}
.box.full{border-color:#d62d20;color:#d62d20}
#rej{font-size:24px;margin-bottom:20px}
button{font-size:26px;padding:16px 36px;margin:6px;border:0;background:#1c7a4e;color:#fff}
button.r{background:#5b6268}
</style></head><body>
<h1>ARTYX</h1><div id="alert">Connecting...</div><div id="boxes"></div><div id="rej"></div>
<button id="go">START</button><button id="rs" class="r">RESET</button>
<script>
const $=id=>document.getElementById(id);let audio=null,last=null;
document.onclick=()=>{audio=audio||new AudioContext();audio.resume()};
$('go').onclick=()=>fetch('/start',{method:'POST'});
$('rs').onclick=()=>{if(confirm('Set all counts to 0?'))fetch('/reset',{method:'POST'})};
function ring(){if(navigator.vibrate)navigator.vibrate([300,100,300]);
 if(audio){const o=audio.createOscillator();o.connect(audio.destination);o.frequency.value=880;o.start();o.stop(audio.currentTime+0.6)}}
async function tick(){
 try{const d=await(await fetch('/data')).json();
  const full=d.boxes.filter(b=>b.n>=b.of).map(b=>b.name);
  $('alert').textContent=full.length?'CLOSE BOX '+full.join(', '):'Sorting';
  $('alert').className=full.length?'full':'';
  $('boxes').innerHTML=d.boxes.map(b=>'<div class="box'+(b.n>=b.of?' full':'')+'">Box '+b.name+'<b>'+b.n+' / '+b.of+'</b></div>').join('');
  $('rej').textContent='Reject: '+d.rejects;
  if(last!==null&&full.length>last)ring();last=full.length;
 }catch(e){$('alert').textContent='Reconnecting...';$('alert').className=''}
 setTimeout(tick,500)}
tick();
</script></body></html>)HTML";

void sendData() {
  String s = "{\"boxes\":[";
  for (int i = 0; i < 3; i++) {
    if (i) s += ",";
    s += "{\"name\":\"" + String(NAME[i]) + "\",\"n\":" + String(inBox[i]) + ",\"of\":" + String(ordered[i]) + "}";
  }
  s += "],\"rejects\":" + String(rejects) + "}";
  server.send(200, "application/json", s);
}

// Call ONCE in the main setup()
void dashboardBegin() {
  WiFi.mode(WIFI_AP);
  WiFi.softAP(WIFI_NAME, WIFI_PASS);
  server.on("/", []() { server.send(200, "text/html", PAGE); });
  server.on("/data", sendData);
  server.on("/start", HTTP_POST, []() { startPressed = true; server.send(200, "text/plain", "ok"); });
  server.on("/reset", HTTP_POST, []() {
    for (int i = 0; i < 3; i++) inBox[i] = 0;
    rejects = 0;
    server.send(200, "text/plain", "ok");
  });
  server.begin();
  Serial.print("Dashboard: http://"); Serial.println(WiFi.softAPIP());
}

// Call after each board has dropped: 'A', 'B', 'C', or 'R' for reject
void boardDropped(char box) {
  for (int i = 0; i < 3; i++) if (NAME[i] == box) { inBox[i]++; return; }
  rejects++;
}

// Ask this BEFORE turning the disc: a full box means the board goes to Reject
bool isFull(char box) {
  for (int i = 0; i < 3; i++) if (NAME[i] == box) return inBox[i] >= ordered[i];
  return false;
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  dashboardBegin();
}

void loop() {
  server.handleClient();

  // TEST ONLY: type a, b, c or r in the Serial Monitor to fake a board. Delete after merging.
  if (Serial.available()) {
    char k = toupper(Serial.read());
    if (k == 'A' || k == 'B' || k == 'C') boardDropped(isFull(k) ? 'R' : k);
    else if (k == 'R') boardDropped('R');
  }

  if (startPressed) {
    Serial.println("START pressed");
    // run one sort here
    startPressed = false;        // cleared last, so extra taps during a sort are ignored
  }
}
