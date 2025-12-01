CREATE VIEW v_persons_female AS
	SELECT *
	FROM public.person
	WHERE gender = 'female';

CREATE VIEW v_persons_male AS
	SELECT *
	FROM public.person
	WHERE gender = 'male';