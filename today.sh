#!/usr/bin/env bash
# 오늘 기록 폴더 만들고 오늘 문제(NEXT.md) 보여주기
set -e
cd "$(dirname "$0")"
days=(일 월 화 수 목 금 토)
dir="problems/$(date +%Y-%m)/$(date +%d)"
mkdir -p "$dir"
if [ ! -f "$dir/README.md" ]; then
  if [ -s NEXT.md ]; then
    P="$(sed "s#](notes/#](../../../notes/#g" NEXT.md)"
  else
    P="(정해진 문제 없음 — Claude Code에서 \`시작\`이라고 하면 정해줌)"
  fi
  D="$(date +%Y-%m-%d) (${days[$(date +%w)]})" P="$P" \
    awk '{ if ($0 == "__PROBLEMS__") print ENVIRON["P"]; else { gsub(/__DATE__/, ENVIRON["D"]); print } }' \
    problems/_template.md > "$dir/README.md"
fi
echo "📂 $dir"
echo
awk '/^## 📌/{f=1} /^## ✍️/{f=0} f' "$dir/README.md"
code "$dir/README.md" 2>/dev/null || true
