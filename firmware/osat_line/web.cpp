#include "web.h"
#include <WiFi.h>
#include <WebServer.h>
#include "config.h"
#include "lot.h"
#include "wafermap.h"
#include "bond.h"
#include "web_page.h"

static WebServer server(80);

static String stateJson() {
  String s;
  s.reserve(4096);
  s += "{\"t\":";
  s += millis() / 1000;

  s += ",\"wafer\":{\"map\":\"";
  s += wafermapString();
  s += "\",\"good\":";
  s += wafermapGood();
  s += ",\"total\":";
  s += wafermapTotal();
  s += ",\"probing\":";
  s += wafermapProbing() ? "true" : "false";
  s += '}';

  s += ",\"bond\":{\"now\":";
  s += String(bondReadC(), 1);
  s += ",\"target\":";
  s += String(BOND_TARGET_C, 1);
  s += ",\"lcl\":";
  s += String(BOND_LCL_C, 1);
  s += ",\"ucl\":";
  s += String(BOND_UCL_C, 1);
  s += ",\"live\":";
  s += bondLiveJson();
  s += '}';

  s += ",\"test\":{\"short\":";
  s += TEST_SHORT_MV;
  s += ",\"open\":";
  s += TEST_OPEN_MV;
  s += ",\"lo\":";
  s += TEST_PASS_LO_MV;
  s += ",\"hi\":";
  s += TEST_PASS_HI_MV;
  s += '}';

  const Lot* sel = lotSelected();
  s += ",\"selected\":\"";
  if (sel) s += sel->name;
  s += '"';

  s += ",\"lots\":[";
  for (int i = 0; i < lotCount(); i++) {
    const Lot& l = lotAt(i);
    if (i) s += ',';
    s += "{\"name\":\"" + l.name + "\",\"uid\":\"" + l.uid + "\",\"type\":\"";
    s += lotTypeName(l.type);
    s += "\",\"state\":\"";
    s += lotStateName(l.state);
    s += "\",\"bin\":";
    s += l.bin;
    s += ",\"steps\":[";
    for (int k = 0; k < l.nSteps; k++) {
      const Step& st = l.steps[k];
      if (k) s += ',';
      s += "{\"st\":\"";
      s += st.st;
      s += "\",\"t\":";
      s += st.t;
      s += ",\"v\":";
      s += String(st.value, 1);
      s += ",\"ok\":";
      s += st.ok ? "true" : "false";
      s += '}';
    }
    s += "]}";
  }
  s += "]}";
  return s;
}

void webSetup() {
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);
  Serial.printf("[WEB] Wi-Fi '%s' 접속 후 http://%s\n", AP_SSID,
                WiFi.softAPIP().toString().c_str());

  server.on("/", []() { server.send(200, "text/html; charset=utf-8", DASHBOARD_HTML); });
  server.on("/api/state", []() { server.send(200, "application/json", stateJson()); });
  server.begin();
}

void webLoop() { server.handleClient(); }
