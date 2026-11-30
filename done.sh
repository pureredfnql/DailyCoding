#!/usr/bin/env bash
# 오늘 기록 커밋 + 푸시
set -e
cd "$(dirname "$0")"
git add .
git commit -m "${1:-$(date +%m/%d) 기록}"
git push
