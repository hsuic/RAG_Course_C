from __future__ import annotations

import json
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import urlparse

from llm_client import call_openai_compatible
from rag_engine import RagIndex, build_student_query, make_direct_response, make_socratic_response


ROOT = Path(__file__).resolve().parent
COURSE_ROOT = ROOT.parent
STATIC_ROOT = ROOT / "static"
INDEX = RagIndex(COURSE_ROOT / "Material")


class CourseDebugHandler(SimpleHTTPRequestHandler):
    def __init__(self, *args, **kwargs):
        super().__init__(*args, directory=str(STATIC_ROOT), **kwargs)

    def do_GET(self):
        if urlparse(self.path).path == "/api/stats":
            self.send_json(INDEX.stats())
            return
        return super().do_GET()

    def do_POST(self):
        path = urlparse(self.path).path
        if path == "/api/assist":
            payload = self.read_json()
            max_chapter = int(payload.get("chapter") or 10)
            mode = payload.get("mode", "socratic")
            code = payload.get("code", "")
            error = payload.get("error", "")
            question = payload.get("question", "")
            contexts = INDEX.search(build_student_query(code, error, question), max_chapter=max_chapter, top_k=5)
            if mode == "direct":
                result = make_direct_response(code, error, question, contexts)
            else:
                result = make_socratic_response(code, error, question, contexts)
            llm_text = maybe_llm_answer(mode, max_chapter, code, error, question, contexts)
            if llm_text:
                result["llmDraft"] = llm_text
            self.send_json(result)
            return
        self.send_error(404)

    def read_json(self):
        length = int(self.headers.get("Content-Length", "0"))
        if not length:
            return {}
        return json.loads(self.rfile.read(length).decode("utf-8"))

    def send_json(self, value, status=200):
        data = json.dumps(value, ensure_ascii=False, indent=2).encode("utf-8")
        self.send_response(status)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(data)))
        self.end_headers()
        self.wfile.write(data)


def maybe_llm_answer(mode, chapter, code, error, question, contexts):
    if not contexts:
        return None
    style = "蘇格拉底式提問，不直接給完整答案" if mode == "socratic" else "直接說明可能原因與修正方向"
    context_text = "\n\n".join(
        f"[第 {ctx['chapter']} 章 {ctx['kind']} {ctx['title']}]\n{ctx['excerpt']}" for ctx in contexts
    )
    messages = [
        {
            "role": "system",
            "content": (
                "你是 C 程式設計課的 debug 助教。只能使用提供的課程教材脈絡與學生已上到的章節。"
                "不得使用超出章節範圍的語法。Visual Studio 2022 的 C 程式第一列需提醒加入 "
                "#define _CRT_SECURE_NO_WARNINGS。"
            ),
        },
        {
            "role": "user",
            "content": (
                f"學生目前上到第 {chapter} 章。回覆風格：{style}\n"
                f"學生問題：{question}\n錯誤訊息：{error}\n程式碼：\n{code}\n\n教材脈絡：\n{context_text}"
            ),
        },
    ]
    return call_openai_compatible(messages)


def main():
    server = ThreadingHTTPServer(("127.0.0.1", 8000), CourseDebugHandler)
    print("C course debug assistant running at http://127.0.0.1:8000")
    print(f"Indexed {INDEX.stats()['documents']} documents into {INDEX.stats()['chunks']} chunks.")
    server.serve_forever()


if __name__ == "__main__":
    main()
