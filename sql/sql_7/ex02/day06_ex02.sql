SELECT
	p."name",
	m."pizza_name",
	m.price,
	ROUND(m.price*(1 - pd.discount/100)) AS "discount_price",
	pz."name" AS "pizzeria_name"
FROM pizzeria AS pz 
JOIN menu AS m ON pz.id = m.pizzeria_id
JOIN person_discounts AS pd ON pz.id = pd.pizzeria_id
JOIN person AS p ON p.id = pd.person_id
ORDER BY p."name", m."pizza_name"; 