# 2026-12-01 (화)

## 📌 오늘 문제

> 📚 학습 구간 · 스택/큐 · 코딩 1 + SQL 1 (30~40분)
> 개념 노트: [notes/stack-queue.md](../../../notes/algo/stack-queue.md) — 풀기 전에 5분만 읽기

| 구분 | 문제 | 링크 |
|---|---|---|
| 코딩 | [프로그래머스] 같은 숫자는 싫어 | https://school.programmers.co.kr/learn/courses/30/lessons/12906 |
| SQL | [프로그래머스] SQL 고득점 Kit · SELECT에서 안 푼 첫 문제 | https://school.programmers.co.kr/learn/challenges?tab=sql_practice_kit |

**같은 숫자는 싫어**
- 쓰는 것: 스택 (또는 `vector`를 스택처럼)
- 접근: "지금까지 남긴 결과"를 쌓아간다고 생각해. 새 숫자를 넣을지는 맨 위 값만 보면 정할 수 있어.
- 팁: 비어 있을 때 `top()`/`back()`을 부르면 안 되니까 `empty()`부터 확인.


> SQL 개념 노트: [SQL 기본 조회](../../../notes/sql/select.md) — 풀기 전에 5분만 읽기

**SQL (기본 조회 · SELECT) — 📚 학습 구간**
- 쓰는 것: `SELECT` · `WHERE` · `ORDER BY` (필요하면 `LIMIT`, `DATE_FORMAT`)
- 접근: 지문에서 ① 출력 컬럼 ② 조건 ③ 정렬 기준을 먼저 따로 표시하고 틀에 채우기
- 팁: 출력 컬럼 순서·이름과 정렬 조건(2차 정렬 포함)은 지문 그대로. 하나라도 다르면 오답.

## ✍️ 결과

| 구분 | 문제 | 실제 유형 | 내가 본 유형 | 결과 | 시간 | 못 푼 이유 / 메모 |
|---|---|---|---|---|---|---|
| 코딩 | 같은 숫자는 싫어 | 스택/큐 | - | ✅ | | 스택 대신 직전 값 비교로 풂 |
| SQL | 평균 일일 대여 요금 구하기 | SELECT | - | ✅ | | `ROUND(AVG(...))` |
