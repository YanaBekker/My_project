COMMENT ON TABLE person_discounts IS 
'Stores personalized discounts for customers at specific pizzerias. 
Enables targeted marketing and customer loyalty programs.';

COMMENT ON COLUMN person_discounts.id IS 
'Primary key identifier for discount records. Unique across all discount entries.';

COMMENT ON COLUMN person_discounts.person_id IS 
'References the customer (person) who receives the discount. Foreign key to person table.';

COMMENT ON COLUMN person_discounts.pizzeria_id IS 
'References the pizzeria offering the discount. Foreign key to pizzeria table.';

COMMENT ON COLUMN person_discounts.discount IS 
'Discount percentage value (e.g., 10.5 for 10.5% discount). Stored as numeric to support fractional percentages.';