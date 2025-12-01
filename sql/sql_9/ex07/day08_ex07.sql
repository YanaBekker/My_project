-- Session 1
-- Начало транзакции и вывод уровня изоляции
begin;
SHOW TRANSACTION ISOLATION LEVEL;

-- Session 2
-- Начало транзакции и вывод уровня изоляции
begin;
SHOW TRANSACTION ISOLATION LEVEL;

-- Session 1
-- Измненение значения рейтинга, где id = 1
update pizzeria
set rating = 1 where id = 1;

-- Session 2
-- Измненение значения рейтинга, где id = 2
update pizzeria
set rating = 2 where id = 2;

-- Session 2
-- Измненение значения рейтинга, где id = 1
update pizzeria
set rating = 1 where id = 1;
-- Вылезла ошибка

-- Session 1
-- Измненение значения рейтинга, где id = 2
update pizzeria
set rating = 2 where id = 2;