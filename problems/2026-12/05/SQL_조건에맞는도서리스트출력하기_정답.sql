-- 의도: WHERE 두 조건(AND) + YEAR()로 연도 비교 + DATE_FORMAT으로 출력 형식 맞추기
-- 내 풀이와 차이: DATE_FORMAT으로 출력 형식을 명시. 컬럼이 DATE 타입이면 없어도 통과하지만,
-- DATETIME이면 시간까지 붙어서 오답이 되니까 습관적으로 맞춰두는 게 안전하다.

SELECT BOOK_ID,
       DATE_FORMAT(PUBLISHED_DATE, '%Y-%m-%d') AS PUBLISHED_DATE
FROM BOOK
WHERE CATEGORY = '인문'
  AND YEAR(PUBLISHED_DATE) = 2021
ORDER BY PUBLISHED_DATE ASC;
