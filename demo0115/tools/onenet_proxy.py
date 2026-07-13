#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
OneNET local proxy for Qt.

Usage:
  python tools/onenet_proxy.py

Qt calls:
  http://127.0.0.1:18080/query-device-property?product_id=...&device_name=...&authorization=...
"""

import json
import urllib.parse
import urllib.request
import hmac
import hashlib
import base64
import time
from http.server import BaseHTTPRequestHandler, HTTPServer


LISTEN_HOST = "127.0.0.1"
LISTEN_PORT = 18080
UPSTREAM_URL = "https://iot-api.heclouds.com/thingmodel/query-device-property"
TOKEN_VERSION = "2018-10-31"
TOKEN_METHOD = "md5"


def build_authorization_from_access_key(access_key: str, product_id: str, device_name: str, et: int) -> str:
    """
    Build OneNET authorization token from product access_key.
    """
    res = f"products/{product_id}/devices/{device_name}"
    sign_content = f"{et}\n{TOKEN_METHOD}\n{res}\n{TOKEN_VERSION}"
    key_bytes = base64.b64decode(access_key)
    digest = hmac.new(key_bytes, sign_content.encode("utf-8"), hashlib.md5).digest()
    sign = base64.b64encode(digest).decode("utf-8")
    return (
        f"version={TOKEN_VERSION}"
        f"&res={urllib.parse.quote(res, safe='')}"
        f"&et={et}"
        f"&method={TOKEN_METHOD}"
        f"&sign={urllib.parse.quote(sign, safe='')}"
    )


class Handler(BaseHTTPRequestHandler):
    def _send_json(self, code: int, payload: dict):
        body = json.dumps(payload, ensure_ascii=False).encode("utf-8")
        self.send_response(code)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def do_GET(self):
        parsed = urllib.parse.urlparse(self.path)
        if parsed.path == "/health":
            self._send_json(200, {"ok": True})
            return

        if parsed.path != "/query-device-property":
            self._send_json(404, {"ok": False, "msg": "not found"})
            return

        q = urllib.parse.parse_qs(parsed.query)
        product_id = (q.get("product_id") or [""])[0].strip()
        device_name = (q.get("device_name") or [""])[0].strip()
        authorization = (q.get("authorization") or [""])[0].strip()
        access_key = (q.get("access_key") or [""])[0].strip()
        et = (q.get("et") or [""])[0].strip()
        if not product_id or not device_name:
            self._send_json(
                400,
                {
                    "ok": False,
                    "msg": "missing required query: product_id/device_name",
                },
            )
            return
        if not authorization and not access_key:
            self._send_json(
                400,
                {
                    "ok": False,
                    "msg": "missing required query: authorization or access_key",
                },
            )
            return

        if not authorization and access_key:
            try:
                expire_at = int(et) if et else int(time.time()) + 7 * 24 * 3600
                authorization = build_authorization_from_access_key(
                    access_key=access_key,
                    product_id=product_id,
                    device_name=device_name,
                    et=expire_at,
                )
            except Exception as e:
                self._send_json(400, {"ok": False, "msg": f"build authorization failed: {e}"})
                return

        upstream_q = urllib.parse.urlencode(
            {"product_id": product_id, "device_name": device_name}
        )
        upstream = f"{UPSTREAM_URL}?{upstream_q}"
        req = urllib.request.Request(
            upstream,
            method="GET",
            headers={
                "Accept": "application/json",
                "authorization": authorization,
            },
        )
        try:
            with urllib.request.urlopen(req, timeout=10) as resp:
                raw = resp.read()
                self.send_response(resp.status)
                self.send_header("Content-Type", "application/json; charset=utf-8")
                self.send_header("Content-Length", str(len(raw)))
                self.end_headers()
                self.wfile.write(raw)
        except Exception as e:
            self._send_json(502, {"ok": False, "msg": f"upstream request failed: {e}"})


def main():
    server = HTTPServer((LISTEN_HOST, LISTEN_PORT), Handler)
    print(f"[onenet_proxy] listening on http://{LISTEN_HOST}:{LISTEN_PORT}")
    print("[onenet_proxy] endpoint: /query-device-property")
    server.serve_forever()


if __name__ == "__main__":
    main()

