#!/usr/bin/env bash
# 오늘 기록 폴더 만들기
set -e
cd "$(dirname "$0")"
days=(일 월 화 수 목 금 토)
dir="$(date +%Y-%m)/$(date +%d)"
mkdir -p "$dir"
if [ ! -f "$dir/README.md" ]; then
  sed "s/{{DATE}}/$(date +%Y-%m-%d) (${days[$(date +%w)]})/" TEMPLATE.md > "$dir/README.md"
fi
echo "📂 $dir"
code "$dir/README.md" 2>/dev/null || true
