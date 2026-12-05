#pragma once

// The provisioning portal comes from WiFiManager, whose markup is compiled in
// English (WM_STRINGS_FILE). To offer a language switch without touching the
// library, this head snippet translates the page's text nodes to Chinese
// (the default) and adds an EN/中文 toggle persisted in localStorage.
const char kPortalI18nHead[] PROGMEM = R"PORTAL(
<style>
html{scrollbar-gutter:stable both-edges}
/* Stock WiFiManager centers a shrink-to-fit inline-block, which leaves the
   side margins up to the content width. Center a real block column instead so
   the left and right margins always match. */
.wrap{display:block;margin:10px auto;padding:5px 14px}
.lmRow{padding:0;margin:0 0 6px;text-align:right}
#lmLang{display:inline-block;width:auto;margin:0;padding:5px 12px;border:1px solid #1fa3ec;border-radius:.3rem;background:#fff;color:#1fa3ec;font:inherit;font-size:.9em;cursor:pointer}
#lmLang:hover{background:#1fa3ec;color:#fff}
</style>
<script>
(function(){
  var K='lanmic.lang';
  var Z={
    'Configure WiFi':'配置 WiFi',
    'Configure WiFi (No scan)':'配置 WiFi（不扫描）',
    'Info':'信息',
    'Setup':'设置',
    'Close':'关闭',
    'Restart':'重启',
    'Exit':'退出',
    'Erase':'清除',
    'Update':'更新',
    'Back':'返回',
    'Save':'保存',
    'Refresh':'刷新',
    'Password':'密码',
    'Show Password':'显示密码',
    'Erase WiFi config':'清除 WiFi 配置',
    'Config LAN MIC':'配置 LAN MIC',
    'Credentials saved':'凭据已保存',
    'Settings saved':'设置已保存',
    'Reset':'重启',
    'Exiting':'正在退出',
    'You can close the page, portal will continue to run':'可以关闭此页面，配网模式仍在运行',
    'Saving Credentials':'正在保存凭据',
    'Trying to connect LAN MIC to network.':'正在尝试将 LAN MIC 连接到网络。',
    'If it fails reconnect to AP to try again':'如果失败，请重新连接热点再试一次',
    'No networks found. Refresh to scan again.':'未找到网络，点击刷新重新扫描。',
    'Connected':'已连接',
    'Not connected':'未连接',
    'Authentication failure':'认证失败',
    'AP not found':'找不到该网络',
    'Could not connect':'无法连接',
    'No AP set':'尚未设置网络',
    'Module will reset in a few seconds.':'设备将在几秒后重启。',
    'An error occured':'发生错误',
    'Upload new firmware':'上传新固件',
    'Update failed!':'更新失败！',
    'Reboot device and try again':'请重启设备后重试',
    'Update successful.':'更新成功。',
    'Device rebooting now...':'设备正在重启…',
    '* May not function inside captive portal, open in browser http://192.168.4.1':'* 可能在强制门户内不可用，请在浏览器打开 http://192.168.4.1'
  };
  function readLang(){
    try{return localStorage.getItem(K)==='en'?'en':'zh'}catch(e){return 'zh'}
  }
  function zhText(s){
    var core=s.replace(/^\s+|\s+$/g,'');
    if(!core)return s;
    var hit=Z[core];
    if(hit)return s.replace(core,hit);
    var m;
    if(m=s.match(/^\s*to\s+/))return ' · '+s.slice(m[0].length);
    if(m=s.match(/^\s*with IP\s+/))return 'IP '+s.slice(m[0].length);
    return s;
  }
  var orig=new WeakMap(),titleOrig=null,l='zh';
  function walk(){
    if(!document.body)return;
    var w=document.createTreeWalker(document.body,NodeFilter.SHOW_TEXT,null,false),n,list=[];
    while((n=w.nextNode())){
      var p=n.parentNode;
      if(!p||/^(SCRIPT|STYLE)$/.test(p.nodeName)||p.id==='lmLang')continue;
      list.push(n);
    }
    for(var i=0;i<list.length;i++){
      var t=list[i];
      if(!orig.has(t))orig.set(t,t.nodeValue);
      t.nodeValue=l==='zh'?zhText(orig.get(t)):orig.get(t);
    }
  }
  function apply(){
    l=readLang();
    if(titleOrig===null)titleOrig=document.title;
    document.title=l==='zh'?zhText(titleOrig):titleOrig;
    document.documentElement.lang=l==='zh'?'zh-CN':'en';
    walk();
    var b=document.getElementById('lmLang');
    if(b){b.textContent=l==='en'?'中文':'EN';b.title=l==='en'?'Switch to Chinese':'Switch to English';}
  }
  function setup(){
    var b=document.createElement('button');
    b.id='lmLang';b.type='button';
    b.onclick=function(){
      try{localStorage.setItem(K,l==='zh'?'en':'zh')}catch(e){}
      apply();
    };
    // Keep the toggle inside the content column so it shares the same margins
    // instead of sitting on the viewport edge.
    var row=document.createElement('div');
    row.className='lmRow';
    row.appendChild(b);
    var host=document.querySelector('.wrap')||document.body;
    host.insertBefore(row,host.firstChild);
    apply();
  }
  if(document.body)setup();else document.addEventListener('DOMContentLoaded',setup);
})();
</script>
)PORTAL";
