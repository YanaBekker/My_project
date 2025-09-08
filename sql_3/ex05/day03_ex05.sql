WITH 
andrey_order AS (
	SELECT pz.name AS pizzeria_name
	FROM person_order AS po JOIN person AS p ON p.id = po.person_id 
	                        JOIN menu AS m ON m.id = po.menu_id 
	                        JOIN pizzeria AS pz ON pz.id = m.pizzeria_id 
	WHERE p.name = 'Andrey'
),
andrey_visits AS (
	SELECT pz.name AS pizzeria_name
	FROM person_visits AS pv JOIN person AS p ON p.id = pv.person_id 
	                        JOIN pizzeria AS pz ON pz.id = pv.pizzeria_id
	WHERE p.name = 'Andrey'
)
SELECT pizzeria_name
FROM andrey_visits
EXCEPT 
SELECT pizzeria_name
FROM andrey_order
ORDER BY pizzeria_name;