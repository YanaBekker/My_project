set enable_seqscan = OFF;

CREATE INDEX idx_person_name ON person (UPPER(name));

EXPLAIN ANALYZE
SELECT *
FROM person p
WHERE UPPER(p.name) = 'ANNA';

/*
Index Scan using idx_person_name on person p  (cost=0.14..8.15 rows=1 width=108) (actual time=0.341..0.345 rows=1 loops=1)
  Index Cond: (upper((name)::text) = 'ANNA'::text)
Planning Time: 0.201 ms
Execution Time: 0.383 ms
*/