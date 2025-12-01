(SELECT 
	pz."name", 
	count(*),
	'order' AS "action_type"
FROM person_order AS po
JOIN menu AS m ON m.id = po.menu_id 
JOIN pizzeria AS pz ON m.pizzeria_id = pz.id 
GROUP BY pz."name"
ORDER BY count(*) DESC
LIMIT 3)
UNION
(SELECT 
	pz."name", 
	count(*),
	'visit' AS "action_type"
FROM person_visits AS pv
JOIN pizzeria AS pz ON pv.pizzeria_id = pz.id 
GROUP BY pz."name"
ORDER BY count(*) DESC
LIMIT 3)
ORDER BY action_type, count DESC;