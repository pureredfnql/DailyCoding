# 2026-12-09 (수)

## 📌 오늘 문제

> 코딩: 📚 학습 · 힙 · SQL: 📚 학습 · 집계 함수(SUM, MAX, MIN)
> 분량: 코딩 1 + SQL 1 (30~40분)
> 개념 노트: [힙](../../../notes/algo/heap.md) · [SQL 집계 함수](../../../notes/sql/aggregate.md) — 풀기 전에 5분만 읽기

| 구분 | 문제 | 링크 |
|---|---|---|
| 코딩 | [LeetCode] 1046. Last Stone Weight | https://leetcode.com/problems/last-stone-weight/ |
| SQL | [프로그래머스] 가격이 제일 비싼 식품의 정보 출력하기 | https://school.programmers.co.kr/learn/courses/30/lessons/131115 |

**1046. Last Stone Weight (코딩)**
- 쓰는 것: 최대 힙 (`priority_queue<int>` 기본)
- 접근: 매번 가장 무거운 두 개가 필요하고 결과를 다시 넣으니 힙. 노트의 "패턴 1: 두 개 꺼내서 합쳐 다시 넣기"를 최대 힙 버전으로.
- 팁: LeetCode는 `class Solution`의 `lastStoneWeight(vector<int>& stones)`만 채우면 된다. 두 돌이 같으면 아무것도 안 넣고, 다 없어지면 `0`.

**가격이 제일 비싼 식품의 정보 출력하기 (SQL)**
- 쓰는 것: `MAX()` + 서브쿼리 (또는 `ORDER BY` + `LIMIT 1`)
- 접근: 이번엔 값 하나가 아니라 "그 행의 모든 정보" → 노트의 "최댓값 '행' 찾기" 부분 참고.
- 팁: `SELECT *, MAX(PRICE)`처럼 섞으면 다른 컬럼은 최댓값 행 것이 아니다.

## ✍️ 결과

| 구분 | 문제 | 실제 유형 | 내가 본 유형 | 결과 | 시간 | 못 푼 이유 / 메모 |
|---|---|---|---|---|---|---|
| 코딩 | 1046. Last Stone Weight | 힙 | - | ✅ | 5분 | 쉬웠음 |
| SQL | 가격이 제일 비싼 식품의 정보 출력하기 | 집계 함수 | - | ✅ | | 서브쿼리 문법을 살짝 까먹었는데 금방 기억해냄 |
