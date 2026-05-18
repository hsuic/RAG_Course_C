from __future__ import annotations

import math
import re
from collections import Counter, defaultdict
from dataclasses import asdict
from pathlib import Path
from typing import Any

from material_loader import MaterialDocument, chunk_document, load_materials


TOKEN_PATTERN = re.compile(r"[A-Za-z_][A-Za-z0-9_]*|\d+|[\u4e00-\u9fff]")


def tokenize(text: str) -> list[str]:
    return [token.lower() for token in TOKEN_PATTERN.findall(text)]


class RagIndex:
    def __init__(self, material_root: Path):
        self.material_root = material_root
        self.documents = load_materials(material_root)
        self.chunks = [chunk for doc in self.documents for chunk in chunk_document(doc)]
        self.doc_freq: Counter[str] = Counter()
        self.chunk_terms: list[Counter[str]] = []
        for chunk in self.chunks:
            terms = Counter(tokenize(chunk.text + " " + chunk.title))
            self.chunk_terms.append(terms)
            self.doc_freq.update(terms.keys())

    def stats(self) -> dict[str, Any]:
        by_kind = Counter(doc.kind for doc in self.documents)
        by_chapter = Counter(doc.chapter for doc in self.documents if doc.chapter)
        return {
            "documents": len(self.documents),
            "chunks": len(self.chunks),
            "byKind": dict(sorted(by_kind.items())),
            "byChapter": dict(sorted(by_chapter.items())),
        }

    def search(self, query: str, max_chapter: int, top_k: int = 5) -> list[dict[str, Any]]:
        query_terms = Counter(tokenize(query))
        if not query_terms:
            return []
        scores: list[tuple[float, int]] = []
        total = max(len(self.chunks), 1)
        for idx, chunk in enumerate(self.chunks):
            if chunk.chapter and max_chapter and chunk.chapter > max_chapter:
                continue
            terms = self.chunk_terms[idx]
            score = 0.0
            for term, qf in query_terms.items():
                tf = terms.get(term, 0)
                if not tf:
                    continue
                idf = math.log((total + 1) / (self.doc_freq[term] + 1)) + 1.0
                score += (1 + math.log(tf)) * idf * qf
            if score:
                if chunk.kind == "slide":
                    score *= 1.15
                if chunk.kind == "code":
                    score *= 1.05
                scores.append((score, idx))
        scores.sort(reverse=True)
        return [self._result(score, self.chunks[idx]) for score, idx in scores[:top_k]]

    def _result(self, score: float, chunk: MaterialDocument) -> dict[str, Any]:
        data = asdict(chunk)
        data["score"] = round(score, 3)
        data["excerpt"] = chunk.text[:700]
        return data


def build_student_query(code: str, error: str, question: str) -> str:
    return "\n".join(part for part in [question, error, code] if part.strip())


def detect_c_issues(code: str, error: str) -> list[str]:
    joined = f"{code}\n{error}".lower()
    hints: list[str] = []
    if "scanf" in joined and "&" not in code:
        hints.append("scanf 讀入一般變數時通常需要搭配位址運算子 &。")
    if "undeclared" in joined or "未宣告" in joined:
        hints.append("檢查變數是否先宣告、拼字是否一致，以及作用範圍是否正確。")
    if "expected" in joined or "syntax" in joined or "語法" in joined:
        hints.append("從錯誤行的前一行開始檢查分號、括號與引號是否成對。")
    if "crt_secure" in joined or "scanf" in joined:
        hints.append("Visual Studio 2022 專案請在第一列加入 #define _CRT_SECURE_NO_WARNINGS。")
    if "for" in joined or "while" in joined:
        hints.append("追蹤迴圈初始值、條件與更新式，確認是否會執行預期次數。")
    if "array" in joined or "[" in joined:
        hints.append("陣列索引從 0 開始，確認沒有超出宣告的長度。")
    return hints


def make_socratic_response(code: str, error: str, question: str, contexts: list[dict[str, Any]]) -> dict[str, Any]:
    issues = detect_c_issues(code, error)
    context_lines = [
        f"第 {ctx['chapter'] or '?'} 章 {ctx['kind']}：{Path(ctx['path']).name}"
        for ctx in contexts
    ]
    questions = [
        "你覺得編譯器指出的第一個錯誤，真正發生在該行，還是可能來自前一行的符號沒有結束？",
        "請你先圈出這段程式中所有變數宣告，使用變數的地方是否都能對到同一個名稱？",
        "如果把輸入、計算、輸出三個步驟分開看，錯誤比較像發生在哪一步？",
    ]
    if any("scanf" in item.lower() for item in [code, error]):
        questions.insert(0, "這個 scanf 要把資料放進哪一個變數？你給它的是變數本身，還是變數的位址？")
    if "#define _crt_secure_no_warnings" not in code.lower():
        issues.insert(0, "此課程使用 Visual Studio 2022，C 程式第一列應加入 #define _CRT_SECURE_NO_WARNINGS。")
    return {
        "mode": "socratic",
        "summary": "我先不直接改完程式，而是依課程已教範圍提示你定位錯誤。",
        "courseScope": context_lines,
        "guidingQuestions": questions[:4],
        "courseHints": issues[:4],
        "nextStep": "請先回答第一個引導問題，或貼上你修改後的版本，我再繼續追問下一步。",
    }


def make_direct_response(code: str, error: str, question: str, contexts: list[dict[str, Any]]) -> dict[str, Any]:
    issues = detect_c_issues(code, error)
    return {
        "mode": "direct",
        "summary": "以下是依教材檢索結果整理的直接提示，適合做 RAG 對照組。",
        "likelyCauses": issues or ["請先確認錯誤訊息中的第一個錯誤，並檢查該行與前一行的 C 語法。"],
        "references": [
            {
                "chapter": ctx["chapter"],
                "kind": ctx["kind"],
                "title": ctx["title"],
                "path": ctx["path"],
                "excerpt": ctx["excerpt"],
            }
            for ctx in contexts
        ],
    }
