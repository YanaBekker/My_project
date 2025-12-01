SELECT 
	p."name",
	count(*) AS count_of_visits
FROM person_visits AS pv
JOIN person AS p ON pv.person_id = p.id 
GROUP BY p."name" 
HAVING count(*) > 3;