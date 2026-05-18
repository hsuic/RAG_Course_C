# C 程式設計課即時 Debug 輔助系統

本系統是一個 web-based 原型，啟動時會從專案根目錄的 `Material` 讀取投影片、範例程式、習題程式與文字檔，建立章節受限的本機 RAG 索引。學生輸入目前課程章節、C 程式碼與錯誤訊息後，系統會只檢索已教範圍，並提供蘇格拉底式引導或直接提示兩種模式。

## 啟動方式

```powershell
cd D:\course\AIApplication\codex\CourseC\Code
powershell -ExecutionPolicy Bypass -File .\start_server.ps1
```

開啟：

```text
http://127.0.0.1:8000
```

## LLM 設定

沒有 API key 時，系統會使用本機規則與 RAG 檢索結果產生可測試回覆。若要接上 OpenAI-compatible LLM，可設定：

```powershell
$env:OPENAI_API_KEY="..."
$env:OPENAI_MODEL="gpt-4.1-mini"
```

如使用其他相容服務，可另外設定 `OPENAI_BASE_URL`。

## 課程限制

Visual Studio 2022 的 C 程式需提醒學生在第一列加入：

```c
#define _CRT_SECURE_NO_WARNINGS
```

系統回覆會依學生輸入章節限制檢索範圍，避免使用尚未學到的語法。
