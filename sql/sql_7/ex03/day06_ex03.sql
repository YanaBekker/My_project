CREATE UNIQUE INDEX idx_person_discounts_unique ON person_discounts (person_id, pizzeria_id);

EXPLAIN ANALYZE
SELECT 
	person_id, 
	pizzeria_id
FROM person_discounts
WHERE person_id = 1 OR pizzeria_id = 1;

/*
Index Only Scan using idx_person_discounts_unique on person_discounts  (cost=0.14..12.43 rows=2 width=16) (actual time=0.030..0.034 rows=2 loops=1)
  Filter: ((person_id = 1) OR (pizzeria_id = 1))
  Rows Removed by Filter: 13
  Heap Fetches: 15
Planning Time: 0.123 ms
Execution Time: 0.055 ms
*/