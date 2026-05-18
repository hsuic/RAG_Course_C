from __future__ import annotations

from datetime import date
from pathlib import Path

from docx import Document
from docx.enum.section import WD_SECTION
from docx.enum.table import WD_ALIGN_VERTICAL
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.oxml import OxmlElement
from docx.oxml.ns import qn
from docx.shared import Inches, Pt, RGBColor


ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "Document"
TODAY = date(2026, 5, 18).strftime("%Y-%m-%d")


BLUE = RGBColor(46, 116, 181)
DARK_BLUE = RGBColor(31, 77, 120)
INK = RGBColor(23, 32, 42)
MUTED = RGBColor(91, 102, 117)
FILL = "F2F4F7"


def set_run_font(run, size=None, bold=None, color=None):
    run.font.name = "Microsoft JhengHei"
    run._element.rPr.rFonts.set(qn("w:ascii"), "Microsoft JhengHei")
    run._element.rPr.rFonts.set(qn("w:hAnsi"), "Microsoft JhengHei")
    run._element.rPr.rFonts.set(qn("w:eastAsia"), "Microsoft JhengHei")
    if size:
        run.font.size = Pt(size)
    if bold is not None:
        run.bold = bold
    if color:
        run.font.color.rgb = color


def paragraph_border_bottom(paragraph, color="2E74B5"):
    p_pr = paragraph._p.get_or_add_pPr()
    borders = p_pr.find(qn("w:pBdr"))
    if borders is None:
        borders = OxmlElement("w:pBdr")
        p_pr.append(borders)
    bottom = OxmlElement("w:bottom")
    bottom.set(qn("w:val"), "single")
    bottom.set(qn("w:sz"), "8")
    bottom.set(qn("w:space"), "6")
    bottom.set(qn("w:color"), color)
    borders.append(bottom)


def shade_cell(cell, fill):
    tc_pr = cell._tc.get_or_add_tcPr()
    shd = OxmlElement("w:shd")
    shd.set(qn("w:fill"), fill)
    tc_pr.append(shd)


def set_cell_text(cell, text, bold=False, color=INK):
    cell.text = ""
    p = cell.paragraphs[0]
    p.paragraph_format.space_after = Pt(0)
    run = p.add_run(text)
    set_run_font(run, size=10.5, bold=bold, color=color)
    cell.vertical_alignment = WD_ALIGN_VERTICAL.CENTER


def setup_doc(title, subtitle):
    doc = Document()
    section = doc.sections[0]
    section.top_margin = Inches(1)
    section.bottom_margin = Inches(1)
    section.left_margin = Inches(1)
    section.right_margin = Inches(1)
    section.header_distance = Inches(0.492)
    section.footer_distance = Inches(0.492)

    styles = doc.styles
    normal = styles["Normal"]
    normal.font.name = "Microsoft JhengHei"
    normal._element.rPr.rFonts.set(qn("w:eastAsia"), "Microsoft JhengHei")
    normal.font.size = Pt(11)
    normal.font.color.rgb = INK
    normal.paragraph_format.space_after = Pt(6)
    normal.paragraph_format.line_spacing = 1.1

    for name, size, color, before, after in [
        ("Heading 1", 16, BLUE, 16, 8),
        ("Heading 2", 13, BLUE, 12, 6),
        ("Heading 3", 12, DARK_BLUE, 8, 4),
    ]:
        style = styles[name]
        style.font.name = "Microsoft JhengHei"
        style._element.rPr.rFonts.set(qn("w:eastAsia"), "Microsoft JhengHei")
        style.font.size = Pt(size)
        style.font.color.rgb = color
        style.font.bold = True
        style.paragraph_format.space_before = Pt(before)
        style.paragraph_format.space_after = Pt(after)

    header = section.header.paragraphs[0]
    header.text = "C 程式設計課即時 Debug 輔助系統"
    header.alignment = WD_ALIGN_PARAGRAPH.RIGHT
    set_run_font(header.runs[0], size=9, color=MUTED)

    footer = section.footer.paragraphs[0]
    footer.text = f"課程專題文件 | {TODAY}"
    footer.alignment = WD_ALIGN_PARAGRAPH.RIGHT
    set_run_font(footer.runs[0], size=9, color=MUTED)

    p = doc.add_paragraph()
    p.paragraph_format.space_after = Pt(4)
    run = p.add_run(title)
    set_run_font(run, size=24, bold=True, color=INK)

    p = doc.add_paragraph()
    p.paragraph_format.space_after = Pt(10)
    run = p.add_run(subtitle)
    set_run_font(run, size=12, color=MUTED)

    meta = [
        ("版本", "1.0.0"),
        ("日期", TODAY),
        ("資料來源", "Material/教學投影片、F7807習題解答、本書範例程式"),
        ("交付範圍", "需求、分析設計、web-based 原型與測試規劃"),
    ]
    table = doc.add_table(rows=len(meta), cols=2)
    table.autofit = False
    table.columns[0].width = Inches(1.2)
    table.columns[1].width = Inches(5.1)
    for row, (label, value) in zip(table.rows, meta):
        shade_cell(row.cells[0], FILL)
        set_cell_text(row.cells[0], label, bold=True, color=DARK_BLUE)
        set_cell_text(row.cells[1], value)
    doc.add_paragraph()
    rule = doc.add_paragraph()
    paragraph_border_bottom(rule)
    return doc


def add_bullets(doc, items):
    for item in items:
        p = doc.add_paragraph(style="List Bullet")
        p.paragraph_format.space_after = Pt(4)
        p.add_run(item)


def add_numbered(doc, items):
    for item in items:
        p = doc.add_paragraph(style="List Number")
        p.paragraph_format.space_after = Pt(4)
        p.add_run(item)


def add_table(doc, headers, rows, widths=None):
    table = doc.add_table(rows=1, cols=len(headers))
    table.style = "Table Grid"
    table.autofit = False
    widths = widths or [6.5 / len(headers)] * len(headers)
    for idx, header in enumerate(headers):
        cell = table.rows[0].cells[idx]
        shade_cell(cell, FILL)
        set_cell_text(cell, header, bold=True, color=DARK_BLUE)
        cell.width = Inches(widths[idx])
    for row_data in rows:
        row = table.add_row()
        for idx, value in enumerate(row_data):
            set_cell_text(row.cells[idx], value)
            row.cells[idx].width = Inches(widths[idx])
    doc.add_paragraph()
    return table


def build_requirements():
    doc = setup_doc("系統需求文件", "C 程式設計課即時 Debug 輔助系統")
    doc.add_heading("一、專案背景與目標", level=1)
    doc.add_paragraph(
        "本系統支援 C 程式設計初學者在 debug 時取得即時協助。核心目標不是直接替學生完成作業，"
        "而是透過課程教材檢索與蘇格拉底式提問，引導學生理解錯誤來源並自行修正。"
    )
    add_bullets(
        doc,
        [
            "降低助教重複回答基礎 debug 問題的負擔。",
            "限制回答只使用學生已學章節與教材內容，避免引入超前語法。",
            "符合 Visual Studio 2022 C 課程環境，提醒程式第一列加入 #define _CRT_SECURE_NO_WARNINGS。",
            "提供可比較的評估設計，衡量 RAG 與蘇格拉底式互動對學習成效的影響。",
        ],
    )

    doc.add_heading("二、使用者與情境", level=1)
    add_table(
        doc,
        ["角色", "需求", "成功條件"],
        [
            ("學生", "貼上 C 程式碼、錯誤訊息與目前章節。", "取得不直接暴露完整答案的逐步提示。"),
            ("助教", "快速掌握學生常見錯誤與教材對應。", "降低重複解釋時間並保留教學品質。"),
            ("教師", "評估不同輔助方式的學習成效。", "可比較前測、後測、修正時間與概念理解。"),
        ],
        [1.0, 2.7, 2.8],
    )

    doc.add_heading("三、功能需求", level=1)
    add_numbered(
        doc,
        [
            "教材匯入：讀取 Material 下投影片、範例程式、習題、解答與文字檔，建立章節中繼資料。",
            "章節限制：學生輸入目前上到第幾章，系統僅檢索該章以前教材。",
            "Debug 輸入：前端提供程式碼、錯誤訊息、問題描述與回覆模式欄位。",
            "RAG 回覆：依錯誤訊息與程式碼檢索相關投影片、範例或習題片段。",
            "蘇格拉底式互動：預設以提問、提示與下一步檢查點回覆，不直接給完整程式碼。",
            "對照模式：提供直接提示模式，作為不含蘇格拉底式問答的 RAG 評估組。",
            "LLM 整合：支援 OpenAI-compatible API；無 API key 時使用本機規則回覆供測試。",
        ],
    )

    doc.add_heading("四、非功能需求", level=1)
    add_bullets(
        doc,
        [
            "web-based 介面需可於本機瀏覽器使用。",
            "啟動不依賴額外套件安裝，降低課堂展示風險。",
            "教材檢索需保留來源章節與檔名，便於追溯。",
            "系統回覆需避免超出 C 初學者已學範圍。",
            "教材索引與回覆流程需可擴充至向量檢索與多代理架構。",
        ],
    )

    doc.add_heading("五、資料來源與限制", level=1)
    add_table(
        doc,
        ["來源", "內容", "處理方式"],
        [
            ("教學投影片", "Chap01 至 Chap10 pptx。", "抽取投影片文字並依章節建立片段。"),
            ("本書範例程式", "C/C++ 範例與 Visual Studio 專案檔。", "索引 .c/.cpp/.h 程式內容；忽略編譯產物。"),
            ("習題與解答", "各章習題、解答與程式。", "索引程式與文件中繼資料；舊版 .doc 先保留檔名與章節。"),
        ],
        [1.3, 2.2, 3.0],
    )

    doc.add_heading("六、評估需求", level=1)
    add_bullets(
        doc,
        [
            "比較 RAG 直接答案與一般 ChatGPT 直接答案的學習成效。",
            "比較 RAG 直接答案與 RAG 加蘇格拉底式問答的學習成效。",
            "建議指標包含修正成功率、修正時間、後測概念題、學生自評與提示接受次數。",
        ],
    )
    doc.save(OUT / "系統需求文件.docx")


def build_design():
    doc = setup_doc("系統分析設計文件", "C 程式設計課即時 Debug 輔助系統")
    doc.add_heading("一、整體架構", level=1)
    doc.add_paragraph(
        "原型採用單機 web 架構：Python HTTP server 負責教材索引、RAG 檢索與回覆生成；"
        "HTML/CSS/JavaScript 前端負責輸入與結果呈現。未來可將 RAG、LLM 與評估資料庫拆成服務。"
    )
    add_table(
        doc,
        ["層級", "元件", "職責"],
        [
            ("前端", "static/index.html, app.js, styles.css", "輸入章節、程式碼、錯誤訊息，切換回覆模式並顯示來源。"),
            ("應用層", "app.py", "提供 /api/stats 與 /api/assist，組合 RAG 與回覆策略。"),
            ("檢索層", "material_loader.py, rag_engine.py", "抽取教材文字、章節判斷、切片與詞彙檢索。"),
            ("LLM 層", "llm_client.py", "支援 OpenAI-compatible chat completions，無 key 時回退本機規則。"),
        ],
        [0.9, 2.1, 3.5],
    )

    doc.add_heading("二、RAG 技術評估", level=1)
    add_bullets(
        doc,
        [
            "目前原型採用章節 metadata filter 加 TF-IDF/BM25 近似詞彙檢索，優點是零安裝、可解釋、適合課堂原型。",
            "正式版建議升級為 Hybrid RAG：BM25 保留錯誤訊息精準命中，embedding 向量檢索補足語意相似問題。",
            "Chunk 策略以投影片頁面、程式檔與段落為單位，保留 chapter、kind、path、title 與 excerpt。",
            "檢索後回覆需附來源，並套用章節上限，避免使用未教語法。",
        ],
    )

    doc.add_heading("三、LLM 技術評估", level=1)
    add_table(
        doc,
        ["選項", "適用性", "建議"],
        [
            ("GPT-4.1 mini / GPT-4o mini", "可理解 C 語法、錯誤訊息與教學語氣，成本較低。", "適合原型與課堂部署。"),
            ("大型 GPT-4.1 / GPT-4o", "推理與教學回覆更穩定。", "適合正式版或複雜錯誤分析。"),
            ("本機規則回覆", "不需網路與 API key，但彈性有限。", "作為離線 fallback 與單元測試基準。"),
        ],
        [1.7, 2.7, 2.1],
    )

    doc.add_heading("四、多代理規劃", level=1)
    add_bullets(
        doc,
        [
            "Retriever Agent：依章節與錯誤訊息檢索最相關教材。",
            "C Debug Agent：分析錯誤類型，例如 scanf 位址、未宣告變數、括號或分號錯誤。",
            "Socratic Tutor Agent：將直接診斷轉換成逐步提問與提示。",
            "Policy Agent：檢查是否超出章節範圍、是否直接給完整答案、是否遺漏 Visual Studio 注意事項。",
            "Evaluation Agent：記錄互動歷程與學習成效指標，供實驗比較。",
        ],
    )

    doc.add_heading("五、主要流程", level=1)
    add_numbered(
        doc,
        [
            "啟動系統並掃描 Material 目錄。",
            "解析檔案章節與內容，建立檢索片段。",
            "學生輸入目前章節、程式碼、錯誤訊息與問題。",
            "後端以章節上限過濾教材並檢索 top-k 片段。",
            "回覆生成器依模式輸出蘇格拉底式問題或直接提示。",
            "前端顯示提示、下一步與教材來源。",
        ],
    )

    doc.add_heading("六、API 與資料模型", level=1)
    add_table(
        doc,
        ["API", "方法", "輸入/輸出"],
        [
            ("/api/stats", "GET", "回傳已索引文件數、chunk 數、章節與類型統計。"),
            ("/api/assist", "POST", "輸入 chapter、mode、question、code、error；輸出提示、問題與來源。"),
        ],
        [1.4, 0.8, 4.3],
    )

    doc.add_heading("七、測試與驗收", level=1)
    add_bullets(
        doc,
        [
            "索引測試：確認 Material 可載入且章節統計合理。",
            "檢索測試：以 scanf、array、for 等關鍵錯誤查詢能取得對應章節教材。",
            "限制測試：學生選第 3 章時，不應回傳第 4 章以後教材。",
            "UI 測試：本機 http://127.0.0.1:8000 可輸入資料並取得回覆。",
            "教學測試：蘇格拉底模式不得直接輸出完整可交作業解答。",
        ],
    )

    doc.add_heading("八、後續擴充", level=1)
    add_bullets(
        doc,
        [
            "加入向量資料庫與 embedding cache。",
            "將舊版 .doc 轉檔為 docx 或純文字後完整索引。",
            "建立班級登入、互動紀錄與評估儀表板。",
            "加入 C 編譯器沙盒，讓系統可安全執行學生程式並比對錯誤。",
        ],
    )
    doc.save(OUT / "系統分析設計文件.docx")


if __name__ == "__main__":
    build_requirements()
    build_design()
    print("created")
