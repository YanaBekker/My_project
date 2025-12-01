WITH no_meni_id AS (
	SELECT id AS menu_id
	FROM menu
	EXCEPT
	SELECT menu_id
	FROM person_order
)
SELECT pizza_name, price, piz.name AS pizzeria_name
FROM menu AS m JOIN pizzeria AS piz ON m.pizzeria_id = piz.id 
WHERE m.id IN (SELECT menu_id FROM no_meni_id) 
ORDER BY pizza_name, price;