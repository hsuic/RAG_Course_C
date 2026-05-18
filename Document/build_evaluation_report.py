from __future__ import annotations

from datetime import date
from pathlib import Path

from docx import Document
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
PASS_FILL = "EAF5EA"
WARN_FILL = "FFF4D6"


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


def shade_cell(cell, fill):
    tc_pr = cell._tc.get_or_add_tcPr()
    shd = OxmlElement("w:shd")
    shd.set(qn("w:fill"), fill)
    tc_pr.append(shd)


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


def set_cell_text(cell, text, bold=False, color=INK):
    cell.text = ""
    p = cell.paragraphs[0]
    p.paragraph_format.space_after = Pt(0)
    run = p.add_run(text)
    set_run_font(run, size=10.5, bold=bold, color=color)
    cell.vertical_alignment = WD_ALIGN_VERTICAL.CENTER


def setup_doc():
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
    footer.text = f"測試評估報告 | {TODAY}"
    footer.alignment = WD_ALIGN_PARAGRAPH.RIGHT
    set_run_font(footer.runs[0], size=9, color=MUTED)

    title = doc.add_paragraph()
    title.paragraph_format.space_after = Pt(4)
    run = title.add_run("測試評估報告")
    set_run_font(run, size=24, bold=True, color=INK)

    subtitle = doc.add_paragraph()
    subtitle.paragraph_format.space_after = Pt(10)
    run = subtitle.add_run("C 程式設計課即時 Debug 輔助系統")
    set_run_font(run, size=12, color=MUTED)

    meta = [
        ("報告日期", TODAY),
        ("測試對象", "web-based RAG Debug 輔助系統原型"),
        ("測試範圍", "教材索引、章節限制檢索、API、蘇格拉底式回覆、評估設計"),
        ("資料來源", "Material/教學投影片、F7807習題解答、本書範例程式"),
    ]
    table = doc.add_table(rows=len(meta), cols=2)
    table.autofit = False
    table.columns[0].width = Inches(1.3)
    table.columns[1].width = Inches(5.0)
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


def add_table(doc, headers, rows, widths=None, status_col=None):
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
            cell = row.cells[idx]
            if status_col is not None and idx == status_col:
                if "通過" in value:
                    shade_cell(cell, PASS_FILL)
                elif "限制" in value or "待改善" in value:
                    shade_cell(cell, WARN_FILL)
            set_cell_text(cell, value)
            cell.width = Inches(widths[idx])
    doc.add_paragraph()
    return table


def build_report():
    doc = setup_doc()

    doc.add_heading("一、測試摘要", level=1)
    doc.add_paragraph(
        "本次測試針對已建置之 C 程式設計課即時 Debug 輔助系統原型進行功能與評估面檢查。"
        "系統目前可從 Material 目錄建立教材索引，依學生輸入章節限制檢索範圍，並提供蘇格拉底式引導與直接提示兩種回覆模式。"
    )
    add_bullets(
        doc,
        [
            "教材索引結果：404 份教材文件，切分為 417 個檢索片段。",
            "教材類型包含：投影片、C/C++ 程式、文字資料與舊版 Word 習題文件中繼資料。",
            "已完成單元測試與 API smoke test，確認核心檢索與回覆 API 可執行。",
            "目前原型支援無 API key 的本機規則回覆；設定 OPENAI_API_KEY 後可接 OpenAI-compatible LLM。",
        ],
    )

    doc.add_heading("二、測試環境", level=1)
    add_table(
        doc,
        ["項目", "設定"],
        [
            ("作業環境", "Windows / PowerShell，本機開發目錄 D:\\course\\AIApplication\\codex\\CourseC"),
            ("後端", "Python 標準函式庫 HTTP server，無需額外安裝 web framework"),
            ("前端", "HTML、CSS、JavaScript，服務於 http://127.0.0.1:8000"),
            ("教材", "Material 目錄下教學投影片、習題解答、本書範例程式"),
            ("文件工具", "python-docx 產生 Word 文件"),
        ],
        [1.4, 5.1],
    )

    doc.add_heading("三、功能測試結果", level=1)
    add_table(
        doc,
        ["測試項目", "驗證方式", "結果", "備註"],
        [
            ("教材索引", "建立 RagIndex 並讀取 Material。", "通過", "索引 404 份文件，產生 417 個 chunk。"),
            ("章節統計", "確認各章教材可被歸類。", "通過", "第 1 至第 10 章均有教材統計。"),
            ("scanf 錯誤提示", "輸入 scanf 缺少 & 的程式片段。", "通過", "可產生 scanf 位址相關提示。"),
            ("API /api/stats", "以 smoke test 呼叫 stats API。", "通過", "回傳 documents 與 chunks 統計。"),
            ("API /api/assist", "以 smoke test 呼叫 assist API。", "通過", "回傳 guidingQuestions 與教材提示。"),
            ("LLM 串接", "檢查 OPENAI_API_KEY fallback 流程。", "通過", "無 key 時使用本機規則；有 key 時可呼叫相容 API。"),
            ("Docx 視覺渲染", "嘗試使用 render_docx.py 產出頁面圖。", "環境限制", "此環境找不到 LibreOffice/soffice，未完成圖片化視覺 QA。"),
        ],
        [1.35, 2.05, 0.9, 2.2],
        status_col=2,
    )

    doc.add_heading("四、測試案例設計", level=1)
    add_table(
        doc,
        ["案例", "輸入條件", "預期輸出"],
        [
            ("TC-01 scanf 位址錯誤", "第 3 章，程式含 scanf(\"%d\", score)。", "引導學生注意 scanf 需要變數位址，並提醒 Visual Studio 設定。"),
            ("TC-02 未宣告變數", "錯誤訊息含 undeclared identifier。", "提示檢查變數宣告、拼字與作用範圍。"),
            ("TC-03 語法錯誤", "錯誤訊息含 expected 或 syntax。", "提示從錯誤行與前一行檢查分號、括號與引號。"),
            ("TC-04 章節限制", "學生選擇第 3 章。", "檢索結果不可使用第 4 章以後教材。"),
            ("TC-05 對照模式", "切換 direct 模式。", "回覆直接列出可能原因與來源，作為 RAG 對照組。"),
        ],
        [1.4, 2.35, 2.75],
    )

    doc.add_heading("五、RAG 評估", level=1)
    doc.add_paragraph(
        "目前原型採用章節 metadata filter 加詞彙檢索，適合課堂原型與可解釋測試。正式研究版建議加入 embedding 向量檢索，形成 hybrid RAG。"
    )
    add_bullets(
        doc,
        [
            "優點：不需安裝外部向量資料庫、可快速驗證章節限制與教材來源顯示。",
            "限制：對語意相似但字面不同的錯誤描述較不敏感。",
            "改善方向：加入 BM25 權重、embedding cache、chunk reranking 與來源可信度排序。",
            "必要控制：每次回覆均需保留 chapter、kind、path 與 excerpt，以便教師稽核。",
        ],
    )

    doc.add_heading("六、學習成效評估設計", level=1)
    add_table(
        doc,
        ["比較組別", "實驗處理", "主要觀察指標"],
        [
            ("A 組：一般 ChatGPT", "學生直接向 ChatGPT 提問，不限制課程教材。", "修正成功率、是否使用超前語法、後測理解程度。"),
            ("B 組：RAG 直接提示", "系統只依已教教材檢索，但直接說明可能原因。", "修正時間、教材對應度、概念保留。"),
            ("C 組：RAG + 蘇格拉底式", "系統依教材檢索後以問題引導，不直接給完整答案。", "自我修正率、提示接受次數、後測概念題分數。"),
        ],
        [1.55, 2.45, 2.5],
    )
    add_numbered(
        doc,
        [
            "前測：給學生 3 至 5 題 C 語法與 debug 概念題，確認起點程度。",
            "任務：每位學生完成相同或等難度的 C debug 題，記錄操作歷程。",
            "後測：測驗相同概念但不同題目，評估是否真正理解。",
            "問卷：蒐集學生對提示清楚度、挫折感、學習幫助的主觀評分。",
            "統計：比較三組在修正成功率、完成時間、後測成績與超前語法使用率的差異。",
        ],
    )

    doc.add_heading("七、風險與待改善項目", level=1)
    add_table(
        doc,
        ["風險", "影響", "改善建議"],
        [
            ("舊版 .doc 無完整文字索引", "部分習題敘述只保留檔名與章節。", "將 .doc 批次轉為 docx 或 txt 後重新索引。"),
            ("無實際 C 編譯器沙盒", "目前無法自動重現所有編譯錯誤。", "加入受限執行環境或 Visual Studio build log parser。"),
            ("詞彙檢索語意不足", "學生描述與教材字面差異大時可能漏檢。", "導入 embedding 與 reranker。"),
            ("LLM 回覆需控管", "可能直接給完整答案或使用未教語法。", "增加 Policy Agent 與回覆規則檢查。"),
            ("視覺 QA 受環境限制", "文件未能在本機完成 PNG 頁面檢查。", "安裝 LibreOffice 後重新執行 render_docx.py。"),
        ],
        [1.55, 2.05, 2.9],
    )

    doc.add_heading("八、結論", level=1)
    doc.add_paragraph(
        "本階段原型已可支援課程教材索引、章節限制 RAG、蘇格拉底式提示與直接提示對照模式，"
        "並通過核心單元測試與 API smoke test。系統已具備進入小規模課堂試用與學習成效實驗設計的基礎。"
    )
    doc.add_paragraph(
        "後續建議優先補強教材轉檔、向量檢索、互動紀錄、C 編譯器沙盒與 LLM 回覆政策檢查，"
        "以提高正式評估時的穩定性與研究可信度。"
    )

    doc.save(OUT / "測試評估報告.docx")


if __name__ == "__main__":
    build_report()
    print("created")
