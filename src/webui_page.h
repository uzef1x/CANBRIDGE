// ─────────────────────────────────────────────────────────────────────────────
// Embedded dashboard page. Vanilla HTML/CSS/JS, no external resources, served
// straight from flash (PROGMEM) at "/". Kept in its own header to keep
// webui.cpp readable.
// ─────────────────────────────────────────────────────────────────────────────
#pragma once
#include <Arduino.h>

static const char PAGE_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1">
<title>CANBRIDGE</title>
<style>
:root{--bg:#0b0e12;--panel:#151a21;--panel2:#1c232c;--fg:#e6edf3;--dim:#8b96a3;
--acc:#3fb0ff;--good:#2ecc71;--warn:#f5a623;--bad:#ff4d4f;--border:#232b35}
*{box-sizing:border-box}
body{margin:0;background:var(--bg);color:var(--fg);font:14px/1.4 -apple-system,Segoe UI,Roboto,sans-serif;
padding:8px;padding-bottom:40px}
h1{font-size:16px;margin:4px 0 10px}
h2{font-size:12px;text-transform:uppercase;letter-spacing:.08em;color:var(--dim);margin:16px 0 6px}
.statusbar{display:flex;flex-wrap:wrap;gap:8px;background:var(--panel);border:1px solid var(--border);
border-radius:10px;padding:8px 10px;margin-bottom:8px}
.pill{background:var(--panel2);border-radius:20px;padding:4px 10px;font-size:12px;display:flex;gap:6px;align-items:center}
.grp{font-size:11px;font-weight:bold;letter-spacing:1px;color:var(--dim);align-self:center;min-width:52px}
.pill select,.pill button{background:var(--panel);color:inherit;border:1px solid var(--border);border-radius:6px;font-size:12px;padding:2px 6px}
.dot{width:8px;height:8px;border-radius:50%;background:var(--dim)}
.dot.on{background:var(--good)}
.dot.off{background:var(--bad)}
.grid{display:grid;grid-template-columns:repeat(auto-fill,minmax(120px,1fr));gap:8px}
.tile{background:var(--panel);border:1px solid var(--border);border-radius:10px;padding:8px 10px}
.tile .lbl{color:var(--dim);font-size:11px;text-transform:uppercase;letter-spacing:.05em}
.tile .val{font-size:20px;font-weight:600;margin-top:2px}
.tile .val.big{font-size:30px}
.tile .sub{font-size:11px;color:var(--dim)}
.pos{color:var(--good)}.neg{color:var(--warn)}.bad{color:var(--bad)}
canvas.spark{width:100%;height:60px;background:var(--panel2);border-radius:8px;display:block}
.chartrow{display:grid;grid-template-columns:repeat(auto-fit,minmax(220px,1fr));gap:8px}
.chartbox{background:var(--panel);border:1px solid var(--border);border-radius:10px;padding:8px}
.chartbox .lbl{color:var(--dim);font-size:11px;text-transform:uppercase;margin-bottom:4px}
table{width:100%;border-collapse:collapse;font-size:12px}
th,td{padding:4px 6px;text-align:left;border-bottom:1px solid var(--border);white-space:nowrap}
th{color:var(--dim);font-weight:500;cursor:pointer;user-select:none}
.tablewrap{overflow-x:auto;background:var(--panel);border:1px solid var(--border);border-radius:10px;padding:4px}
.tx{background:var(--panel);border:1px solid var(--border);border-radius:10px;padding:10px}
.warnbox{background:#3a1a1a;border:1px solid var(--bad);border-radius:8px;padding:8px 10px;font-size:12px;margin-bottom:8px}
.row{display:flex;gap:8px;flex-wrap:wrap;align-items:center;margin-bottom:8px}
select,input[type=text]{background:var(--panel2);color:var(--fg);border:1px solid var(--border);
border-radius:6px;padding:6px 8px;font-size:13px}
input[type=text]{flex:1;min-width:160px;font-family:ui-monospace,monospace}
button{background:var(--acc);color:#08131c;border:none;border-radius:6px;padding:8px 14px;font-weight:600;
font-size:13px;cursor:pointer}
button:disabled{background:#324150;color:var(--dim);cursor:not-allowed}
.toggle{display:flex;align-items:center;gap:8px}
.switch{width:42px;height:24px;background:var(--panel2);border-radius:20px;position:relative;cursor:pointer;
border:1px solid var(--border)}
.switch .knob{width:18px;height:18px;background:var(--dim);border-radius:50%;position:absolute;top:2px;left:2px;
transition:.15s}
.switch.armed{background:#4a1414}
.switch.armed .knob{left:20px;background:var(--bad)}
.log{max-height:160px;overflow-y:auto;font-family:ui-monospace,monospace;font-size:11px;background:var(--panel2);
border-radius:8px;padding:6px 8px;margin-top:8px}
.log div{padding:1px 0}
.log .err{color:var(--bad)}
.log .ack{color:var(--good)}
.netlist{max-height:160px;overflow-y:auto;background:var(--panel2);border-radius:8px;padding:4px;margin-top:6px}
.netrow{display:flex;align-items:center;gap:8px;padding:5px 6px;border-radius:6px;cursor:pointer;font-size:12px}
.netrow:hover{background:var(--panel)}
.netrow.sel{background:var(--panel);outline:1px solid var(--acc)}
.netrow .ssid{flex:1;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.netrow .sig{font-size:11px;color:var(--dim);flex-shrink:0}
.netrow .sig.strong{color:var(--good)}
.netrow .sig.ok{color:var(--warn)}
.netrow .sig.weak{color:var(--bad)}
.netempty{color:var(--dim);font-size:12px;padding:6px}
.manual-toggle{font-size:11px;color:var(--dim);text-decoration:underline;cursor:pointer;margin-top:6px;display:inline-block}
canvas.cells{width:100%;height:100px;background:var(--panel2);border-radius:8px;display:block;cursor:crosshair}
.badge{background:#3a1a1a;border:1px solid var(--bad);border-radius:12px;padding:2px 8px;font-size:11px;
margin-left:6px;display:inline-block}
footer{color:var(--dim);font-size:11px;text-align:center;margin-top:16px}
details.settings{background:var(--panel);border:1px solid var(--border);border-radius:10px;padding:8px 10px;margin-bottom:8px}
details.settings summary{cursor:pointer;font-weight:600;list-style:none}
details.settings summary::-webkit-details-marker{display:none}
details.settings summary:before{content:'\25B8\00a0';display:inline-block;transition:.15s}
details.settings[open] summary:before{content:'\25BE\00a0'}
.settings-body{margin-top:10px}
.lockbanner{background:#3a1a1a;border:1px solid var(--bad);border-radius:8px;padding:8px 10px;font-size:12px;
margin-bottom:10px;display:none}
.lockbanner.show{display:block}
.field{margin-bottom:10px}
.field label{display:block;font-size:11px;color:var(--dim);text-transform:uppercase;letter-spacing:.05em;margin-bottom:4px}
.hint{font-size:11px;color:var(--dim);margin-top:4px}
.statusline{font-size:12px;margin-top:6px;min-height:16px}
.statusline.ok{color:var(--good)}
.statusline.err{color:var(--bad)}
input[readonly]{opacity:.8}
</style></head>
<body>
<h1>CANBRIDGE dashboard</h1>

<div class="statusbar">
  <span class="grp">BRIDGE</span>
  <span class="pill" title="Connection between this page and the bridge over WiFi">Link: <span class="dot" id="dotWs"></span><b id="wsState">connecting</b></span>
  <span class="pill" title="Which vehicle translation the bridge runs. Change in Settings below (applies after reboot)">Profile: <b id="profActive">-</b></span>
  <span class="pill" title="Green = CAN frames are arriving at the bridge right now">CAN traffic: <span class="dot" id="dotVeh"></span><b id="canLive">none</b></span>
  <span class="pill" title="Firmware version this board is running">FW: <b id="fw">-</b></span>
  <span class="pill" title="Time since the bridge last booted">Up: <span id="uptime">0s</span></span>
  <span class="pill" title="Bridge free RAM">Mem: <span id="heap">-</span></span>
  <span class="pill" title="Optional join to your home network, alongside the always-on CANBRIDGE AP. Configure in Settings below">Home WiFi: <b id="wifiState">off</b></span>
</div>
<div class="statusbar">
  <span class="grp">CAR</span>
  <span class="pill" title="What the car is doing right now, from live CAN traffic; '-' when no data">State: <b id="state">-</b></span>
  <span class="pill" title="Car generation and battery size proven by CAN traffic; '-' until confirmed">Detected: <b id="detected">-</b></span>
</div>

<h2>Battery <span class="sub" id="battBusNote" title="Which of the bridge's two CAN connectors the battery answered on (wiring check)"></span></h2>
<div class="grid">
  <div class="tile"><div class="lbl">SOC</div><div class="val big" id="soc">--</div><div class="sub" id="socRaw"></div></div>
  <div class="tile" title="GIDs is the energy count the battery itself reports. The kWh figure is approximate: it uses 77.5 Wh per GID, a community estimate — Nissan has never published an official value."><div class="lbl">GIDs</div><div class="val" id="gids">--</div><div class="sub" id="kwh"></div></div>
  <div class="tile"><div class="lbl">SOH</div><div class="val" id="soh">--</div></div>
  <div class="tile"><div class="lbl">Pack voltage</div><div class="val" id="pv">--</div></div>
  <div class="tile"><div class="lbl">Pack current</div><div class="val" id="pi">--</div></div>
  <div class="tile"><div class="lbl">Power</div><div class="val" id="pw">--</div></div>
  <div class="tile"><div class="lbl">Temp (max/avg/min)</div><div class="val" id="temp">--</div></div>
  <div class="tile"><div class="lbl">Discharge limit</div><div class="val" id="dlim">--</div></div>
  <div class="tile"><div class="lbl">Charge limit</div><div class="val" id="clim">--</div></div>
  <div class="tile"><div class="lbl">Relay / Failsafe</div><div class="val" id="relay">--</div></div>
  <div class="tile"><div class="lbl">Battery DTC</div><div class="val" id="dtc">--</div></div>
</div>

<h2>Charging</h2>
<div class="grid">
  <div class="tile"><div class="lbl">Charger</div><div class="val" id="chgType">--</div></div>
  <div class="tile"><div class="lbl">Charger voltage</div><div class="val" id="chgV">--</div></div>
  <div class="tile"><div class="lbl">Current to battery</div><div class="val" id="chgCurrent">--</div></div>
  <div class="tile"><div class="lbl">Charge power</div><div class="val" id="chgPower">--</div></div>
  <div class="tile"><div class="lbl">EVSE limit</div><div class="val" id="evseLim">--</div></div>
  <div class="tile" id="chgStatusTile" style="display:none"><div class="lbl">Charger status</div><div class="val" id="chgStatus">--</div></div>
</div>
<h2>Drive</h2>
<div class="grid">
  <div class="tile"><div class="lbl">Speed (approx)</div><div class="val" id="speed">--</div></div>
  <div class="tile"><div class="lbl">Gear</div><div class="val" id="gear">--</div></div>
  <div class="tile"><div class="lbl">ECO</div><div class="val" id="eco">--</div></div>
  <div class="tile"><div class="lbl">Torque</div><div class="val" id="torque">--</div></div>
</div>

<h2>Inverter</h2>
<div class="grid">
  <div class="tile"><div class="lbl">Input voltage</div><div class="val" id="invv">--</div></div>
  <div class="tile"><div class="lbl">Motor RPM</div><div class="val" id="motorRpm">--</div></div>
  <div class="tile"><div class="lbl">Actual torque</div><div class="val" id="motorTorque">--</div></div>
  <div class="tile"><div class="lbl">Error code</div><div class="val" id="mgError">--</div></div>
  <div class="tile"><div class="lbl">Motor temp</div><div class="val" id="motorTemp">--</div></div>
  <div class="tile"><div class="lbl">Inverter temp</div><div class="val" id="invTemp">--</div></div>
</div>

<h2>Battery cells</h2>
<div id="cellsPanel">
  <div class="chartbox" style="margin-bottom:8px">
    <div class="lbl">Cell voltages (mV) &mdash; red=min, green=max, orange dot=balancing</div>
    <canvas class="cells" id="chCells"></canvas>
    <div class="sub" id="cellTip">&nbsp;</div>
  </div>
  <div class="grid">
    <div class="tile"><div class="lbl">Min cell</div><div class="val" id="cellMin">--</div><div class="sub" id="cellMinN"></div></div>
    <div class="tile"><div class="lbl">Max cell</div><div class="val" id="cellMax">--</div><div class="sub" id="cellMaxN"></div></div>
    <div class="tile"><div class="lbl">Avg cell</div><div class="val" id="cellAvg">--</div></div>
    <div class="tile"><div class="lbl">Spread</div><div class="val" id="cellSpread">--</div></div>
  </div>
  <div class="chartrow" style="margin-top:8px">
    <div class="chartbox">
      <div class="lbl">Exceeded 50 mV</div>
      <div class="log" id="cellImbList">none</div>
    </div>
    <div class="chartbox">
      <div class="lbl">Exceeded 150 mV</div>
      <div class="log" id="cellImbSevereList">none</div>
    </div>
  </div>
  <div style="margin:8px 0"><button id="histReset">Reset history</button></div>
  <div class="grid">
    <div class="tile"><div class="lbl">Hx</div><div class="val" id="hx">--</div></div>
    <div class="tile"><div class="lbl">Insulation</div><div class="val" id="insul">--</div></div>
    <div class="tile"><div class="lbl">T1</div><div class="val" id="t1">--</div></div>
    <div class="tile"><div class="lbl">T2</div><div class="val" id="t2">--</div></div>
    <div class="tile"><div class="lbl">T3</div><div class="val" id="t3">--</div></div>
    <div class="tile"><div class="lbl">T4</div><div class="val" id="t4">--</div></div>
  </div>
  <div class="sub" id="cellStatus">waiting for battery diagnostics&hellip;</div>
</div>

<h2>Frame monitor <span class="badge" id="monDropped" style="display:none"></span></h2>
<div class="chartrow">
  <div class="tablewrap"><b>Bus A</b>
    <table id="tblA"><thead><tr><th data-k="id">ID</th><th data-k="hz">Hz</th><th data-k="count">Count</th><th>Data</th></tr></thead><tbody></tbody></table>
  </div>
  <div class="tablewrap"><b>Bus B</b>
    <table id="tblB"><thead><tr><th data-k="id">ID</th><th data-k="hz">Hz</th><th data-k="count">Count</th><th>Data</th></tr></thead><tbody></tbody></table>
  </div>
</div>

<details class="settings">
  <summary>&#9881; Settings</summary>
  <div class="settings-body">
    <div class="lockbanner" id="lockBanner">&#128274; Controls locked &mdash; connect on the bench or park the car (P, stationary) to change settings or transmit.</div>

    <div class="field">
      <label>Vehicle profile</label>
      <div class="row" style="margin-bottom:0">
        <select id="profSel"><option value="leaf">LEAF</option><option value="env200">e-NV200</option><option value="monitor">Monitor</option></select>
        <button id="profReboot" style="display:none">reboot to apply</button>
      </div>
      <div class="hint">Applies after reboot. LEAF vs e-NV200 cannot be auto-detected — set it here. Monitor is pure pass-through for an unmodified car.</div>
      <div class="statusline" id="profStatus"></div>
    </div>

    <div class="field">
      <label>AP password</label>
      <div class="row" style="margin-bottom:0">
        <input type="password" id="apPw" placeholder="new password" autocomplete="new-password">
        <button id="apPwSave">Save password</button>
      </div>
      <div class="hint">8&ndash;63 characters, applied after reboot. Current password is never shown here.</div>
      <div class="statusline" id="apPwStatus"></div>
    </div>

    <div class="field">
      <label>Home WiFi</label>
      <div class="row" style="margin-bottom:0">
        <button id="wifiScanBtn">Scan</button>
        <span class="hint" id="wifiSelLabel" style="margin-top:0">No network selected</span>
      </div>
      <div class="netlist" id="wifiNets"><div class="netempty">Press Scan to see nearby networks.</div></div>
      <span class="manual-toggle" id="wifiManualToggle">enter name manually (hidden network)</span>
      <div class="row" id="wifiManualRow" style="display:none;margin-bottom:0;margin-top:6px">
        <input type="text" id="wifiSsid" placeholder="network name (SSID)" maxlength="32" autocomplete="off">
      </div>
      <div class="row" style="margin-bottom:0;margin-top:6px">
        <input type="password" id="wifiPw" placeholder="password (blank if open)" autocomplete="new-password">
        <button id="wifiSave">Save</button>
      </div>
      <div class="hint">Empty SSID disables home WiFi. The CANBRIDGE AP always stays available as fallback.</div>
      <div class="statusline" id="wifiStatus"></div>
    </div>

    <div class="field">
      <label>Reboot</label>
      <div class="row" style="margin-bottom:0"><button id="rebootBtn">Reboot bridge</button></div>
      <div class="statusline" id="rebootStatus"></div>
    </div>

    <h2 style="margin-top:18px">Custom CAN transmit</h2>
    <div class="tx">
      <div class="warnbox">&#9888; Transmitting on a live vehicle bus can trigger faults or unsafe behavior.
      Only use when you understand the frame.</div>
      <div class="row">
        <div class="toggle"><div class="switch" id="armSwitch"><div class="knob"></div></div>
        <span id="armLabel">Arm transmit: OFF</span></div>
      </div>
      <div class="row">
        <select id="txBus">
          <option value="battery">Battery (auto)</option>
          <option value="vehicle">Vehicle (auto)</option>
          <option value="A">Raw bus A</option>
          <option value="B">Raw bus B</option>
        </select>
        <input type="text" id="txId" placeholder="ID hex e.g. 79B">
        <input type="text" id="txData" placeholder="Data hex e.g. 02 21 01 00 00 00 00 00">
        <span id="txDlc" class="sub">DLC: 0</span>
        <button id="txSend" disabled>Send</button>
      </div>
      <div class="log" id="txLog"></div>
    </div>
  </div>
</details>

<details class="settings">
  <summary>&#128295; Diagnostics &mdash; DTC scan</summary>
  <div class="settings-body">
    <div class="sub">Reads and clears diagnostic trouble codes from every ECU. Transmits to the car &mdash; allowed only while parked. Disconnect any other diagnostic tool first.</div>
    <div class="row" style="margin-top:8px">
      <button id="dtcScan">Scan all ECUs</button>
      <button id="dtcClearAll">Clear all faults</button>
    </div>
    <div class="statusline" id="dtcStatus"></div>
    <div id="dtcList"></div>
  </div>
</details>

<footer>CANBRIDGE &middot; AP 10.0.0.1 &middot; refreshes every 250ms</footer>

<script>
var ws, wsUp=false;

function $(id){return document.getElementById(id);}
function fmt(v,d){return (v===undefined||v===null||isNaN(v))?'--':Number(v).toFixed(d===undefined?1:d);}

function connect(){
  var proto = location.protocol==='https:'?'wss:':'ws:';
  ws = new WebSocket(proto+'//'+location.host+'/ws');
  ws.onopen=function(){wsUp=true;$('wsState').textContent='connected';$('dotWs').className='dot on';};
  ws.onclose=function(){wsUp=false;$('wsState').textContent='disconnected';$('dotWs').className='dot off';setTimeout(connect,1500);};
  ws.onerror=function(){ws.close();};
  ws.onmessage=function(ev){
    var d;
    try{d=JSON.parse(ev.data);}catch(e){return;}
    if(d.type==='ack'||d.type==='err'){logTx(d);statusReply(d);return;}
    if(d.type==='cells'){renderCells(d);return;}
    if(d.type==='wifiscan'){renderWifiNets(d);return;}
    if(d.type==='dtc'){renderDtc(d);return;}
    render(d);
  };
}

// Text -> HTML-escaped, used for SSIDs before they go into innerHTML — SSIDs
// come straight off the air (attacker-controlled), so this is not optional
// the way it would be for a value we generated ourselves.
function escapeHtml(s){
  return String(s).replace(/[&<>"']/g,function(c){
    return {'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c];
  });
}

function logTx(d){
  var el=document.createElement('div');
  el.className=d.type;
  el.textContent='['+new Date().toLocaleTimeString()+'] '+d.msg;
  var log=$('txLog');
  log.insertBefore(el,log.firstChild);
  while(log.children.length>50) log.removeChild(log.lastChild);
}

// Routes the ack/err for the most recently issued settings command to its
// own status line (the WS reply has no cmd tag, so we track what we last sent).
var lastSettingsCmd=null;
function statusReply(d){
  if(!lastSettingsCmd)return;
  var el=$(lastSettingsCmd+'Status');
  lastSettingsCmd=null;
  if(!el)return;
  el.textContent=d.msg;
  el.className='statusline '+(d.type==='ack'?'ok':'err');
}

var lastFrameTs=0;
var writeSafe=true;
var txSafe=false;   // stricter: TX needs positive confirmation the car is parked
var lastUptimeMs=0;
function render(d){
  lastFrameTs=Date.now();
  lastUptimeMs=d.uptime_ms||0;
  syncProfile(d);
  writeSafe=!!d.write_safe;
  txSafe=!!d.tx_safe;
  applyLock();
  $('detected').textContent=d.detected||'-';
  var canLive = d.can_rx_age_ms>=0 && d.can_rx_age_ms<2000;
  $('dotVeh').className='dot '+(canLive?'on':'off');
  $('canLive').textContent=canLive?'live':'none';
  var states=['Idle','Driving','Charging','Discharging'];
  var stateTxt='-';
  if(canLive){
    stateTxt=states[d.car_state]||'Idle';
    if(d.vcm_awake===0) stateTxt='Asleep';
  }
  $('state').textContent=stateTxt;
  $('battBusNote').textContent = d.battery_bus<0?'':('— wired to bridge port '+(d.battery_bus===0?'A':'B'));
  syncWifi(d);
  $('fw').textContent=d.fw||'-';
  $('uptime').textContent=Math.floor(d.uptime_ms/1000)+'s';
  $('heap').textContent=(d.free_heap/1024).toFixed(1)+'KB';

  if(canLive){
  var soc = d.usable_soc_pct>0 ? d.usable_soc_pct : (d.soc_tenth_pct/10);  // 0 = field absent (older cars send zeros); genuine empty still shows via the 0.1% SOC
  $('soc').textContent=fmt(soc,1)+'%';
  $('socRaw').textContent='0.1% raw: '+fmt(d.soc_tenth_pct/10,1)+'%';
  $('gids').textContent=d.gids>=0?d.gids:'--';
  // GIDs is what the battery reports; Wh-per-GID is a community estimate, not a
  // Nissan-published constant (77 in Dala's Battery-Emulator, 77.5 in the
  // common diagnostic tooling, "roughly 80" in the DBC notes). Use 77.5 and
  // show the result as approximate — one decimal, leading "~" — so the page
  // never implies precision the number cannot carry.
  $('kwh').textContent=d.gids>=0?'~'+(d.gids*77.5/1000).toFixed(1)+' kWh':'';
  $('soh').textContent=d.soh_pct+'%';
  $('pv').textContent=fmt(d.pack_voltage_v,1)+' V';
  $('pi').textContent=fmt(d.pack_current_a,1)+' A';
  var pw=$('pw'); pw.textContent=fmt(d.pack_power_kw,2)+' kW';
  pw.className='val '+(d.pack_power_kw<0?'pos':(d.pack_power_kw>0?'neg':''));
  $('temp').textContent=d.temp_max_c+' / '+d.temp_avg_c+' / '+d.temp_min_c+' °C';
  $('dlim').textContent=fmt(d.max_discharge_kw,2)+' kW';
  $('clim').textContent=fmt(d.max_charge_kw,2)+' kW';
  $('relay').textContent='FS:'+d.lb_failsafe_status+' Cut:'+d.lb_relay_cut_request+' On:'+d.lb_main_relay_on;
  var dtcEl=$('dtc'); dtcEl.textContent=d.battery_dtc?('0x'+d.battery_dtc.toString(16)):'none';
  dtcEl.className='val '+(d.battery_dtc?'bad':'');

  var have380=!!d.t_380_ms, have390=!!d.t_390_ms;
  var chgKw=null;
  if(have390 && (!have380 || d.t_390_ms>=d.t_380_ms)) chgKw=d.obc_power_kw_aze0;
  else if(have380) chgKw=d.obc_power_kw_ze0;
  $('chgPower').textContent = (chgKw===null) ? '--' : fmt(chgKw,2)+' kW';
  $('evseLim').textContent = d.evse_limit_a>=0 ? fmt(d.evse_limit_a,1)+' A' : '--';
  if(have390) $('chgStatusTile').style.display='';
  var chgLabels={1:'Idle/QC',2:'Finished',4:'Charging/interrupted',8:'Idle',9:'Idle',12:'Waiting on timer'};
  $('chgStatus').textContent = have390 ? (chgLabels[d.obc_charge_status]!==undefined?chgLabels[d.obc_charge_status]:d.obc_charge_status) : '--';

  var ac=d.ac_relay, qc=d.qc_relay, chgType='--';
  if(ac===1 && qc===1) chgType='AC+DC';
  else if(ac===1) chgType='AC';
  else if(qc===1) chgType='DC';
  else if(ac!==-1 || qc!==-1) chgType='none';
  $('chgType').textContent=chgType;
  $('chgV').textContent = ac===1 ? fmt(d.ac_voltage_v,1)+' V' : (qc===1 ? fmt(d.qc_voltage_v,1)+' V' : '--');
  $('chgCurrent').textContent = (ac===1||qc===1) ? fmt(Math.abs(d.pack_current_a),1)+' A' : '--';


  $('speed').textContent=fmt(d.speed_kmh,1)+' km/h';
  var g=['P','P','R','N','D/B'];
  $('gear').textContent=g[d.gear]!==undefined?g[d.gear]:d.gear;
  $('eco').textContent=d.eco_on?'ON':'OFF';
  $('torque').textContent=fmt(d.torque_nm,1)+' Nm';
  $('invv').textContent=fmt(d.inverter_voltage_v,0)+' V';
  $('motorRpm').textContent=fmt(d.motor_rpm,0)+' rpm';
  $('motorTorque').textContent=fmt(d.motor_torque_nm,1)+' Nm';
  $('mgError').textContent = d.mg_error<0 ? '--' : (d.mg_error===0 ? 'none' : d.mg_error);
  var have55a=!!d.t_55a_ms;
  $('motorTemp').textContent = have55a ? fmt(d.motor_temp_c,1)+' °C' : '--';
  $('invTemp').textContent = have55a ? fmt(d.inverter_temp_c,1)+' °C' : '--';

  renderTable('tblA', d.frames.filter(function(f){return f.bus==='A';}));
  renderTable('tblB', d.frames.filter(function(f){return f.bus==='B';}));

  var monEl=$('monDropped');
  if(d.mon_dropped>0){
    monEl.textContent='+'+d.mon_dropped+' more IDs not shown (table full)';
    monEl.style.display='';
  } else {
    monEl.style.display='none';
  }
  } else { blankLive(); }

  $('txSend').disabled = !armed || !txSafe;
}

function blankLive(){
  $('soc').textContent='--'; $('socRaw').textContent='';
  $('gids').textContent='--'; $('kwh').textContent='';
  $('soh').textContent='--';
  $('pv').textContent='--'; $('pi').textContent='--';
  var pw=$('pw'); pw.textContent='--'; pw.className='val';
  $('temp').textContent='--';
  $('dlim').textContent='--'; $('clim').textContent='--';
  $('relay').textContent='--';
  var dtcEl=$('dtc'); dtcEl.textContent='--'; dtcEl.className='val';

  $('chgPower').textContent='--';
  $('evseLim').textContent='--';
  $('chgStatus').textContent='--';
  $('chgType').textContent='--';
  $('chgV').textContent='--';
  $('chgCurrent').textContent='--';

  $('speed').textContent='--';
  $('gear').textContent='--';
  $('eco').textContent='--';
  $('torque').textContent='--';

  $('invv').textContent='--';
  $('motorRpm').textContent='--';
  $('motorTorque').textContent='--';
  $('mgError').textContent='--';
  $('motorTemp').textContent='--';
  $('invTemp').textContent='--';

  renderTable('tblA',[]); renderTable('tblB',[]); $('monDropped').style.display='none';

  $('cellMin').textContent='--'; $('cellMinN').textContent='';
  $('cellMax').textContent='--'; $('cellMaxN').textContent='';
  $('cellAvg').textContent='--';
  $('cellSpread').textContent='--';
  $('hx').textContent='--';
  $('insul').textContent='--';
  $('t1').textContent='--'; $('t2').textContent='--'; $('t3').textContent='--'; $('t4').textContent='--';
  $('cellStatus').textContent='no live CAN traffic';
  $('cellTip').innerHTML='&nbsp;';
  var cc=$('chCells'); if(cc){var cx=cc.getContext('2d'); cx.setTransform(1,0,0,1,0,0); cx.clearRect(0,0,cc.width,cc.height);}
}

function applyLock(){
  $('lockBanner').className='lockbanner'+(writeSafe?'':' show');
  var ids=['profSel','profReboot','apPw','apPwSave','wifiSsid','wifiPw','wifiSave','rebootBtn','armSwitch','histReset'];
  ids.forEach(function(id){
    var el=$(id);
    if(!el)return;
    if(el.id==='armSwitch'){
      el.style.pointerEvents=writeSafe?'':'none';
      el.style.opacity=writeSafe?'':'.5';
    } else {
      el.disabled=!writeSafe;
    }
  });
  if(!txSafe && armed){
    armed=false;
    $('armSwitch').className='switch';
    $('armLabel').textContent='Arm transmit: OFF';
  }
  $('txSend').disabled = !armed || !txSafe;
}

var lastCells=null, hoverCell=-1;
function renderCells(d){
  lastCells=d;

  var mv=d.mv;
  if(!d.gen){
    $('cellMin').textContent='--'; $('cellMinN').textContent='';
    $('cellMax').textContent='--'; $('cellMaxN').textContent='';
    $('cellAvg').textContent='--';
    $('cellSpread').textContent='--';
  } else {
    var min=Math.min.apply(null,mv), max=Math.max.apply(null,mv);
    var minI=mv.indexOf(min), maxI=mv.indexOf(max);
    var avg=mv.reduce(function(a,b){return a+b;},0)/mv.length;
    $('cellMin').textContent=min+' mV'; $('cellMinN').textContent='cell '+(minI+1);
    $('cellMax').textContent=max+' mV'; $('cellMaxN').textContent='cell '+(maxI+1);
    $('cellAvg').textContent=avg.toFixed(1)+' mV';
    $('cellSpread').textContent=(max-min)+' mV';
  }

  var imb=(d.imb||[]).slice().sort(function(a,b){
    var wa=Math.max(Math.abs(a[1]),a[2]), wb=Math.max(Math.abs(b[1]),b[2]);
    return (wb-wa)||(b[3]-a[3]);
  });
  if(!d.gen){
    $('cellImbList').textContent='none';
    $('cellImbSevereList').textContent='none';
  } else {
    var normal=imb.filter(function(e){return e[4]<2;});  // severe-latched cells live ONLY in the 150 box
    if(!normal.length){
      $('cellImbList').textContent='none';
    } else {
      $('cellImbList').innerHTML=normal.map(function(e){
        var idx=e[0],lo=e[1],hi=e[2],hits=e[3];
        var parts=[];
        if(lo!==0)parts.push(lo);
        if(hi!==0)parts.push((hi>0?'+':'')+hi);
        return '<div>#'+(idx+1)+' '+parts.join('/')+' '+hits+'x</div>';
      }).join('');
    }
    var severe=imb.filter(function(e){return e[4]>=2;});
    if(!severe.length){
      $('cellImbSevereList').textContent='none';
    } else {
      $('cellImbSevereList').innerHTML=severe.map(function(e){
        var idx=e[0],lo=e[1],hi=e[2],hitsSevere=e[4];
        var parts=[];
        if(lo!==0)parts.push(lo);
        if(hi!==0)parts.push((hi>0?'+':'')+hi);
        return '<div>#'+(idx+1)+' '+parts.join('/')+' '+hitsSevere+'x</div>';
      }).join('');
    }
  }

  $('hx').textContent=fmt(d.hx,2)+'%';
  $('insul').textContent=d.insulation;
  var ts=d.temps||[null,null,null,null];
  ['t1','t2','t3','t4'].forEach(function(id,i){
    var v=ts[i];
    $(id).textContent=(v===null||v===undefined)?'—':v+' °C';
  });

  var statusEl=$('cellStatus');
  // paused_ext tells us WHY polling is paused: an external tool, or the
  // bridge's own post-boot hold-off. Never guess — state what the bridge says.
  var pauseNote='';
  if(d.paused){
    pauseNote = d.paused_ext
      ? ' <span class="badge">paused: external OBD tool detected</span>'
      : ' <span class="sub">starting up&hellip;</span>';
  }
  statusEl.innerHTML='polled '+d.poll_age_s+'s ago'+pauseNote;

  drawCells(d);
}

// shunts: 24 hex chars, 4 bits/char; cell n's bit lives at hex digit floor(n/4), bit (n%4).
function shuntActive(shuntsHex,n){
  var nib=parseInt(shuntsHex.charAt(Math.floor(n/4)),16)||0;
  return (nib>>(n%4))&1;
}

// Y scale: at least +/-50 mV around the pack average (the imbalance-history
// threshold). It widens once a cell is more than 40 mV from the average,
// always keeping 25% headroom past the furthest cell so its bar never
// shrinks below 10% of the height (a weak cell must stay visible). It used to
// zoom to min-10..max+10, which made a healthy 17 mV spread fill the whole height.
var CELL_HALF_MV=50;
function drawCells(d){
  var c=$('chCells'); var w=c.clientWidth||300,h=100;
  if(c.width!==w*2||c.height!==h*2){c.width=w*2;c.height=h*2;}
  var ctx=c.getContext('2d'); ctx.setTransform(2,0,0,2,0,0);
  ctx.clearRect(0,0,w,h);
  var mv=d.mv;
  if(!mv||!mv.length)return;
  var min=Math.min.apply(null,mv),max=Math.max.apply(null,mv);
  var avg=Math.round(mv.reduce(function(a,b){return a+b;},0)/mv.length);
  var half=Math.max(CELL_HALF_MV,Math.ceil(Math.max(max-avg,avg-min)*1.25));
  var lo=avg-half,hi=avg+half;
  var minI=mv.indexOf(min), maxI=mv.indexOf(max);
  var bw=w/mv.length;
  for(var i=0;i<mv.length;i++){
    var bh=Math.max(((mv[i]-lo)/(hi-lo))*h,1);
    var x=i*bw, y=h-bh;
    ctx.fillStyle = i===minI?'#ff4d4f':(i===maxI?'#2ecc71':(i===hoverCell?'#ffffff':'#3fb0ff'));
    ctx.fillRect(x+0.5,y,Math.max(bw-1,1),bh);
    if(d.shunts && shuntActive(d.shunts,i)){
      ctx.fillStyle='#f5a623';
      ctx.beginPath();
      ctx.arc(x+bw/2,h-2,1.5,0,2*Math.PI);
      ctx.fill();
    }
  }
}

function cellHoverAt(clientX){
  if(!lastCells)return;
  var c=$('chCells'); var rect=c.getBoundingClientRect();
  var idx=Math.floor((clientX-rect.left)/rect.width*lastCells.mv.length);
  if(idx<0)idx=0; if(idx>=lastCells.mv.length)idx=lastCells.mv.length-1;
  hoverCell=idx;
  $('cellTip').textContent='cell '+(idx+1)+': '+lastCells.mv[idx]+' mV';
  drawCells(lastCells);
}
// Placeholder skeleton before any data: 96 uniform dim bars so the full
// monitored layout is visible from the first page load.
function drawCellsPlaceholder(){
  var c=$('chCells'); var w=c.clientWidth||300,h=100;
  if(c.width!==w*2||c.height!==h*2){c.width=w*2;c.height=h*2;}
  var ctx=c.getContext('2d'); ctx.setTransform(2,0,0,2,0,0);
  ctx.clearRect(0,0,w,h);
  var bw=w/96;
  ctx.fillStyle='#2a3442';
  for(var i=0;i<96;i++) ctx.fillRect(i*bw+0.5,h*0.35,Math.max(bw-1,1),h*0.65);
}
drawCellsPlaceholder();

$('chCells').addEventListener('mousemove',function(ev){cellHoverAt(ev.clientX);});
$('chCells').addEventListener('mouseleave',function(){hoverCell=-1;if(lastCells)drawCells(lastCells);});
$('chCells').addEventListener('touchstart',function(ev){
  if(ev.touches&&ev.touches[0])cellHoverAt(ev.touches[0].clientX);
},{passive:true});

var sortKey={tblA:'id',tblB:'id'};
function renderTable(id,rows){
  rows.sort(function(a,b){
    var k=sortKey[id];
    if(k==='id')return a.id.localeCompare(b.id);
    return b[k]-a[k];
  });
  var tbody=$(id).querySelector('tbody');
  tbody.innerHTML='';
  rows.forEach(function(f){
    var tr=document.createElement('tr');
    tr.innerHTML='<td>'+f.id+'</td><td>'+f.hz.toFixed(1)+'</td><td>'+f.count+'</td><td>'+f.data+'</td>';
    tbody.appendChild(tr);
  });
}
document.querySelectorAll('th[data-k]').forEach(function(th){
  th.addEventListener('click',function(){
    var tbl=th.closest('table').id;
    sortKey[tbl]=th.getAttribute('data-k');
  });
});

var armed=false;
$('armSwitch').addEventListener('click',function(){
  if(!txSafe)return;
  armed=!armed;
  $('armSwitch').className='switch'+(armed?' armed':'');
  $('armLabel').textContent='Arm transmit: '+(armed?'ON':'OFF');
  $('txSend').disabled=!armed||!txSafe;
});

function updateDlc(){
  var bytes=$('txData').value.trim().split(/\s+/).filter(Boolean);
  $('txDlc').textContent='DLC: '+bytes.length;
}
$('txData').addEventListener('input',updateDlc);

$('txSend').addEventListener('click',function(){
  if(!armed||!wsUp)return;
  var idHex=$('txId').value.trim().replace(/^0x/i,'');
  var bytes=$('txData').value.trim().split(/\s+/).filter(Boolean).map(function(b){return parseInt(b,16)||0;});
  var msg={cmd:'tx',bus:$('txBus').value,id:'0x'+idHex,dlc:bytes.length,data:bytes};
  ws.send(JSON.stringify(msg));
  logTx({type:'ack',msg:'sent -> '+JSON.stringify(msg)});
});

setInterval(function(){
  if(!lastFrameTs)return;
  if(Date.now()-lastFrameTs>3000){$('dotVeh').className='dot off';$('canLive').textContent='none';$('state').textContent='-';blankLive();}
},1000);

// Profile selector: sends {"cmd":"setprofile",...} over the WS; translation
// applies after reboot.
var profBusy=false;
function syncProfile(d){
  var sel=$('profSel');
  var map={'LEAF':'leaf','e-NV200':'env200','Monitor':'monitor'};
  if(!profBusy && document.activeElement!==sel) sel.value=map[d.profile_stored]||'monitor';
  $('profActive').textContent=d.vehicle||'-';
  $('profReboot').style.display=(d.profile_stored!==d.vehicle)?'':'none';
}
// Home-WiFi status pill: "off" (no SSID configured), "joining..." (SSID set,
// not yet connected), or the IP once wifi_client has actually joined.
function syncWifi(d){
  var el=$('wifiState');
  el.className='';
  if(!d.wifi_ssid){ el.textContent='off'; return; }
  if(d.wifi_up){ el.textContent=d.wifi_ip; return; }
  if(d.wifi_status==='no_ap'){ el.textContent='network not found'; el.className='bad'; return; }
  if(d.wifi_status==='auth'){ el.textContent='wrong password?'; el.className='bad'; return; }
  el.textContent='joining…';
}
$('profSel').addEventListener('change',function(){
  if(!wsUp)return;
  profBusy=true;
  lastSettingsCmd='prof';
  ws.send(JSON.stringify({cmd:'setprofile',value:$('profSel').value}));
  setTimeout(function(){profBusy=false;},500);
});
$('profReboot').addEventListener('click',function(){
  if(!wsUp)return;
  lastSettingsCmd='reboot';
  ws.send(JSON.stringify({cmd:'reboot'}));
});
$('rebootBtn').addEventListener('click',function(){
  if(!wsUp)return;
  lastSettingsCmd='reboot';
  ws.send(JSON.stringify({cmd:'reboot'}));
});
$('apPwSave').addEventListener('click',function(){
  if(!wsUp)return;
  var pw=$('apPw').value;
  lastSettingsCmd='apPw';
  ws.send(JSON.stringify({cmd:'setappw',value:pw}));
  $('apPw').value='';
});
$('histReset').addEventListener('click',function(){
  if(!wsUp)return;
  if(!confirm('Reset cell imbalance history? This cannot be undone.'))return;
  ws.send(JSON.stringify({cmd:'resethistory'}));
});

// Scan-and-pick state for the Home WiFi field. wifiSelectedSsid is the SSID
// clicked from the last scan's results; wifiManual overrides it once the
// user opts into the hidden-network text field. Whichever happened most
// recently is what Save actually sends — see updateWifiSelLabel().
var wifiSelectedSsid=null, wifiManual=false, wifiScanTimeout=null;

function updateWifiSelLabel(){
  var ssid = wifiManual ? $('wifiSsid').value : wifiSelectedSsid;
  $('wifiSelLabel').textContent = ssid ? ('Will save: '+ssid) : 'No network selected';
}

// Renders a {"type":"wifiscan","nets":[{"ssid","rssi","sec"},...]} message.
// Server already dedupes/sorts/caps; this just draws rows and wires clicks.
function renderWifiNets(d){
  clearTimeout(wifiScanTimeout);
  wifiScanTimeout=null;
  $('wifiScanBtn').disabled=false;
  $('wifiScanBtn').textContent='Scan';
  var list=$('wifiNets');
  list.innerHTML='';
  if(!d.nets || !d.nets.length){
    list.innerHTML='<div class="netempty">No networks found.</div>';
    return;
  }
  d.nets.forEach(function(net){
    var row=document.createElement('div');
    row.className='netrow';
    var sigClass = net.rssi>-60?'strong':(net.rssi>-75?'ok':'weak');
    row.innerHTML='<span class="ssid">'+(net.sec?'&#128274; ':'')+escapeHtml(net.ssid)+
                  '</span><span class="sig '+sigClass+'">'+net.rssi+' dBm</span>';
    row.addEventListener('click',function(){
      var sib=list.children;
      for(var i=0;i<sib.length;i++) sib[i].classList.remove('sel');
      row.classList.add('sel');
      wifiSelectedSsid=net.ssid;
      wifiManual=false;
      $('wifiManualRow').style.display='none';
      $('wifiSsid').value='';
      updateWifiSelLabel();
    });
    list.appendChild(row);
  });
}

$('wifiScanBtn').addEventListener('click',function(){
  if(!wsUp)return;
  $('wifiScanBtn').disabled=true;
  $('wifiScanBtn').textContent='scanning…';
  ws.send(JSON.stringify({cmd:'wifiscan'}));
  // Belt-and-braces re-enable in case the result never arrives (e.g. the
  // scan itself failed core-side and the reply got lost) — the button must
  // never get stuck disabled.
  wifiScanTimeout=setTimeout(function(){
    $('wifiScanBtn').disabled=false;
    $('wifiScanBtn').textContent='Scan';
  },15000);
});

$('wifiManualToggle').addEventListener('click',function(){
  wifiManual=true;
  wifiSelectedSsid=null;
  var sib=$('wifiNets').children;
  for(var i=0;i<sib.length;i++) sib[i].classList.remove('sel');
  $('wifiManualRow').style.display='';
  $('wifiSsid').focus();
  updateWifiSelLabel();
});
$('wifiSsid').addEventListener('input',function(){ if(wifiManual) updateWifiSelLabel(); });

$('wifiSave').addEventListener('click',function(){
  if(!wsUp)return;
  var ssid = wifiManual ? $('wifiSsid').value : (wifiSelectedSsid||'');
  var pw=$('wifiPw').value;
  lastSettingsCmd='wifi';
  ws.send(JSON.stringify({cmd:'setwifi',ssid:ssid,password:pw}));
  $('wifiPw').value='';
});

// DTC decode: b0 hi 2 bits = letter (P/C/B/U), next 2 bits + b1 = the 4-digit
// code, e.g. 0x31,0x8D -> 'P318D'.
function decodeDtc(c){
  var letter=['P','C','B','U'][c[0]>>6];
  var s=letter+((c[0]>>4)&3).toString()+(c[0]&0xF).toString(16).toUpperCase()
    +(c[1]<16?'0':'')+c[1].toString(16).toUpperCase();
  return s;
}

var dtcStatusLabel={0:'unknown',1:'scanning…',2:'OK',3:'faults',4:'no response',5:'clearing…'};
var dtcStatusClass={2:'pos',3:'neg',4:'sub'};  // green/amber/gray; 5 (clearing) unstyled
function renderDtc(d){
  $('dtcScan').disabled=!!d.scanning;
  $('dtcClearAll').disabled=!!d.scanning;
  if(d.err){
    $('dtcStatus').textContent=d.err;
    $('dtcStatus').className='statusline err';
  } else if(!d.scanning && lastSettingsCmd!=='dtc'){
    $('dtcStatus').textContent='';
    $('dtcStatus').className='statusline';
  }

  var list=$('dtcList');
  list.innerHTML='';
  (d.ecus||[]).forEach(function(e,i){
    var row=document.createElement('div');
    row.className='field';
    var cls=dtcStatusClass[e.status]||'';
    var label=dtcStatusLabel[e.status]||e.status;
    if(e.status===3) label=e.dtcs.length+' fault'+(e.dtcs.length===1?'':'s');
    var html='<b>'+e.name+'</b> <span class="sub">'+e.req+'</span> '
      +'<span class="'+cls+'">'+label+'</span>'
      +' <span class="sub">clear '+(e.verified?'verified':'unproven')+'</span>';
    if(e.clear) html+=' <span class="sub">'+e.clear+'</span>';
    if(e.status===3){
      html+=' <button data-ecu="'+i+'" class="dtcClearOne">Clear</button>';
    }
    if(e.dtcs && e.dtcs.length){
      html+='<div class="sub">'+e.dtcs.map(function(c){
        return decodeDtc(c)+' (raw '+c[0].toString(16)+' '+c[1].toString(16)+' '+c[2].toString(16)+', st='+c[3].toString(16)+')';
      }).join('<br>')+'</div>';
    }
    row.innerHTML=html;
    list.appendChild(row);
  });
  list.querySelectorAll('.dtcClearOne').forEach(function(btn){
    btn.addEventListener('click',function(){
      if(!wsUp)return;
      lastSettingsCmd='dtc';
      ws.send(JSON.stringify({cmd:'dtcclear',ecu:parseInt(btn.getAttribute('data-ecu'),10)}));
    });
  });
}
$('dtcScan').addEventListener('click',function(){
  if(!wsUp)return;
  lastSettingsCmd='dtc';
  $('dtcStatus').textContent='scanning...';
  $('dtcStatus').className='statusline';
  ws.send(JSON.stringify({cmd:'dtcscan'}));
});
$('dtcClearAll').addEventListener('click',function(){
  if(!wsUp)return;
  lastSettingsCmd='dtc';
  ws.send(JSON.stringify({cmd:'dtcclearall'}));
});

connect();
</script>
</body></html>
)rawliteral";
