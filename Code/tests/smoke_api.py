from __future__ import annotations

import json
import sys
import threading
import time
import urllib.request
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import app


server = app.ThreadingHTTPServer(("127.0.0.1", 8123), app.CourseDebugHandler)
thread = threading.Thread(target=server.serve_forever, daemon=True)
thread.start()
time.sleep(1)

stats = urllib.request.urlopen("http://127.0.0.1:8123/api/stats", timeout=10).read().decode("utf-8")
payload = json.dumps(
    {
        "chapter": 3,
        "mode": "socratic",
        "question": "scanf 為什麼錯",
        "code": '#include <stdio.h>\nint main(void){int score; scanf("%d", score); return 0;}',
        "error": "requires an argument of type int *",
    },
    ensure_ascii=False,
).encode("utf-8")
request = urllib.request.Request(
    "http://127.0.0.1:8123/api/assist",
    data=payload,
    headers={"Content-Type": "application/json; charset=utf-8"},
    method="POST",
)
assist = urllib.request.urlopen(request, timeout=10).read().decode("utf-8")
server.shutdown()

assert "documents" in stats
assert "guidingQuestions" in assist
print("smoke api ok")
