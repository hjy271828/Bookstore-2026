"""Build the browser-only Cloudflare Pages site and a Direct Upload archive."""

import json
from pathlib import Path
import shutil
import subprocess
from zipfile import ZipFile, ZIP_DEFLATED

from bookstore import BOOK_FIELDS, COMMANDS, ERRORS, command
from demo import seed

FRONTEND = Path(__file__).resolve().parent
ROOT = FRONTEND.parent
BUILD = ROOT / "build" / "wasm"
SITE = ROOT / "build" / "pages"
ARCHIVE = ROOT / "build" / "bookstore-pages.zip"


class DemoCommands:
    def __init__(self):
        self.lines = []

    def execute(self, action, fields):
        self.lines.append(command(action, fields))


def main():
    if not shutil.which("emcmake"):
        raise SystemExit("请先启用 Emscripten SDK，详见 docs/系统安装手册.md。")
    subprocess.run(["emcmake", "cmake", "-S", ROOT, "-B", BUILD,
                    "-DCMAKE_BUILD_TYPE=Release"], check=True)
    subprocess.run(["cmake", "--build", BUILD, "--target", "bookstore_wasm",
                    "-j", "4"], check=True)

    # Include only public assets. Never traverse the native bookstore's data/.
    output = BUILD / "frontend" / "wasm"
    files = [FRONTEND / "static" / name for name in (
        "index.html", "app.js", "art.js", "reports.js", "style.css", "mark.svg", "shop.svg"
    )]
    files.extend([FRONTEND / "wasm" / "transport.js", FRONTEND / "wasm" / "_headers",
                  output / "bookstore_wasm.js", output / "bookstore_wasm.wasm"])
    assets = {f.name: f.read_bytes() for f in files}
    demo = DemoCommands()
    seed(demo)
    config = dict(commands=COMMANDS, errors=ERRORS, bookFields=BOOK_FIELDS, seed=demo.lines)
    assets["config.js"] = ("export default " + json.dumps(config, ensure_ascii=False)
                           + ";\n").encode("utf-8")

    SITE.mkdir(parents=True, exist_ok=True)
    with ZipFile(ARCHIVE, "w", ZIP_DEFLATED) as archive:
        for name, data in assets.items():
            (SITE / name).write_bytes(data)
            archive.writestr(name, data)
    print(f"预览目录 {SITE}\nCloudflare Pages 上传包 {ARCHIVE}")


if __name__ == "__main__":
    main()
