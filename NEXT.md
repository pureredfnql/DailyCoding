> 코딩: 📚 학습 · 스택/큐 · SQL: 📚 학습 · 기본 조회(SELECT)
> 분량: 코딩 1 + SQL 1 (30~40분)
> 개념 노트: [스택/큐](notes/algo/stack-queue.md) · [SQL 기본 조회](notes/sql/select.md) — 풀기 전에 5분만 읽기

| 구분 | 문제 | 링크 |
|---|---|---|
| 코딩 | [프로그래머스] 올바른 괄호 | https://school.programmers.co.kr/learn/courses/30/lessons/12909 |
| SQL | [프로그래머스] 3월에 태어난 여성 회원 목록 출력하기 | https://school.programmers.co.kr/learn/courses/30/lessons/131120 |

**올바른 괄호 (코딩)**
- 쓰는 것: 스택 (또는 정수 카운터)
- 접근: `(`는 쌓고 `)`가 오면 짝을 하나 지운다고 생각해. 중간에 지울 게 없거나, 끝났는데 남아 있으면 실패.
- 팁: 문자열 길이가 최대 10만이라 O(n) 한 번 훑기면 충분. `)`부터 시작하는 경우 꼭 따져보기.

**3월에 태어난 여성 회원 목록 출력하기 (SQL)**
- 쓰는 것: `WHERE` 여러 조건(`AND`) · `MONTH()` · `DATE_FORMAT` · `ORDER BY`
- 접근: ① 출력 컬럼 ② 조건(생일 월, 성별, 전화번호) ③ 정렬 기준을 지문에서 먼저 뽑고 틀에 채우기
- 팁: "전화번호가 NULL인 경우는 제외"는 `<> NULL`이 아니라 `IS NOT NULL`. 날짜 출력 형식도 지문 예시 그대로.
