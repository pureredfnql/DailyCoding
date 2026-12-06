-- 의도: LIKE '접두어%'로 "~로 시작하는" 조건 + ORDER BY
-- 내 풀이와 차이: '강원도 %'(공백 포함) 대신 '강원도%'. 공백 형식이 다른 데이터가 있어도 안전.

SELECT FACTORY_ID,
       FACTORY_NAME,
       ADDRESS
FROM FOOD_FACTORY
WHERE ADDRESS LIKE '강원도%'
ORDER BY FACTORY_ID ASC;
