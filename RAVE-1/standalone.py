"""Pack the emulator for local use without a web server."""
from pathlib import Path
import base64
root = Path(__file__).parent
emu = root / 'app/build/emu'
page = (emu / 'index.html').read_text()
for name, kind in [('app.wasm', 'application/wasm'), ('worklet.js', 'text/javascript')]:
    uri = 'data:' + kind + ';base64,' + base64.b64encode((emu / name).read_bytes()).decode()
    assert f'"{name}"' in page
    page = page.replace(f'"{name}"', f'"{uri}"')
(root / 'RAVE-1.html').write_text(page)
