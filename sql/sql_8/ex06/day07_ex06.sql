SELECT 
	pz."name",
	count(*) AS count_of_orders,
	round(AVG(price), 2) AS average_price,
	max(price) AS max_price,
	min(price) AS min_price
FROM menu AS m
JOIN person_order AS po ON m.id = po.menu_id 
JOIN pizzeria AS pz ON m.pizzeria_id = pz.id 
GROUP BY pz."name" 
ORDER BY pz."name";