CREATE MATERIALIZED VIEW mv_dmitriy_visits_and_eats AS 
SELECT piz.name AS pizzeria_name
FROM person p JOIN person_visits pv ON p.id = pv.person_id 
			  JOIN pizzeria piz ON pv.pizzeria_id = piz.id
			  JOIN menu m ON m.pizzeria_id = piz.id
WHERE pv.visit_date = '2022-01-08' AND m.price < 800 AND p.name = 'Dmitriy';