let mode = "socratic";

const result = document.querySelector("#result");
const stats = document.querySelector("#stats");
const form = document.querySelector("#debug-form");

document.querySelectorAll(".mode-switch button").forEach((button) => {
  button.addEventListener("click", () => {
    document.querySelectorAll(".mode-switch button").forEach((item) => item.classList.remove("active"));
    button.classList.add("active");
    mode = button.dataset.mode;
  });
});

fetch("/api/stats")
  .then((response) => response.json())
  .then((data) => {
    stats.textContent = `已索引 ${data.documents} 份教材，切成 ${data.chunks} 個檢索片段。`;
  })
  .catch(() => {
    stats.textContent = "教材索引讀取失敗，請確認 Material 目錄存在。";
  });

form.addEventListener("submit", async (event) => {
  event.preventDefault();
  result.textContent = "檢索教材並產生回覆中...";
  const payload = {
    mode,
    chapter: document.querySelector("#chapter").value,
    question: document.querySelector("#question").value,
    code: document.querySelector("#code").value,
    error: document.querySelector("#error").value,
  };
  const response = await fetch("/api/assist", {
    method: "POST",
    headers: { "Content-Type": "application/json" },
    body: JSON.stringify(payload),
  });
  render(await response.json());
});

function render(data) {
  result.classList.remove("empty");
  result.innerHTML = "";
  addBlock("摘要", `<p>${escapeHtml(data.summary)}</p>`);
  if (data.guidingQuestions) {
    addBlock("引導問題", list(data.guidingQuestions));
  }
  if (data.courseHints) {
    addBlock("教材提示", list(data.courseHints));
  }
  if (data.likelyCauses) {
    addBlock("可能原因", list(data.likelyCauses));
  }
  if (data.courseScope) {
    addBlock("檢索來源", list(data.courseScope), "reference");
  }
  if (data.references) {
    addBlock(
      "檢索來源",
      data.references
        .map(
          (ref) =>
            `<div class="reference block"><strong>第 ${ref.chapter || "?"} 章 ${escapeHtml(ref.kind)}：${escapeHtml(
              ref.title
            )}</strong><pre>${escapeHtml(ref.excerpt)}</pre></div>`
        )
        .join(""),
      "reference"
    );
  }
  if (data.llmDraft) {
    addBlock("LLM 草稿", `<pre>${escapeHtml(data.llmDraft)}</pre>`);
  }
  if (data.nextStep) {
    addBlock("下一步", `<p>${escapeHtml(data.nextStep)}</p>`);
  }
}

function addBlock(title, html, className = "") {
  const node = document.createElement("section");
  node.className = `block ${className}`.trim();
  node.innerHTML = `<h3>${title}</h3>${html}`;
  result.appendChild(node);
}

function list(items) {
  return `<ul>${items.map((item) => `<li>${escapeHtml(item)}</li>`).join("")}</ul>`;
}

function escapeHtml(value) {
  return String(value)
    .replaceAll("&", "&amp;")
    .replaceAll("<", "&lt;")
    .replaceAll(">", "&gt;")
    .replaceAll('"', "&quot;")
    .replaceAll("'", "&#039;");
}
