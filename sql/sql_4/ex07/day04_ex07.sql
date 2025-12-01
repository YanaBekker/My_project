INSERT INTO public.person_visits
VALUES ((SELECT max(id) + 1 FROM public.person_visits), 
		(SELECT id FROM public.person WHERE name = 'Dmitriy'),
		(SELECT p.id FROM public.pizzeria AS p JOIN public.menu AS m ON p.id = m.pizzeria_id WHERE price < 800 AND p.name != 'Papa Johns' LIMIT 1), 
		'2022-01-08');

REFRESH MATERIALIZED VIEW mv_dmitriy_visits_and_eats;