#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266WebServerSecure.h>
#include <DNSServer.h>
#include <BearSSLHelpers.h>
#include <LittleFS.h>
#include <map>
#include <ArduinoJson.h>

// AP配置
const char* ssid = "ESPCASIO";
const char* password = "12345678";

ESP8266WebServer httpServer(80);
ESP8266WebServerSecure server(443);
DNSServer dnsServer;

#define DNS_PORT 53

// The server's private key which must be kept secret
const char server_private_key[] PROGMEM = R"EOF(
-----BEGIN RSA PRIVATE KEY-----
MIIEowIBAAKCAQEAsRNVTvqP++YUh8NrbXwE83xVsDqcB3F76xcXNKFDERfVd2P/
LvyDovCcoQtT0UCRgPcxRp894EuPH/Ru6Z2Lu85sV//i7ce27tc2WRFSfuhlRxHP
LJWHxTl1CEfXp/owkECQ4MB3pw6Ekc16iTEPiezTG+T+mQ/BkiIwcIK6CMlpR9DI
eYUTqv0f9NrUfAjdBrqlEO2gpgFvLFrkDEU2ntAIc4aPOP7yDOym/xzfy6TiG8Wo
7nlh6M97xTZGfbEPCH9rZDjo5istym1HzF5P+COq+OTSPscjFGXoi978o6hZwa7i
zxorg4h5a5lGnshRu2Gl+Ybfa14OwnIrv/yCswIDAQABAoIBAHxwgbsHCriTcEoY
Yx6F0VTrQ6ydA5mXfuYvS/eIfIE+pp1IgMScYEXZobjrJPQg1CA1l0NyFSHS97oV
JPy34sMQxcLx6KABgeVHCMJ/EeJtnv7a3SUP0GIhhsVS95Lsl8RIG4hWub+EzFVK
eZqAB9N9wr4Pp3wZPodbz37B38rb1QPyMFmQOLlHjKTOmoxsXhL2ot+R3+aLYSur
oPO1kQo7/d0UAZoy8h9OQN4a2EXvawh4O2EvFGbc5X/yXwAdEQ4NPp9VZhkNIRkV
+XZ3FcIqEVOploKtRF/tVBTz3g61/lFz21L9PMmV5y8tvSafr2SpJugGVmp2rrVQ
VNyGlIECgYEA10JSI5gmeCU3zK6kvOfBp54hY/5dDrSUpjKkMxpmm7WZQ6Il/k7A
hMcLeMzHiriT7WhRIXF8AOr2MoEkHkH3DhVNN4ccieVZx2SE5P5mVkItZGLrrpfU
dysR/ARAI1HYegGUiKacZtf9SrRavU0m7fOVOiYwbFRhjyX+MyuteYkCgYEA0pbz
4ZosetScP68uZx1sGlTfkcqLl7i15DHk3gnj6jKlfhvC2MjeLMhNDtKeUAuY7rLQ
guZ0CCghWAv0Glh5eYdfIiPhgqFfX4P5F3Om4zQHVPYj8xHfHG4ZP7dKQTndrO1Q
fLdGDTQLVXabAUSp2YGrijC8J9idSW1pYClvF1sCgYEAjkDn41nzYkbGP1/Swnwu
AEWCL4Czoro32jVxScxSrugt5wJLNWp508VukWBTJhugtq3Pn9hNaJXeKbYqVkyl
pgrxwpZph7+nuxt0r5hnrO2C7eppcjIoWLB/7BorAKxf8REGReBFT7nBTBMwPBW2
el4U6h6+tXh2GJG1Eb/1nnECgYAydVb0THOx7rWNkNUGggc/++why61M6kYy6j2T
cj05BW+f2tkCBoctpcTI83BZb53yO8g4RS2yMqNirGKN2XspwmTqEjzbhv0KLt4F
X4GyWOoU0nFksXiLIFpOaQWSwWG7KJWrfGJ9kWXR0Xxsfl5QLoDCuNCsn3t4d43T
K7phlwKBgHDzF+50+/Wez3YHCy2a/HgSbHCpLQjkknvgwkOh1z7YitYBUm72HP8Z
Ge6b4wEfNuBdlZll/y9BQQOZJLFvJTE5t51X9klrkGrOb+Ftwr7eI/H5xgcadI52
tPYglR5fjuRF/wnt3oX9JlQ2RtSbs+3naXH8JoherHaqNn8UpH0t
-----END RSA PRIVATE KEY-----
)EOF";

// The server's public certificate which must be shared
const char server_cert[] PROGMEM = R"EOF(
-----BEGIN CERTIFICATE-----
MIIDTzCCAjcCCQDPXvMRYOpeuDANBgkqhkiG9w0BAQsFADCBpjESMBAGA1UEAwwJ
MTI3LjAuMC4xMQswCQYDVQQGEwJVUzElMCMGA1UECgwcTXkgT3duIENlcnRpZmlj
YXRlIEF1dGhvcml0eTEUMBIGA1UECAwLQXJkdWlub0xhbmQxFTATBgNVBAcMDEFy
ZHVpbm9WaWxsZTEVMBMGA1UECgwMRVNQODI2NlVzZXJzMRgwFgYDVQQLDA9FU1A4
MjY2LUFyZHVpbm8wHhcNMTgwMzE0MDQwMDAwWhcNMjkwMjI0MDQwMDAwWjAsMRYw
FAYDVQQKDA1NeSBTZXJ2ZXIgT3JnMRIwEAYDVQQDDAkxMjcuMC4wLjMwggEiMA0G
CSqGSIb3DQEBAQUAA4IBDwAwggEKAoIBAQCxE1VO+o/75hSHw2ttfATzfFWwOpwH
cXvrFxc0oUMRF9V3Y/8u/IOi8JyhC1PRQJGA9zFGnz3gS48f9G7pnYu7zmxX/+Lt
x7bu1zZZEVJ+6GVHEc8slYfFOXUIR9en+jCQQJDgwHenDoSRzXqJMQ+J7NMb5P6Z
D8GSIjBwgroIyWlH0Mh5hROq/R/02tR8CN0GuqUQ7aCmAW8sWuQMRTae0Ahzho84
/vIM7Kb/HN/LpOIbxajueWHoz3vFNkZ9sQ8If2tkOOjmKy3KbUfMXk/4I6r45NI+
xyMUZeiL3vyjqFnBruLPGiuDiHlrmUaeyFG7YaX5ht9rXg7Cciu//IKzAgMBAAEw
DQYJKoZIhvcNAQELBQADggEBAEnG+FNyNCOkBvzHiUpHHpScxZqM2f+XDcewJgeS
L6HkYEDIZZDNnd5gduSvkHpdJtWgsvJ7dJZL40w7Ba5sxpZHPIgKJGl9hzMkG+aA
z5GMkjys9h2xpQZx9KL3q7G6A+C0bll7ODZlwBtY07CFMykT4Mp2oMRrQKRucMSV
AB1mKujLAnMRKJ3NM89RQJH4GYiRps9y/HvM5lh7EIK/J0/nEZeJxY5hJngskPKb
oPPdmkR97kaQnll4KNsC3owVlHVU2fMftgYkgQLzyeWgzcNa39AF3B6JlcOzNyQY
seoK24dHmt6tWmn/sbxX7Aa6TL/4mVlFoOgcaTJyVaY/BrY=
-----END CERTIFICATE-----
)EOF";


IPAddress apIP(192, 168, 1, 1);
IPAddress netMsk(255, 255, 255, 0);

// 最近 25 条消息
#define MAX_MSGS 25
struct Msg {
  String from;
  String message;
};
Msg lastMsgs[MAX_MSGS];
uint8_t msgCount = 0;
uint8_t globalVersion = 1;

void pushMessage(String from, String msg) {
  if (msgCount < MAX_MSGS) {
    lastMsgs[msgCount++] = {from, msg};
  } else {
    for (int i = 0; i < MAX_MSGS - 1; i++) {
      lastMsgs[i] = lastMsgs[i + 1];
    }
    lastMsgs[MAX_MSGS - 1] = {from, msg};
  }

  // 自增并保证不为 0
  globalVersion++;
  if (globalVersion == 0) {
    globalVersion = 1;
  }
}

void handleSend() {
  Serial.println("Handle SEND!");
  if (!httpServer.hasArg("fromId") || !httpServer.hasArg("message")) {
    Serial.println("Handle SEND 400!");
    httpServer.send(400, "text/plain", "Bad Request");
    return;
  }

  String fromId = httpServer.arg("fromId");
  String msg    = httpServer.arg("message");

  Serial.println("Handle SEND 400!"+msg);

  // 存消息
  pushMessage(fromId, msg);

  httpServer.send(200, "text/plain", "OK");
}

void handleLastMsgs() {
  Serial.println("Handle handleLastMsgs");

  // 客户端传来的版本号
  uint32_t clientVer = 0;
  if (httpServer.hasArg("version")) {
    clientVer = httpServer.arg("version").toInt();
  }

  DynamicJsonDocument doc(2048);
  JsonObject root = doc.to<JsonObject>();

  // 若客户端版本相同 → 无更新
  if (clientVer == globalVersion) {
    httpServer.send(200, "application/json", "");
    return;
  }

  root["id"] = globalVersion;    // 返回当前版本号

  // 有更新 → 返回全部消息
  JsonArray arr = root.createNestedArray("msgs");
  for (int i = 0; i < msgCount; i++) {
    JsonArray item = arr.createNestedArray();
    item.add(lastMsgs[i].from);       // 0
    item.add(lastMsgs[i].message);    // 1
  }

  String json;
  serializeJson(root, json);
  httpServer.send(200, "application/json", json);
}





void handleList() {
  String path = "/";
  if (httpServer.hasArg("path")) {
    path = httpServer.arg("path");
  }

  Dir dir = LittleFS.openDir(path);
  DynamicJsonDocument doc(4096); // 增大点以防目录内容多
  JsonArray arr = doc.to<JsonArray>();

  while (dir.next()) {
    JsonObject obj = arr.createNestedObject();
    obj["name"] = dir.fileName();
    obj["size"] = dir.fileSize();
    File f = dir.openFile("r");
    obj["isDir"] = f.isDirectory();
    f.close();
  }

  String out;
  serializeJson(arr, out);
  httpServer.send(200, "application/json", out);
}

void handleMkdir() {
  if (!httpServer.hasArg("path")) {
    httpServer.send(400, "text/plain", "No path");
    return;
  }

  String path = httpServer.arg("path");
  if (path.endsWith("/")) {
    path = path.substring(0, path.length() - 1);  // 去掉末尾斜杠，LittleFS mkdir 不能带斜杠结尾
  }

  if (LittleFS.exists(path)) {
    httpServer.send(409, "text/plain", "Already exists");
    return;
  }

  if (LittleFS.mkdir(path)) {
    httpServer.send(200, "text/plain", "Directory created");
  } else {
    httpServer.send(500, "text/plain", "Failed to create directory");
  }
}


bool handleFileRead(String path) {
  if (path.endsWith("/")) path += "index.html";

  if (!LittleFS.exists(path)) return false;

  String type = "text/plain";
  if (path.endsWith(".html")) type = "text/html";
  if (path.endsWith(".css")) type = "text/css";
  if (path.endsWith(".js")) type = "application/javascript";
  if (path.endsWith(".json")) type = "application/json";

  File file = LittleFS.open(path, "r");
  httpServer.streamFile(file, type);
  file.close();
  return true;
}

void handleFileEdit() {
  if (!httpServer.hasArg("path")) {
    httpServer.send(400, "text/plain", "No path");
    return;
  }

  String path = httpServer.arg("path");
  if (!httpServer.hasArg("content")) {
    httpServer.send(400, "text/plain", "No content");
    return;
  }

  File file = LittleFS.open(path, "w");
  file.print(httpServer.arg("content"));
  file.close();

  httpServer.send(200, "text/plain", "OK");
}

void handleFileDelete() {
  if (!httpServer.hasArg("path")) {
    httpServer.send(400, "text/plain", "No path");
    return;
  }

  String path = httpServer.arg("path");
  if (LittleFS.exists(path)) {
    LittleFS.remove(path);
    httpServer.send(200, "text/plain", "Deleted");
  } else {
    httpServer.send(404, "text/plain", "Not Found");
  }
}

File uploadFile;

void handleFileUpload() {
  HTTPUpload& upload = httpServer.upload();
  
  if (upload.status == UPLOAD_FILE_START) {
    String filename = upload.filename;
    if (!filename.startsWith("/")) filename = "/" + filename;
    uploadFile = LittleFS.open(filename, "w");
  } 
  else if (upload.status == UPLOAD_FILE_WRITE) {
    if (uploadFile) uploadFile.write(upload.buf, upload.currentSize);
  } 
  else if (upload.status == UPLOAD_FILE_END) {
    if (uploadFile) uploadFile.close();
  }
}



#include <ArduinoJson.h>

// 读取 userdata.dat 文件到字符串
String readUserdataFile() {
  if (!LittleFS.exists("/userdata.dat")) {
    return "[]"; // 文件不存在返回空数组
  }
  File f = LittleFS.open("/userdata.dat", "r");
  if (!f) return "[]";

  String content = f.readString();
  f.close();
  return content;
}

// 写入字符串到 userdata.dat 文件
bool writeUserdataFile(const String& content) {
  File f = LittleFS.open("/userdata.dat", "w");
  if (!f) return false;
  f.print(content);
  f.close();
  return true;
}

// 处理 fetchUserdata 请求，增加id参数，默认0
void handleFetchUserdata() {
  if (!httpServer.hasArg("mac")) {
    httpServer.send(400, "text/plain", "Missing mac parameter");
    return;
  }
  String mac = httpServer.arg("mac");

  // id 参数，默认0
  uint8_t id = 0;
  if (httpServer.hasArg("id")) {
    int tmpId = httpServer.arg("id").toInt();
    if (tmpId >= 0 && tmpId <= 255) {
      id = (uint8_t)tmpId;
    }
  }

  String content = readUserdataFile();

  DynamicJsonDocument doc(4096);
  DeserializationError error = deserializeJson(doc, content);
  if (error) {
    httpServer.send(500, "text/plain", "Failed to parse userdata file");
    return;
  }

  JsonArray arr = doc.as<JsonArray>();
  for (JsonObject obj : arr) {
    if (obj["mac"] == mac) {
      // 如果id匹配，返回空
      uint8_t storedId = obj.containsKey("id") ? (uint8_t)obj["id"] : 0;
      if (storedId == id) {
        httpServer.send(200, "application/json", "{}"); // 空json
        return;
      }

      // 返回该条数据（包括id,data等）
      String result;
      serializeJson(obj, result);
      httpServer.send(200, "application/json", result);
      return;
    }
  }

  // 没找到对应mac
  httpServer.send(404, "text/plain", "MAC not found");
}

// 处理 updateUserdata 请求，id自增且跳过0
void handleUpdateUserdata() {
  if (!httpServer.hasArg("mac")) {
    httpServer.send(400, "text/plain", "Missing mac parameter");
    return;
  }
  String mac = httpServer.arg("mac");

  // 这里假设更新数据是POST的body内容的字符串
  String newData = "";
  if (httpServer.hasArg("plain")) { 
    newData = httpServer.arg("plain");
  } else {
    httpServer.send(400, "text/plain", "No data provided");
    return;
  }

  // 解析 newData 字符串为 JSON 对象
DynamicJsonDocument newDataDoc(4096);
DeserializationError err = deserializeJson(newDataDoc, newData);
if (err) {
  httpServer.send(400, "text/plain", "Invalid JSON data");
  return;
}

  String content = readUserdataFile();

  DynamicJsonDocument doc(4096);
  DeserializationError error = deserializeJson(doc, content);
  if (error) {
    httpServer.send(500, "text/plain", "Failed to parse userdata file");
    return;
  }

  JsonArray arr = doc.as<JsonArray>();

  bool found = false;
  for (JsonObject obj : arr) {
    if (obj["mac"] == mac) {
      // id自增，跳过0，uint8循环
      uint8_t currentId = obj.containsKey("id") ? (uint8_t)obj["id"] : 0;
      uint8_t newId = currentId + 1;
      if (newId == 0) newId = 1;
      obj["id"] = newId;

      obj["data"] = newDataDoc.as<JsonObject>();
      found = true;
      break;
    }
  }

  if (!found) {
    // 新增一条
    JsonObject newObj = arr.createNestedObject();
    newObj["mac"] = mac;
    newObj["data"] = newDataDoc.as<JsonObject>();
    newObj["id"] = 1; // 新增时id设为1
  }

  String out;
  serializeJson(doc, out);

  if (writeUserdataFile(out)) {
    httpServer.send(200, "text/plain", "Update successful");
  } else {
    httpServer.send(500, "text/plain", "Failed to write userdata file");
  }
}





void setup() {
  Serial.begin(115200);
  // LittleFS 初始化
  if (!LittleFS.begin()) {
    Serial.println("LittleFS Mount Failed");
    return;
  }
  Serial.println("LittleFS Mount Success");

  Serial.println();
  Serial.println("Starting ESP8266 AP with HTTPS & DNS hijack");

  // 设置为AP模式，启动热点
  WiFi.mode(WIFI_AP);
  bool res = WiFi.softAPConfig(apIP, apIP, netMsk);
  if(!res){
    Serial.println("AP IP config failed!");
  }
  WiFi.softAP(ssid, password, 1, 1, 44);
  IPAddress apIP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(apIP);
  Serial.println("Listing LittleFS files:");
  Dir dir = LittleFS.openDir("/");
while (dir.next()) {
  Serial.printf(" - %s (%d bytes)\n", dir.fileName().c_str(), dir.fileSize());
}

  // 设置服务器证书和密钥
  BearSSL::X509List *serverCertList = new BearSSL::X509List(server_cert);
  BearSSL::PrivateKey *serverPrivKey = new BearSSL::PrivateKey(server_private_key);
  server.getServer().setRSACert(serverCertList, serverPrivKey);

  server.getServer().setBufferSizes(2048, 2048);

  server.onNotFound([]() {
    File f = LittleFS.open("/startup.html", "r");
    if (!f) {
        server.send(500, "text/plain", "startup.html not found");
        return;
    }
    // 直接用 streamFile 发送文件内容，Content-Length 会自动发送
    Serial.println("Serving");
    server.streamFile(f, "text/html");
    f.close();
  });
  server.begin();


  httpServer.on("/list", handleList);
  httpServer.on("/edit", handleFileEdit);
  httpServer.on("/delete", handleFileDelete);
  httpServer.on("/mkdir", HTTP_POST, handleMkdir);
  httpServer.on("/upload", HTTP_POST, [](){
    httpServer.send(200, "text/plain", "OK");
  }, handleFileUpload);
  httpServer.on("/send", HTTP_POST, handleSend);
  httpServer.on("/last", HTTP_GET, handleLastMsgs);
  httpServer.on("/fetchUserdata", HTTP_GET, handleFetchUserdata);
  httpServer.on("/updateUserdata", HTTP_POST, handleUpdateUserdata);
  httpServer.serveStatic("/", LittleFS, "/");
  httpServer.begin();
  Serial.println("HTTPS server started on port 443");

  // 启动DNS服务器，所有请求返回AP IP，实现DNS劫持
  dnsServer.start(DNS_PORT, "*", apIP);
  Serial.println("DNS hijack server started on port 53");
}

void loop() {
  dnsServer.processNextRequest();
  httpServer.handleClient();
  server.handleClient();
}
