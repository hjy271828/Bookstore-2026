"""Start one local Bookstore workstation using only the Python standard library."""

import argparse
from contextlib import ExitStack
from http.cookies import SimpleCookie
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
import json
import os
from pathlib import Path
import secrets
import subprocess
import tempfile
import threading

from bookstore import Bookstore, Rejected
from demo import seed

FRONTEND = Path(__file__).resolve().parent
ROOT = FRONTEND.parent
BUILD = ROOT / "build" / "web"
STATIC = FRONTEND / "static"
TYPES = {".html": "text/html", ".js": "text/javascript", ".css": "text/css",
         ".svg": "image/svg+xml"}


class Workstation:
    """Serialize requests to one CLI login stack. Block stale tabs after changes."""

    def __init__(self, store, demo):
        self.lock = threading.Lock()
        self.store = store
        self.demo = demo
        self.owner = None
        self.version = secrets.token_hex(12)

    def request(self, cookie, body):
        action = body.get("action")
        if not isinstance(action, str):
            raise Rejected("请指定操作。")
        with self.lock:
            if self.owner and cookie != self.owner:
                raise Rejected("另一浏览器正在使用书店。请在那里退出所有账户，或重启本地服务。")
            if action != "state" and body.get("version") != self.version:
                raise Rejected("其他页面已更新数据或登录状态，请刷新页面后重试。")
            result = self.store.execute(action, body.get("fields", {}))
            if action not in ("state", "show", "finance", "transactions", "employees", "log"):
                self.version = secrets.token_hex(12)
            if not self.store.stack:
                self.owner = None
            elif not self.owner:
                self.owner = secrets.token_hex(24)
            state = dict(self.store.state, stack=self.store.stack.copy())
            return dict(state=state, version=self.version, demo=self.demo,
                        result=result), self.owner


class Handler(BaseHTTPRequestHandler):
    def send_content(self, status, content, mime, cookie=None):
        self.send_response(status)
        self.send_header("Content-Type", mime)
        self.send_header("Content-Length", str(len(content)))
        self.send_header("Cache-Control", "no-store")
        self.send_header("X-Content-Type-Options", "nosniff")
        self.send_header("Content-Security-Policy",
                         "default-src 'self'; frame-ancestors 'none'; base-uri 'none'; form-action 'self'")
        if cookie:
            self.send_header("Set-Cookie", f"{self.server.key}={cookie}; HttpOnly; SameSite=Strict; Path=/")
        self.end_headers()
        self.wfile.write(content)

    def do_GET(self):
        name = "index.html" if self.path == "/" else self.path.lstrip("/")
        path = STATIC / name
        if (self.headers.get("Host") != self.server.host or path.parent != STATIC
                or path.suffix not in TYPES or not path.is_file()):
            return self.send_error(404)
        self.send_content(200, path.read_bytes(), TYPES[path.suffix] + "; charset=utf-8")

    def do_POST(self):
        if (self.path != "/api" or self.headers.get("Host") != self.server.host
                or self.headers.get("Origin") != "http://" + self.server.host
                or self.headers.get_content_type() != "application/json"):
            return self.send_error(403)
        cookie = SimpleCookie(self.headers.get("Cookie", "")).get(self.server.key)
        owner = None
        status = 200
        try:
            size = int(self.headers.get("Content-Length", 0))
            if not 0 < size <= 8192:
                return self.send_error(413)
            body = json.loads(self.rfile.read(size))
            if not isinstance(body, dict):
                raise ValueError
            response, owner = self.server.app.request(cookie.value if cookie else None, body)
        except Rejected as exc:
            response = dict(error=str(exc))
        except (ValueError, RecursionError):
            status, response = 400, dict(error="输入格式不正确。")
        except OSError:
            status, response = 503, dict(error="无法连接书店后端，请重启本地服务。")
        self.send_content(status, json.dumps(response, ensure_ascii=False).encode(),
                          "application/json; charset=utf-8", owner)


def build():
    subprocess.run(["cmake", "-S", ROOT, "-B", BUILD], check=True)
    subprocess.run(["cmake", "--build", BUILD, "--target", "bookstore_web",
                    "--config", "Release", "-j", "4"], check=True)
    for folder in (BUILD, BUILD / "Release"):
        for exe in ("bookstore_web", "bookstore_web.exe"):
            if (folder / exe).is_file():
                return folder / exe
    raise SystemExit("未找到 bookstore_web，请检查编译输出。")


def main():
    parser = argparse.ArgumentParser(description="折页书店 · 本地 Web 前端")
    parser.add_argument("--port", type=int, default=8765, help="本地端口")
    group = parser.add_mutually_exclusive_group()
    group.add_argument("--demo", action="store_true", help="使用临时演示书库")
    group.add_argument("--workdir", type=Path, default=ROOT, help="包含 data 子目录的工作目录")
    args = parser.parse_args()
    executable = build()
    with ExitStack() as resources:
        directory = args.workdir.resolve()
        if args.demo:
            directory = Path(resources.enter_context(tempfile.TemporaryDirectory()))
        data = directory / "data"
        data.mkdir(exist_ok=True, parents=True)
        # Only the Web launcher participates in this lock.
        lock = resources.enter_context((data / ".web.lock").open("a+b"))
        try:
            if os.name == "nt":
                import msvcrt
                lock.seek(0)
                msvcrt.locking(lock.fileno(), msvcrt.LK_NBLCK, 1)
            else:
                import fcntl
                fcntl.flock(lock.fileno(), fcntl.LOCK_EX | fcntl.LOCK_NB)
        except OSError:
            raise SystemExit("书库正在使用，请先关闭另一个 Web 服务。")
        try:
            server = resources.enter_context(ThreadingHTTPServer(("127.0.0.1", args.port), Handler))
        except OSError as exc:
            raise SystemExit(f"无法监听本地端口，请用 --port 指定其他端口。{exc}")
        store = Bookstore(executable, directory)
        resources.callback(store.close)
        if args.demo:
            seed(store)
        server.app = Workstation(store, args.demo)
        server.host = f"127.0.0.1:{server.server_port}"
        server.key = f"bookstore_{server.server_port}"
        print(f"书库 {data} {'（临时演示）' if args.demo else ''}")
        print(f"请打开 http://{server.host}/   按 Ctrl+C 停止服务", flush=True)
        try:
            server.serve_forever()
        except KeyboardInterrupt:
            pass


if __name__ == "__main__":
    main()
