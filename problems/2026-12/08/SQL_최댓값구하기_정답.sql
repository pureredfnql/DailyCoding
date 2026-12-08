-- 의도: MAX()로 가장 최근 날짜(값 하나) + 지문이 정한 한글 별칭
-- 내 풀이와 차이: 없음. 끝에 세미콜론만 붙임.

SELECT MAX(DATETIME) AS 시간
FROM ANIMAL_INS;
