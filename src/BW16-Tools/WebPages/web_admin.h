#ifndef WEB_ADMIN_H
#define WEB_ADMIN_H

// Tabbed Web UI: Home + Custom SSID Beacon + Handshake Capture
const char WEB_ADMIN_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>BW16 Web UI</title>
  <style>
    *{margin:0;padding:0;box-sizing:border-box}
    body{font-family:Arial,Helvetica,sans-serif;background:#f5f6f8;color:#222;padding:16px}
    .shell{max-width:800px;margin:0 auto;background:#fff;border:1px solid #e8e8e8;border-radius:10px;box-shadow:0 2px 8px rgba(0,0,0,.06);overflow:hidden}
    .brand{padding:16px 18px;border-bottom:1px solid #eee;background:linear-gradient(180deg,#4caf50,#45a049);color:#fff}
    .brand h1{font-size:18px;margin:0}
    .tabs{display:flex;gap:0;border-bottom:1px solid #eee;background:#fafafa}
    .tab{flex:1;text-align:center;padding:12px 10px;cursor:pointer;font-weight:600;color:#555}
    .tab.active{background:#fff;border-bottom:2px solid #4caf50;color:#2e7d32}
    .page{display:none;padding:16px}
    .page.active{display:block}
    h2{font-size:16px;margin-bottom:8px;color:#333;display:flex;flex-wrap:nowrap;justify-content:center}
    p{margin:8px 0;color:#555;line-height:1.5}
    .card{border:1px solid #eee;border-radius:8px;padding:12px;background:#fafafa}
    #HomeCard{display:flex;justify-content:center;flex-wrap:wrap}
    label{display:block;color:#000;font-size:14px;margin-top:6px}
    input[type=text]{width:100%;padding:10px;margin:6px 0;border:1px solid #ccc;border-radius:6px}
    .row{margin-top:8px;text-align:center}
    .btn{padding:10px 14px;border:0;border-radius:6px;color:#fff;cursor:pointer;margin-right:8px;display:inline-block}
    .btn-danger{background:#f44336}
    .btn-warning{background:#ff9800}
    .status{margin-top:10px;padding:10px;border-radius:6px;background:#e8f5e9;border:1px solid #4caf50;color:#2e7d32;text-align:center}
    .muted{color:#777;font-size:12px;margin-top:8px}
    .radio-row{text-align:center;margin: 20px;}
    .radio-row>label{display:inline-block;margin-right:12px}
    .muted{text-align:center}
    #mode-help,#mode-help:visited{color:orange}
    footer{padding:12px;text-align:center;color:#999;border-top:1px solid #eee;font-size:12px}
    @media screen and (max-width: 800px) {#ap-select{max-width: 300px;}}
    /* Start-capture loading spinner */
    .spinner{display:none;width:16px;height:16px;border:2px solid #ccc;border-top-color:#4caf50;border-radius:50%;animation:spin 0.8s linear infinite;margin-left:8px;vertical-align:middle}
    @keyframes spin{to{transform:rotate(360deg)}}
    .btn-primary{background:#2196f3}
    table.net{width:100%;border-collapse:collapse;font-size:12px}
    table.net th,table.net td{padding:6px 4px;border-bottom:1px solid #eee;text-align:left;word-break:break-all}
    table.net th{color:#666;font-weight:600}
    .net-ssid{font-weight:600;color:#222}
    .net-sub{color:#888;font-size:11px}
  </style>
  <script>
    function $(id){return document.getElementById(id)}
    function setActive(idx){
      const tabs=document.querySelectorAll('.tab');
      const pages=document.querySelectorAll('.page');
      tabs.forEach((t,i)=>t.classList.toggle('active', i===idx));
      pages.forEach((p,i)=>p.classList.toggle('active', i===idx));
    }
    function show(msg,type){
      const d=document.createElement('div');
      d.textContent=msg; d.className='toast';
      d.style.cssText='position:fixed;left:50%;top:16px;transform:translateX(-50%);background:'+(type==='success'?'#4caf50':'#f44336')+';color:#fff;padding:8px 12px;border-radius:6px;box-shadow:0 4px 10px rgba(0,0,0,.2);z-index:9999;';
      document.body.appendChild(d); setTimeout(()=>d.remove(),2000);
    }
    function refresh(){
      try{ fetch('/status').then(()=>{}).catch(()=>{});}catch(e){}
    }
    function startCustom(){
      const ssid=$('ssid').value.trim(); if(!ssid){show('请输入SSID');return}
      if(!confirm('点击确定将提交攻击请求，同时会关闭当前接入点。停止Web UI可结束攻击')) return;
      const band=document.querySelector('input[name="band"]:checked').value;
      const body=withDur('ssid='+encodeURIComponent(ssid)+'&band='+encodeURIComponent(band));
      try { fetch('/custom-beacon',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body}); } catch(e) {}
      show('已开始攻击，将断开此接入点连接！');
    }
    function stopAll(){
      fetch('/stop',{method:'POST'}).then(r=>r.json()).then(()=>{ show('已停止','success'); })
        .catch(()=>show('请求失败'))
    }
    function startScan(){
      if(!confirm('将短暂关闭AP进行扫描，期间会断开连接，完成后会自动恢复。是否继续？')) return;
      $('scan-status').textContent = '正在扫描...';
      fetch('/handshake/scan',{method:'POST'})
        .then(()=>{ pollScanStatus(); })
        .catch(()=>show('扫描启动失败'))
    }
    function pollScanStatus(){
      fetch('/handshake/scan-status').then(r=>r.json()).then(st=>{
        if(st.done){ loadOptions(); $('scan-status').textContent = '已完成'; }
        else setTimeout(pollScanStatus, 1500);
      }).catch(()=>setTimeout(pollScanStatus, 2000));
    }
    function loadOptions(){
      fetch('/handshake/options').then(r=>r.text()).then(html=>{
        const sel=$('ap-select');
        sel.innerHTML = html;
        if(sel.options && sel.options.length>0){ sel.selectedIndex = 0; }
      });
    }
    function selectNetwork(bssid){
      fetch('/handshake/select?bssid='+encodeURIComponent(bssid),{method:'POST'}).then(()=>{
        show('已选择网络','success');
        document.getElementById('selected-network').style.display = 'block';
      }).catch(()=>show('选择失败'))
    }
    function startHandshake(){
      const sel=$('ap-select');
      const bssid = sel && sel.value ? sel.value.trim() : '';
      if(!bssid){ show('请先选择一个目标AP'); return; }
      const modeEl = document.querySelector('input[name="capmode"]:checked');
      const mode = modeEl ? modeEl.value : 'active';
      
      // 显示使用说明确认对话框
      const confirmMsg = '⬇使用说明⬇\n\n' +
        '启动抓包后Web UI可能会断开连接，抓包时BW16-Kit LED熄灭，抓包完成后绿色LED重新亮起，可重新连接并访问Web UI下载握手包。\n\n' +
        '⚠注意：重启设备或Web UI将丢失已抓到的握手包，请及时保存！\n\n抓包过程无法中断，停止抓包请直接按下RST重启设备' +
        '是否确认开始抓包？';
      
      if(!confirm(confirmMsg)) return;
      
      const body = 'bssid='+encodeURIComponent(bssid);
      // 显示加载动画并临时禁用按钮，直到抓包真正开始
      const spinner = $('start-loading');
      const startBtn = event && event.target && event.target.closest('button') ? event.target.closest('button') : null;
      if (spinner) spinner.style.display = 'inline-block';
      if (startBtn) startBtn.disabled = true;
      fetch('/handshake/select',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body})
        .then(()=>{
          const body2 = 'mode='+encodeURIComponent(mode);
          return fetch('/handshake/capture',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body: body2});
        })
        .then(()=>{
          show('开始抓包','success');
          document.getElementById('handshake-status').style.display = 'block';
          if (spinner) spinner.style.display = 'none';
          if (startBtn) startBtn.disabled = false;
          setTimeout(checkHandshakeStatus, 1500);
        })
        .catch(()=>{ if (spinner) spinner.style.display = 'none'; if (startBtn) startBtn.disabled = false; show('启动失败'); })
    }
    function stopHandshake(){
      fetch('/handshake/stop',{method:'POST'}).then(()=>{
        show('已停止抓包','success');
        document.getElementById('handshake-status').style.display = 'none';
      }).catch(()=>show('停止失败'))
    }
    function checkHandshakeStatus(){
      fetch('/handshake/status').then(r=>r.json()).then(data=>{
        const hs = $('handshake-status');
        const dl = $('pcap-download');
        const saved = $('saved-section');
        const savedInfo = $('saved-info');
        const savedEmpty = $('saved-empty');
        const savedCounts = $('saved-counts');
        const savedTime = $('saved-time');
        if(data.justCaptured){
          alert('已抓取到握手包！');
          // 清除justCaptured标志由后端在下一次状态查询后自然消失（或删除时消失）
          location.reload();
          return;
        }
        if(data.captured){ hs.style.display='none'; dl.style.display='block'; }
        else if(data.running){ hs.style.display='block'; dl.style.display='none'; setTimeout(checkHandshakeStatus, 2000); }
        else { hs.style.display='none'; dl.style.display='none'; }
        // 更新保存区
        if(data.pcapSize && data.pcapSize>0){
          saved.style.display='block'; savedEmpty.style.display='none'; savedInfo.style.display='block';
          savedCounts.textContent = 'Handshake Count: '+data.hsCount+'/4, Management Frames: '+data.mgmtCount+'/10';
          savedTime.textContent = '抓取时间(ms): '+data.ts;
        } else {
          saved.style.display='block'; savedInfo.style.display='none'; savedEmpty.style.display='block';
        }
      }).catch(()=>{})
    }
    function deleteSaved(){
      if(!confirm('确定删除已保存的握手包及统计数据？')) return;
      fetch('/handshake/delete',{method:'POST'}).then(()=>{ show('已删除','success'); location.reload(); })
        .catch(()=>show('删除失败'))
    }
    // ===== 无屏 Web 控制台 =====
    let scanRetry = 0;
    function escHtml(s){
      return String(s).replace(/[&<>"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
    }
    function scanWifi(){
      const st=$('scan-status');
      st.textContent='正在扫描，AP 将短暂断开...';
      scanRetry=0;
      fetch('/api/scan',{method:'POST'})
        .then(r=>r.json()).then(d=>{
          if(d && d.ok===false){ st.textContent='当前有攻击正在运行，请先停止攻击再扫描'; return; }
          pollNetworks();
        }).catch(()=>pollNetworks());
    }
    function pollNetworks(){
      scanRetry++;
      fetch('/api/networks').then(r=>r.json()).then(d=>{
        if(d.scanning || (scanRetry<=3 && !d.done)){
          $('scan-status').textContent='正在扫描...（'+scanRetry+'）';
          setTimeout(pollNetworks,1200);
          return;
        }
        renderNetworks(d.networks||[]);
        $('scan-status').textContent='扫描完成，共 '+(d.count||0)+' 个 AP';
      }).catch(()=>{
        if(scanRetry<40){
          $('scan-status').textContent='等待 AP 恢复并重连...（'+scanRetry+'）';
          setTimeout(pollNetworks,1500);
        } else {
          $('scan-status').textContent='AP 恢复超时，请手动重连 WiFi 后刷新页面';
        }
      });
    }
    function renderNetworks(list){
      const box=$('net-list');
      if(!list.length){ box.innerHTML='<div class="muted">未发现 AP</div>'; return; }
      let html='<div style="overflow-x:auto;"><table class="net"><tr><th></th><th>SSID / BSSID</th><th>CH</th><th>RSSI</th></tr>';
      for(const n of list){
        const ssid=n.ssid?escHtml(n.ssid):'<span class="muted">&lt;隐藏&gt;</span>';
        html+='<tr><td><input type="checkbox" class="ap-chk" value="'+n.i+'" onchange="updateSelectedCount()"></td>'+
          '<td><div class="net-ssid">'+ssid+'</div><div class="net-sub">'+escHtml(n.bssid)+'</div></td>'+
          '<td>'+n.ch+'</td><td>'+n.rssi+'</td></tr>';
      }
      html+='</table></div>';
      box.innerHTML=html;
      updateSelectedCount();
    }
    function updateSelectedCount(){
      const n=document.querySelectorAll('.ap-chk:checked').length;
      $('selected-count').textContent='已选 '+n+' 个';
    }
    function checkedIdx(){
      return Array.from(document.querySelectorAll('.ap-chk:checked')).map(el=>el.value).join(',');
    }
    function taskDur(){ const el=$('task-duration'); return el && el.value!=='' ? el.value : '30'; }
    function withDur(body){ return withDurRaw(body)+'duration='+encodeURIComponent(taskDur()); }
    function withDurRaw(body){ return body ? body+'&' : ''; }
    function postApi(url,body,okMsg){
      return fetch(url,{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:body||''})
        .then(r=>r.json()).then(d=>{
          if(d && (d.ok===true || d.success===true)){ show(okMsg||'已启动','success'); pollStatus(); return d; }
          show('操作失败: '+((d&&(d.error||d.message))||'unknown'));
          return d;
        }).catch(()=>{ show('请求失败'); return null; });
    }
    function startDeauth(){
      const checked=checkedIdx();
      if(!checked){ show('请先勾选至少一个目标 AP'); return; }
      const mode=$('deauth-mode').value;
      postApi('/api/deauth/start',withDur('idx='+encodeURIComponent(checked)+'&mode='+encodeURIComponent(mode)),'解认证攻击已启动');
    }
    function startBeaconMode(){
      const mode=$('beacon-mode').value, band=$('beacon-band').value, checked=checkedIdx();
      if((mode==='clone'||mode==='stable') && !checked){ show('请先勾选至少一个目标 AP'); return; }
      postApi('/api/beacon/start',withDur('idx='+encodeURIComponent(checked)+'&mode='+encodeURIComponent(mode)+'&band='+encodeURIComponent(band)),'信标攻击已启动');
    }
    function startJammer(){
      const checked=checkedIdx();
      if(!checked){ show('请先勾选目标 AP'); return; }
      postApi('/api/jammer/start',withDur('idx='+encodeURIComponent(checked)),'连接干扰已启动');
    }
    function startTamper(){
      const checked=checkedIdx();
      if(!checked){ show('请先勾选目标 AP'); return; }
      if(!confirm('此功能可能导致附近部分设备网卡异常，请谨慎使用！确定继续？')) return;
      postApi('/api/tamper/start',withDur('idx='+encodeURIComponent(checked)),'广播黑洞已启动');
    }
    function startFlood(){
      const checked=checkedIdx();
      if(!checked){ show('请先勾选目标 AP'); return; }
      postApi('/api/flood/start',withDur('idx='+encodeURIComponent(checked)),'AP洪水攻击已启动');
    }
    let deepScanRetry=0;
    function startDeepScan(){
      if(!confirm('深度扫描会关闭AP较长时间（约1~3分钟），完成后自动恢复，是否继续？')) return;
      $('deepscan-status').textContent='深度扫描中... AP 即将断开';
      deepScanRetry=0;
      fetch('/api/deepscan',{method:'POST'}).then(r=>r.json()).then(d=>{
        if(d && d.ok===false){ $('deepscan-status').textContent='启动失败: '+(d.error||''); return; }
        pollDeepScan();
      }).catch(()=>{ pollDeepScan(); });
    }
    function pollDeepScan(){
      deepScanRetry++;
      fetch('/api/networks').then(r=>r.json()).then(d=>{
        if(d.deepScanning || d.scanning || (!d.done && deepScanRetry<200)){
          $('deepscan-status').textContent='深度扫描中...（'+deepScanRetry+'）';
          setTimeout(pollDeepScan,1500); return;
        }
        renderNetworks(d.networks||[]);
        $('deepscan-status').textContent='深度扫描完成，共 '+(d.count||0)+' 个 AP';
      }).catch(()=>{
        if(deepScanRetry<200){ $('deepscan-status').textContent='等待 AP 恢复并重连...（'+deepScanRetry+'）'; setTimeout(pollDeepScan,1500); }
        else $('deepscan-status').textContent='等待超时，请手动重连 WiFi 后刷新页面';
      });
    }
    function startDetect(){ postApi('/api/detect/start',withDur(''),'攻击帧检测已启动'); }
    function stopDetect(){ postApi('/api/detect/stop','','检测已停止'); }
    function detectGroup(){ postApi('/api/detect/group','','已切换信道组'); }
    function startMonitor(){ postApi('/api/monitor/start',withDur(''),'监视器已启动'); }
    function stopMonitor(){ postApi('/api/monitor/stop','','监视器已停止'); }
    function monitorChannel(dir){ postApi('/api/monitor/channel','dir='+encodeURIComponent(dir),'已切换信道'); }
    function startPhishing(){
      const style=$('phish-style').value;
      if(!confirm('启动钓鱼后 AP 将变为目标热点名称（开放网络），当前控制台连接会断开。\n确定启动？')) return;
      postApi('/api/phishing/start','idx='+encodeURIComponent(checkedIdx())+'&style='+encodeURIComponent(style),'钓鱼模式启动中，AP 即将切换');
    }
    function startQuickCapture(){
      const checked=checkedIdx();
      if(!checked){ show('请先勾选目标 AP'); return; }
      const first=checked.split(',')[0];
      const mode=$('qc-mode').value;
      postApi('/api/quickcapture/start',withDur('idx='+encodeURIComponent(first)+'&mode='+encodeURIComponent(mode)),'快速抓包已启动');
    }
    function startBle(){
      postApi('/api/ble/start',withDur('kind='+encodeURIComponent($('ble-kind').value)),'蓝牙信标已启动');
    }
    function startBlePopup(){
      postApi('/api/ble/start',withDur('kind='+encodeURIComponent($('ble-popup-kind').value)),'蓝牙弹窗已启动');
    }
    function drawMonitorChart(hist){
      const c=$('monitor-chart'); if(!c) return;
      const ctx=c.getContext('2d'), w=c.width, h=c.height;
      ctx.clearRect(0,0,w,h);
      let max=1; for(const v of hist) if(v>max) max=v;
      const n=hist.length||1, bw=Math.max(1, Math.floor(w/n));
      ctx.fillStyle='#4caf50';
      for(let i=0;i<n;i++){
        const v=hist[i]; if(!v) continue;
        const bh=Math.max(1, Math.round(v/max*(h-16)));
        ctx.fillRect(i*bw, h-bh, Math.max(1,bw-1), bh);
      }
      ctx.fillStyle='#999'; ctx.font='11px Arial'; ctx.fillText('max '+max+' packets/0.5s', 4, 12);
    }
    function renderLocText(d){
      let name=(d.province||'')+(d.city && d.city!==d.province ? (' '+d.city) : '');
      if(!name) name=(d.city||d.province||'未知位置');
      let s='约 '+name;
      if(d.adcode) s+=' · adcode '+d.adcode;
      if(d.lng && d.lat) s+=' · 中心 '+Number(d.lng).toFixed(5)+','+Number(d.lat).toFixed(5);
      if(d.ip) s+=' · IP '+d.ip;
      return s;
    }
    function locateDevice(){
      const keyEl=$('amap-key');
      const key=keyEl?keyEl.value.trim():'';
      if(key){ try{ localStorage.setItem('bw16_amap_key',key); }catch(e){} }
      const st=$('loc-status');
      if(st) st.textContent='正在获取位置...';
      fetch('/api/locate',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'key='+encodeURIComponent(key)})
        .then(r=>r.json()).then(d=>{
          if(!st) return;
          if(d.ok){
            st.textContent='定位成功：'+renderLocText(d)+' · 更新 '+new Date().toLocaleTimeString();
          } else {
            const map={no_key:'未配置高德 API Key',not_sta:'设备当前未处于 STA 联网模式',busy:'当前有任务运行，请先停止',not_connected:'设备未连接网络',connect_failed:'连接高德服务器失败',bad_response:'高德返回数据异常'};
            st.textContent='定位失败：'+(map[d.error]||d.error||d.info||'未知错误');
          }
        }).catch(()=>{ if(st) st.textContent='定位请求失败'; });
    }
    function pollStatus(){
      fetch('/api/status').then(r=>r.json()).then(d=>{
        const na=$('net-addr');
        if(na && d.ip){
          na.textContent='访问地址：http://'+d.ip+'（'+(d.staMode?('已连接 WiFi: '+d.wifiSsid):'AP 热点')+'）'+(d.bleIpAdv?(' · BLE 广播名 BW16-'+d.ip):'');
        }
        const box=$('attack-status');
        if(box){
          box.style.display='block';
          if(d.task && d.task!=='idle'){
            box.textContent='⚡ 当前任务: '+d.task+' · 已选目标 '+d.selectedCount+' 个';
          } else if(d.attacking){
            box.textContent='⚡ Deauth 攻击中 · 模式 '+d.mode+' · 已发包 '+d.packets+' · 目标 '+d.selectedCount+' 个';
          } else if(d.captureRunning){
            box.textContent='📥 抓包进行中...';
          } else if(d.phishing){
            box.textContent='🎣 钓鱼模式运行中';
          } else {
            box.textContent='状态：空闲';
          }
        }
        const db=$('detect-status');
        if(db){
          if(d.detectRunning){
            let s='监听中 · 信道组 '+d.detectGroup+' · 当前信道 '+d.detectChannel+' · Deauth '+d.detectDeauth+' · Disassoc '+d.detectDisassoc+' · 总计 '+(d.detectDeauth+d.detectDisassoc);
            const list=d.detectSuspects||[];
            if(list.length){
              s+='<table class="net"><tr><th>SSID / BSSID</th><th>Deauth</th><th>Disassoc</th></tr>';
              for(const x of list){
                s+='<tr><td>'+(x.ssid?escHtml(x.ssid):escHtml(x.bssid))+'<div class="net-sub">'+escHtml(x.bssid)+'</div></td><td>'+x.deauth+'</td><td>'+x.disassoc+'</td></tr>';
              }
              s+='</table>';
            } else s+='<div class="muted">暂无记录</div>';
            db.innerHTML=s;
          } else {
            db.innerHTML='未运行'+((d.detectDeauth||d.detectDisassoc)?(' · 上次统计 Deauth '+d.detectDeauth+' / Disassoc '+d.detectDisassoc+'（可疑 '+(d.detectSuspects||[]).length+'）'):'');
          }
        }
        const mb=$('monitor-status');
        if(mb){
          if(d.monitorRunning){
            mb.textContent='监听中 · 信道 '+d.monitorChannel+' ('+d.monitorBand+') · 总包数 '+d.monitorTotal+' · 当前窗口 '+d.monitorCurrent;
            drawMonitorChart(d.monitorHistory||[]);
          } else { mb.textContent='未运行'; }
        }
        const loc=$('loc-status');
        if(loc && d.locOk && d.locProvince){
          loc.textContent='约 '+(d.locProvince||'')+(d.locCity && d.locCity!==d.locProvince ? (' '+d.locCity) : '')+(d.locAdcode?(' · adcode '+d.locAdcode):'')+(d.locLng?(' · 中心 '+Number(d.locLng).toFixed(5)+','+Number(d.locLat).toFixed(5)):'');
        }
        const qb=$('qc-status');
        if(qb){
          if(d.captureCompleted){
            qb.innerHTML='抓包完成 · 握手帧 '+d.captureHs+'/4 · 管理帧 '+d.captureMgmt+'/10 · 文件 '+d.capturePcap+'B · <a href="/capture/download">下载PCAP</a>';
          } else if(d.captureRunning){
            qb.textContent='抓包中... 握手帧 '+d.captureHs+'/4 · 管理帧 '+d.captureMgmt+'/10 · 已用 '+d.captureElapsed+'s';
          } else {
            qb.textContent='未抓包';
          }
        }
      }).catch(()=>{});
    }
    function pollAttackStatus(){ pollStatus(); }
    function downloadPcap(){
      const a=document.createElement('a');
      a.href='/handshake/download';
      a.download='capture.pcap';
      document.body.appendChild(a);
      a.click();
      a.remove();
    }
    function showModeHelp(){
      alert('被动模式仅抓包不干扰连接，抓取速度较慢但抓到的握手包有效率为99%。\n\n主动模式在抓包同时发送解除认证帧干扰连接，可以更快抓取握手包但可能会将错误的管理帧当成握手帧导致握手包不完全有效，经测试部分环境可能会抓到无效包\n\n高效模式在抓包时不会发送管理帧但每隔一段时间会暂停抓包突发解除认证帧干扰连接随后继续抓包，抓包有效率>90%，成功率较高同时很少会抓到无效包。但由于更保守的检测逻辑，部分环境下可能抓不到握手包或要等待很久\n\n使用建议：\n优先尝试主动模式，如果出现误判（启动后固定一秒左右抓到握手包）则尝试高效模式或被动模式，如果需要确保抓到的握手包99%有效则使用被动模式。\n\n小提示：\n为了降低干扰，主动模式和高效模式的解除认证采用先STA学习后针对性发送管理帧，通常对移动端设备会更有效\n\n握手包有效性判断：\n1.Handshake Count应为4/4，如果为0/4或2/4等则表示没有抓到完整握手帧，可能是长时间未抓到触发了超时机制，通常此类握手包无效，请重新抓包\n2.如果启动抓包后一秒左右就提示抓包完成可能是管理帧过滤没有生效，即便Handshake Count为4/4此握手包也有可能无效，建议重新抓包，如果多次复现请尝试更换抓包模式\n提示抓包完成但没有抓到握手包：抓到了无效包被自动过滤了，请重新抓包。');
    }
    document.addEventListener('DOMContentLoaded', ()=>{
      setActive(0);
      refresh(); setInterval(refresh,2000);
      // 仅加载现有列表，不自动触发扫描，避免刚连接即断开
      loadOptions();
      // 初始化保存区与状态轮询
      checkHandshakeStatus();
      // 控制台：加载启动时扫描到的 AP 列表并轮询攻击状态
      fetch('/api/networks').then(r=>r.json()).then(d=>{
        if(d && d.networks && d.networks.length) renderNetworks(d.networks);
      }).catch(()=>{});
      pollAttackStatus();
      setInterval(pollAttackStatus,1000);
      const amapKeyEl=$('amap-key');
      if(amapKeyEl){ try{ const k=localStorage.getItem('bw16_amap_key'); if(k) amapKeyEl.value=k; }catch(e){} }
    });
  </script>
</head>
<body>
  <div class="shell">
    <div class="brand"><h1>😽 BW16 Tools · Web UI</h1></div>
    <div class="tabs">
      <div class="tab active" onclick="setActive(0)">控制台</div>
      <div class="tab" onclick="setActive(1)">信标帧攻击</div>
      <div class="tab" onclick="setActive(2)">握手抓包</div>
      <div class="tab" onclick="setActive(3)">关于</div>
    </div>
    <div class="page active" id="page-console">
      <h2>🎮 Web 控制台</h2>
      <div class="card">
        <div class="status" id="net-addr">访问地址：http://192.168.1.1</div>
        <div class="muted">默认使用 STA 模式连接路由器 WiFi，并通过 BLE 设备名「BW16-本机IP」广播地址；连接失败时回退为 AP 热点</div>
        <div class="row" style="margin-top:12px;">
          <button class="btn btn-primary" onclick="scanWifi()">🔍 扫描 WiFi</button>
          <button class="btn btn-danger" onclick="stopAll()">🛑 停止全部</button>
        </div>
        <div class="row" style="margin-top:10px;">
          <label style="display:inline-block;margin:0 6px 0 0;">自动停止(秒)</label>
          <input id="task-duration" type="number" min="0" max="3600" value="30" style="width:90px;padding:6px;border:1px solid #ccc;border-radius:6px;">
          <span class="muted">0=不限</span>
        </div>
        <div class="muted">STA 模式下切换信道的攻击会短暂断开本页，到达设定时间后会自动停止并恢复连接</div>
        <div id="scan-status" class="muted" style="margin-top:8px;">尚未扫描</div>
        <div id="attack-status" class="status" style="display:none; margin-top:10px;"></div>
      </div>
      <div class="card" style="margin-top:12px;">
        <div style="font-weight:600;margin-bottom:8px;">📍 设备粗定位（高德 IP 定位）</div>
        <div class="muted" style="margin-bottom:6px;">STA 联网后由高德 IP 定位接口返回设备所在省市区；需高德「Web 服务」API Key，可填写在下方或配置 amap_config.h</div>
        <div class="row" style="text-align:left;">
          <input id="amap-key" type="text" placeholder="高德 Web 服务 API Key（可选）" style="width:230px;display:inline-block;margin:0 8px 0 0;padding:8px;">
          <button class="btn btn-primary" onclick="locateDevice()">获取位置</button>
        </div>
        <div id="loc-status" class="muted" style="margin-top:8px;">尚未定位</div>
      </div>
      <div class="card" style="margin-top:12px;">
        <div style="display:flex;justify-content:space-between;align-items:center;margin-bottom:8px;">
          <span style="font-weight:600;">🎯 选择目标 AP（各功能共用勾选）</span>
          <span id="selected-count" class="muted">已选 0 个</span>
        </div>
        <div id="net-list" class="muted">点击“扫描 WiFi”获取列表</div>
        <div class="muted">提示：扫描期间本 AP 会短暂关闭约 3~5 秒，完成后自动恢复连接并刷新列表。</div>
      </div>

      <div class="card" style="margin-top:12px;">
        <div style="font-weight:600;margin-bottom:8px;">⚡ 常规攻击</div>
        <label>攻击模式</label>
        <select id="deauth-mode" style="width:100%;padding:8px;">
          <option value="single">单一攻击</option>
          <option value="multi">多重攻击</option>
          <option value="stable_multi">稳定自动多重攻击</option>
          <option value="auto_single">自动单一攻击</option>
          <option value="auto_multi">自动多重攻击</option>
          <option value="all">全网攻击（全部扫描结果）</option>
          <option value="beacon_deauth">信标帧+解除认证</option>
        </select>
        <div class="row">
          <button class="btn btn-danger" onclick="startDeauth()">开始攻击</button>
          <button class="btn btn-warning" onclick="stopAll()">停止</button>
        </div>
      </div>

      <div class="card" style="margin-top:12px;">
        <div style="font-weight:600;margin-bottom:8px;">📡 信标帧攻击</div>
        <label>模式</label>
        <select id="beacon-mode" style="width:100%;padding:8px;">
          <option value="clone">克隆已选AP（暴力）</option>
          <option value="stable">克隆已选AP（稳定）</option>
          <option value="random">随机信标攻击</option>
        </select>
        <label>发包频段</label>
        <select id="beacon-band" style="width:100%;padding:8px;">
          <option value="mixed">混合(2.4G+5G)</option>
          <option value="5g">5G 频段</option>
          <option value="24g">2.4G 频段</option>
        </select>
        <div class="row">
          <button class="btn btn-danger" onclick="startBeaconMode()">开始</button>
          <button class="btn btn-warning" onclick="stopAll()">停止</button>
        </div>
      </div>

      <div class="card" style="margin-top:12px;">
        <div style="font-weight:600;margin-bottom:8px;">🔗 连接/信道干扰</div>
        <div class="muted">跨信道伪造同名信标与探测响应，使客户端难以连接目标AP（建议单选目标）</div>
        <div class="row">
          <button class="btn btn-danger" onclick="startJammer()">开始干扰</button>
          <button class="btn btn-warning" onclick="stopAll()">停止</button>
        </div>
      </div>

      <div class="card" style="margin-top:12px;">
        <div style="font-weight:600;margin-bottom:8px;">🕳️ 广播黑洞</div>
        <div class="muted">将目标AP信标SSID替换为“已吞噬”，吞噬目标AP信标数据</div>
        <div class="row">
          <button class="btn btn-danger" onclick="startTamper()">开始</button>
          <button class="btn btn-warning" onclick="stopAll()">停止</button>
        </div>
      </div>

      <div class="card" style="margin-top:12px;">
        <div style="font-weight:600;margin-bottom:8px;">🌊 AP洪水攻击 (Dos)</div>
        <div class="muted">发送认证/关联请求泛洪，对轻量家用路由及随身WiFi效果显著</div>
        <div class="row">
          <button class="btn btn-danger" onclick="startFlood()">开始</button>
          <button class="btn btn-warning" onclick="stopAll()">停止</button>
        </div>
      </div>

      <div class="card" style="margin-top:12px;">
        <div style="font-weight:600;margin-bottom:8px;">🔎 深度扫描</div>
        <div class="muted">多策略扫描（标准/多信道/隐藏网络），耗时较长，期间AP会关闭</div>
        <div class="row">
          <button class="btn btn-primary" onclick="startDeepScan()">开始深度扫描</button>
        </div>
        <div id="deepscan-status" class="muted">未运行</div>
      </div>

      <div class="card" style="margin-top:12px;">
        <div style="font-weight:600;margin-bottom:8px;">🛡️ 攻击帧检测</div>
        <div class="row">
          <button class="btn btn-primary" onclick="startDetect()">开始检测</button>
          <button class="btn btn-warning" onclick="stopDetect()">停止检测</button>
          <button class="btn" style="background:#607d8b" onclick="detectGroup()">切换信道组</button>
        </div>
        <div id="detect-status" class="muted" style="margin-top:8px;">未运行</div>
      </div>

      <div class="card" style="margin-top:12px;">
        <div style="font-weight:600;margin-bottom:8px;">📊 数据包监视器</div>
        <div class="row">
          <button class="btn btn-primary" onclick="startMonitor()">开始监视</button>
          <button class="btn btn-warning" onclick="stopMonitor()">停止</button>
          <button class="btn" style="background:#607d8b" onclick="monitorChannel('prev')">上一信道</button>
          <button class="btn" style="background:#607d8b" onclick="monitorChannel('next')">下一信道</button>
        </div>
        <div id="monitor-status" class="muted" style="margin-top:8px;">未运行</div>
        <canvas id="monitor-chart" width="640" height="120" style="width:100%;height:100px;margin-top:8px;border:1px solid #eee;border-radius:6px;background:#fafafa;"></canvas>
      </div>

      <div class="card" style="margin-top:12px;">
        <div style="font-weight:600;margin-bottom:8px;">🎣 密码钓鱼</div>
        <label>钓鱼页面样式</label>
        <select id="phish-style" style="width:100%;padding:8px;">
          <option value="1">1. 简约现代化</option>
          <option value="2" selected>2. 老式路由器</option>
        </select>
        <div class="muted">目标热点取勾选列表第一个AP（未勾选则使用默认SSID）；启动后AP将切换为开放的目标热点并弹出认证页</div>
        <div class="row">
          <button class="btn btn-danger" onclick="startPhishing()">启动钓鱼</button>
        </div>
        <div class="muted">停止钓鱼：连接钓鱼热点后访问 http://192.168.1.1/api/phishing/stop（若资源异常请重启设备）</div>
      </div>

      <div class="card" style="margin-top:12px;">
        <div style="font-weight:600;margin-bottom:8px;">📥 快速抓包</div>
        <label>抓包模式</label>
        <select id="qc-mode" style="width:100%;padding:8px;">
          <option value="0">主动模式</option>
          <option value="1">被动模式</option>
          <option value="2">高效模式</option>
        </select>
        <div class="muted">目标取勾选列表第一个AP（WPA/WPA2 4-way握手包）</div>
        <div class="row">
          <button class="btn btn-danger" onclick="startQuickCapture()">开始抓包</button>
          <button class="btn btn-warning" onclick="stopAll()">停止抓包</button>
        </div>
        <div id="qc-status" class="muted" style="margin-top:8px;">未抓包</div>
      </div>

      <div class="card" style="margin-top:12px;">
        <div style="font-weight:600;margin-bottom:8px;">🔵 蓝牙信标广播</div>
        <label>设备类型</label>
        <select id="ble-kind" style="width:100%;padding:8px;">
          <option value="1">Apple全家桶</option>
          <option value="2">小米全家桶</option>
          <option value="3">华为全家桶</option>
          <option value="4">Google全家桶</option>
          <option value="5">米家大杂烩</option>
          <option value="6">罕见设备</option>
          <option value="7">儿童玩具</option>
          <option value="0">头戴设备测试</option>
        </select>
        <div class="row">
          <button class="btn btn-danger" onclick="startBle()">开始广播</button>
          <button class="btn btn-warning" onclick="stopAll()">停止</button>
        </div>
      </div>

      <div class="card" style="margin-top:12px;">
        <div style="font-weight:600;margin-bottom:8px;">🔔 蓝牙弹窗攻击</div>
        <label>弹窗类型</label>
        <select id="ble-popup-kind" style="width:100%;padding:8px;">
          <option value="100">iOS 设备配对弹窗</option>
          <option value="101">iOS Action Modal</option>
          <option value="102">iOS 17 崩溃攻击</option>
          <option value="103">Windows Swift Pair</option>
          <option value="104">三星 EasySetup</option>
          <option value="105">Google 快速配对</option>
          <option value="106">小米/红米 快速配对</option>
          <option value="107">一加 快速配对</option>
          <option value="108">华为 快速配对</option>
          <option value="109">OPPO 快速配对</option>
          <option value="110">realme 快速配对</option>
        </select>
        <div class="row">
          <button class="btn btn-danger" onclick="startBlePopup()">开始弹窗</button>
          <button class="btn btn-warning" onclick="stopAll()">停止</button>
        </div>
      </div>
    </div>
    <div class="page" id="page-beacon">
      <h2>📡 自定义 SSID 信标帧攻击</h2>
      <div class="card">
        <label style="text-align:center;">🖋️ SSID 名称</label>
        <input id="ssid" type="text" placeholder="输入要广播的 SSID">
        <label style="margin-top:8px;text-align:center;">🌐 发包频段</label>
        <div class="radio-row">
          <label><input type="radio" name="band" value="mixed" checked> 混合(2.4G+5G)</label>
          <label><input type="radio" name="band" value="2g"> 2.4G</label>
          <label><input type="radio" name="band" value="5g"> 5G</label>
        </div>
        <div class="row">
          <button class="btn btn-danger" onclick="startCustom()">开始</button>
          <button class="btn btn-warning" onclick="stopAll()">停止</button>
        </div>
        <div class="muted">Web UI会占用部分资源，可能影响攻击效率。如非必要建议使用OLED菜单</div>
      </div>
    </div>
    <div class="page" id="page-handshake">
      <h2>🔐 WPA/WPA2 握手抓包</h2>
      <div class="card">
        <p style="text-align:center;">此功能可以捕获WPA/WPA2 4-way握手包</p>
        <p style="color:red;text-align:center;">V2.2版本后建议使用OLED菜单的快速抓包功能！</p>
        <div class="row" style="gap:8px; align-items:center; justify-content:center; margin-top:8px;">
          <select id="ap-select" style="min-width:80%; padding:8px;">
            <option value="">正在加载列表...</option>
          </select><br />
          <span id="scan-status" class="muted">加载中</span>
        </div>
        <div class="row" style="margin-top: 12px;">
          <div class="radio-row" style="margin-bottom:10px;">
            <label><input type="radio" name="capmode" value="active" checked> 主动模式</label>
            <label><input type="radio" name="capmode" value="passive"> 被动模式</label>
            <label><input type="radio" name="capmode" value="efficient"> 高效模式</label><br />
            <a id="mode-help" href="javascript:void(0)" onclick="showModeHelp()" style="margin-left:8px;line-height:50px;">点击查看模式说明</a>
          </div>
          <button class="btn btn-danger" onclick="startHandshake(event)">开始抓包</button><span id="start-loading" class="spinner"></span>
          <button class="btn btn-warning" onclick="stopHandshake()">停止抓包</button>
          <button class="btn" style="background:#607d8b" onclick="startScan()">重新扫描</button>
        </div>
        <div id="handshake-status" style="margin-top: 16px; display: none;">
          <div class="status">正在抓包中，请等待...</div>
        </div>
        <div id="pcap-download" style="margin-top: 16px; display: none;">
          <div class="status">握手包已捕获！</div>
        </div>
        <div id="saved-section" class="card" style="margin-top:12px; display:none;">
          <div id="saved-empty" class="muted" style="display:none;color:#f44336;">暂无已保存的握手包，请开始抓包</div>
          <div id="saved-info" style="display:none;">
            <div id="saved-counts" class="status" style="margin-bottom:8px;"></div>
            <div id="saved-time" class="muted" style="margin-bottom:8px;"></div>
            <div class="row">
              <button class="btn btn-danger" onclick="downloadPcap()">下载PCAP文件</button>
              <button class="btn btn-warning" onclick="deleteSaved()">删除</button>
            </div>
          </div>
        </div>
        <div class="muted">警告：此功能仅用于安全研究和教育目的，请勿用于非法用途</div>
      </div>
    </div>
    <div class="page" id="page-home">
      <h2>📌 关于本项目</h2>
      <div class="card" id="HomeCard">
        <p>github.com/FlyingIceyyds/Bw16-Tools</p>
        <p>采用GPL-3.0协议开源，请勿倒卖源代码或修改后闭源售卖</p>
      </div>
      <h2 style="margin-top:14px;">📑 Web UI说明</h2>
      <div class="status">无屏模式下可通过 Web 控制台完成 WiFi 扫描、选择目标与 Deauth 攻击</div>
    </div>
    <footer>© 2025 Bw16-Tools</footer>
  </div>
</body>
</html>
)rawliteral";

#endif



