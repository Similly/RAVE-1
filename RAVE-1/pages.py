"""Generate ../docs for GitHub Pages from the firmware and emulator builds."""
from pathlib import Path
import os, re, shutil, sys, hashlib
os.chdir(Path(__file__).parent)
sys.path.insert(0,'base/tools')
import make_site

out=Path('../docs')
stage=Path('app/build/pages')
pkg=Path('rave-1.3.0.fwsc')
digest=hashlib.sha256(pkg.read_bytes()).hexdigest()
assert digest==Path('SHA256SUMS').read_text().split()[0]
make_site.main('app',pkg,'1.3.0',stage)
out.mkdir(exist_ok=True)
shutil.copytree("screenshots",out/"screenshots",dirs_exist_ok=True)
for folder in ['install','manual','firmware','emu','words']:
    shutil.copytree(stage/folder,out/folder,dirs_exist_ok=True,ignore=shutil.ignore_patterns('o2','*.o'))
for src,dst in [('app/site/site.css','site.css'),('app/site/index.html','index.html'),('assets/fonts/ChakraPetch-Bold.ttf','face.ttf'),('assets/fonts/ChakraPetch-OFL.txt','OFL.txt'),('RAVE-1.wav','preview.wav')]:
    shutil.copyfile(src,out/dst)
(out/'.nojekyll').touch()
repo='https://github.com/Similly/RAVE-1'
for page in ['', 'manual','install','emu']:
    path=out/page/'index.html'
    html=path.read_text()
    prefix='../' if page else './'
    nav='<nav class="top" aria-label="Main">'
    for key,label in [('', 'RAVE-1'),('emu','Emulator'),('manual','Manual'),('install','Installer')]:
        current=' aria-current="page"' if page==key else ''
        nav+=f'<a href="{prefix}{key}{"/" if key else ""}"{current}>{label}</a>'
    nav+=f'<a href="{repo}">GitHub ↗</a></nav>'
    if page=='manual':
        html=html.split('<style>')[0]+'</head><body><main class="guide">'+html[html.index('<h1>'):html.index('</main>')]+'<a href="../install/">Open installer →</a></main></body></html>'
    if page=='install':
        html=re.sub(r'\bRAVE\b(?!-1)','RAVE-1',html)
        html=html.replace('</h1>',f'''</h1><div class="warning"><strong>Experimental build · 1.3.0</strong><br>Tested in simulation only. Installing replaces your FM-1 firmware and may erase saved data. Back up your work and turn MASTER down before starting. Playback starts automatically after reboot.</div>
<p><a href="../firmware/{pkg}" download>Download the firmware package ↓</a> · <a href="../manual/#installation-and-recovery">Read the setup guide</a></p>''',1)
        html=html.replace('href="../backup/"','href="../manual/#installation-and-recovery"')
        html=html.replace('const r = await fetch(meta.pkg);',f'''const r = await fetch(meta.pkg);
    if (r.ok) {{
      const bytes = await r.clone().arrayBuffer();
      const sum = Array.from(new Uint8Array(await crypto.subtle.digest("SHA-256",bytes)), x => x.toString(16).padStart(2,"0")).join("");
      if(sum !== "{digest}") throw new Error("Firmware checksum mismatch. Installation stopped.");
    }}''')
    if page=='emu':
        html=html.replace('fetch("app.wasm")','fetch("app.wasm?v=1.3.0")')
        html=html.replace('a new piece at random','restart at 142 BPM').replace('Start audio →','Switch on →')
    html=html.replace('</head>',f'<link rel="icon" href="data:,"><link rel="stylesheet" href="{prefix}site.css"></head>',1)
    html=html.replace('<body>',f'<body class="{page or "home"}">{nav}',1)
    path.write_text(html)
