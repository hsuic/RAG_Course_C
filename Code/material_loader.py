from __future__ import annotations

import re
import zipfile
from dataclasses import dataclass
from html import unescape
from pathlib import Path
from typing import Iterable
from xml.etree import ElementTree


CHAPTER_PATTERN = re.compile(r"(?:chap|ch|Chap)(?:ter)?0?(\d+)|第([一二三四五六七八九十]+)章", re.IGNORECASE)
HAN_CHAPTERS = {
    "一": 1,
    "二": 2,
    "三": 3,
    "四": 4,
    "五": 5,
    "六": 6,
    "七": 7,
    "八": 8,
    "九": 9,
    "十": 10,
}


@dataclass(frozen=True)
class MaterialDocument:
    path: str
    chapter: int
    kind: str
    title: str
    text: str


def guess_chapter(path: Path) -> int:
    for part in path.parts[::-1]:
        match = CHAPTER_PATTERN.search(part)
        if match:
            if match.group(1):
                return int(match.group(1))
            return HAN_CHAPTERS.get(match.group(2), 0)
    return 0


def classify(path: Path) -> str:
    suffix = path.suffix.lower()
    if suffix == ".pptx":
        return "slide"
    if suffix in {".c", ".cpp", ".h"}:
        return "code"
    if suffix == ".txt":
        return "text"
    if suffix == ".doc":
        return "legacy_doc"
    return "other"


def read_text_file(path: Path) -> str:
    raw = path.read_bytes()
    for encoding in ("utf-8-sig", "utf-8", "cp950", "big5", "latin-1"):
        try:
            return raw.decode(encoding)
        except UnicodeDecodeError:
            continue
    return raw.decode("utf-8", errors="ignore")


def pptx_text(path: Path) -> str:
    texts: list[str] = []
    ns = {"a": "http://schemas.openxmlformats.org/drawingml/2006/main"}
    with zipfile.ZipFile(path) as zf:
        slide_names = sorted(
            (name for name in zf.namelist() if name.startswith("ppt/slides/slide") and name.endswith(".xml")),
            key=lambda name: int(re.search(r"slide(\d+)\.xml", name).group(1)),
        )
        for idx, name in enumerate(slide_names, start=1):
            root = ElementTree.fromstring(zf.read(name))
            slide_text = [node.text.strip() for node in root.findall(".//a:t", ns) if node.text and node.text.strip()]
            if slide_text:
                texts.append(f"Slide {idx}: " + " | ".join(slide_text))
    return "\n".join(texts)


def legacy_doc_stub(path: Path) -> str:
    chapter = guess_chapter(path)
    name = path.stem
    return f"{name}，第 {chapter} 章習題或解答文件。此為舊版 .doc 檔，系統索引檔名與章節中繼資料。"


def load_materials(material_root: Path) -> list[MaterialDocument]:
    docs: list[MaterialDocument] = []
    if not material_root.exists():
        return docs

    supported = {".pptx", ".c", ".cpp", ".h", ".txt", ".doc"}
    for path in material_root.rglob("*"):
        if not path.is_file() or path.suffix.lower() not in supported:
            continue
        kind = classify(path)
        try:
            if kind == "slide":
                text = pptx_text(path)
            elif kind == "legacy_doc":
                text = legacy_doc_stub(path)
            else:
                text = read_text_file(path)
        except Exception as exc:
            text = f"{path.name} 讀取失敗：{exc}"
        text = clean_text(text)
        if text:
            docs.append(
                MaterialDocument(
                    path=str(path),
                    chapter=guess_chapter(path),
                    kind=kind,
                    title=path.stem,
                    text=text,
                )
            )
    return docs


def clean_text(value: str) -> str:
    value = unescape(value)
    value = value.replace("\x00", " ")
    value = re.sub(r"[ \t]+", " ", value)
    value = re.sub(r"\n{3,}", "\n\n", value)
    return value.strip()


def chunk_document(doc: MaterialDocument, max_chars: int = 1200) -> Iterable[MaterialDocument]:
    paragraphs = [p.strip() for p in re.split(r"\n\s*\n", doc.text) if p.strip()]
    current: list[str] = []
    length = 0
    chunk_id = 1
    for paragraph in paragraphs or [doc.text]:
        if current and length + len(paragraph) > max_chars:
            yield MaterialDocument(doc.path, doc.chapter, doc.kind, f"{doc.title} #{chunk_id}", "\n".join(current))
            chunk_id += 1
            current = []
            length = 0
        current.append(paragraph)
        length += len(paragraph)
    if current:
        yield MaterialDocument(doc.path, doc.chapter, doc.kind, f"{doc.title} #{chunk_id}", "\n".join(current))
