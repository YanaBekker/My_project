SELECT name
FROM public.v_persons_female AS vf
UNION ALL
SELECT name 
FROM public.v_persons_male AS vm
ORDER BY name;