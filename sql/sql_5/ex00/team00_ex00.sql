-- Создание таблицы 
CREATE TABLE map (
    point1 CHAR,
    point2 CHAR,
    cost INTEGER
);

-- Заполнение данными 
INSERT INTO map (point1, point2, cost) 
VALUES 
('a', 'b', 10),
('b', 'a', 10),
('a', 'd', 20),
('d', 'a', 20),
('b', 'd', 25),
('d', 'b', 25),
('a', 'c', 15),
('c', 'a', 15),
('b', 'c', 35),
('c', 'b', 35),
('d', 'c', 30),
('c', 'd', 30);

-- Рекурсивный запрос 
with recursive t1 as (
 select point1::text as path, point1, point2, cost from map
 where point1 = 'a'
 union
 select (t1.path || ',' || map.point1)::text as p1, map.point1, map.point2, t1.cost + map.cost
 from t1 
 join map on t1.point2 = map.point1
 where path not like ('%' || map.point1 || '%')
)
select cost as total_cost, '{' || path || ',a}' as tour from t1
 where point2 = 'a' and length(path) = 7 and 
 cost = (select cost from t1 where point2 = 'a' and length(path) = 7 order by 1 limit 1)
 order by total_cost, tour;
