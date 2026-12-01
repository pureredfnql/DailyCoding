# SQL 기본 조회 (SELECT)

## 한 줄 요약

테이블에서 원하는 **행**(WHERE)과 **열**(SELECT)을 골라, **정렬**(ORDER BY)해서, 필요하면 **몇 개만**(LIMIT) 보여준다.

## 쿼리 실행 순서 — 이것부터 다시 기억하기

```
FROM → WHERE → GROUP BY → HAVING → SELECT → ORDER BY → LIMIT
```

- 그래서 `WHERE`에서는 `SELECT`에서 만든 별칭을 못 쓴다.
- `ORDER BY`는 `SELECT` 다음이라 별칭을 쓸 수 있다 (MySQL).

## 언제 쓰나 — 문제에서 보이는 신호

| 지문 표현 | 문법 |
|---|---|
| "~인 것만", "~이고", "~이거나" | `WHERE` + `AND` / `OR` |
| "~ 중 하나에 해당하는" | `IN (...)` |
| "~ 이상 ~ 이하" | `BETWEEN a AND b` (양 끝 포함) |
| "~가 들어간", "~로 시작하는" | `LIKE '%x%'`, `LIKE 'x%'` |
| "~순으로, 같다면 ~순으로" | `ORDER BY a, b DESC` |
| "상위 N개", "가장 ~한 하나" | `ORDER BY` + `LIMIT N` |
| "중복 없이" | `DISTINCT` |
| "날짜를 2022-01-01 형식으로" | `DATE_FORMAT(d, '%Y-%m-%d')` |

## 문법 정리 (MySQL)

```sql
SELECT 컬럼1, 컬럼2 AS 별칭
FROM 테이블
WHERE 조건1
  AND (조건2 OR 조건3)
ORDER BY 컬럼1 ASC, 컬럼2 DESC
LIMIT 3;
```

- 비교: `=`, `<>`(같지 않음), `<`, `>=`, `IN`, `BETWEEN`, `LIKE`, `IS NULL`
- 날짜 일부 꺼내기: `YEAR(d)`, `MONTH(d)`, `DAY(d)`
- 날짜 형식 바꾸기: `DATE_FORMAT(d, '%Y-%m-%d')` (`%Y` 4자리 연도, `%m` 월, `%d` 일)
- 문자열은 작은따옴표 `'...'`

예시 (가상의 테이블 `STUDENT(ID, NAME, GRADE, SCORE, JOIN_DATE)`):

```sql
-- 3학년 중 80점 이상인 학생을 점수 높은 순, 같으면 이름순으로 5명
SELECT ID, NAME, SCORE
FROM STUDENT
WHERE GRADE = 3
  AND SCORE >= 80
ORDER BY SCORE DESC, NAME ASC
LIMIT 5;

-- 2024년 3월에 가입한 학생의 이름과 가입일(YYYY-MM-DD)
SELECT NAME, DATE_FORMAT(JOIN_DATE, '%Y-%m-%d') AS JOIN_DATE
FROM STUDENT
WHERE YEAR(JOIN_DATE) = 2024
  AND MONTH(JOIN_DATE) = 3
ORDER BY ID;
```

## 대표 쿼리 틀

```sql
SELECT [출력 컬럼 — 지문에 나온 순서·이름 그대로]
FROM [테이블]
WHERE [조건]
ORDER BY [1차 기준] [ASC|DESC], [2차 기준] [ASC|DESC];
```

지문을 읽으면서 **① 출력 컬럼 ② 조건 ③ 정렬**을 따로 표시해두고 틀에 채운다.

## 자주 하는 실수

- 출력 컬럼의 **순서·이름(별칭)** 이 지문과 다르면 오답이다.
- **2차 정렬 누락**: "같다면 ~순으로"를 놓치기 쉽다.
- `AND`와 `OR`를 섞을 때 괄호를 빼먹음: `A AND B OR C`는 `(A AND B) OR C`로 해석된다.
- 날짜 출력 형식: 예시 출력이 `2022-05-01`인데 그냥 출력하면 시간까지 붙는다 → `DATE_FORMAT`.
- `= NULL`은 항상 거짓이다 → `IS NULL` (NULL 처리 주제에서 자세히).

## 접근 팁

- 먼저 **테이블 구조(컬럼명·자료형)** 와 **예시 출력**을 본다.
- 실행한 뒤 예시 출력과 컬럼 순서·형식을 한 줄씩 비교한다.
- 막히면 조건을 하나씩 빼고 실행해보면서 어디서 결과가 달라지는지 찾는다.

## 푼 문제

| 날짜 | 문제 | 구간 | 결과 |
|---|---|---|---|
