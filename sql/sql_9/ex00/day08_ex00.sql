-- session 1
-- Начинаем транзакция, выводим текущее состояние таблицы и обновляем значение рейтинга
begin;
select * from pizzeria;
update pizzeria
set rating = 5 where name = 'Pizza Hut';

-- Вывод обновленное значение
select * from pizzeria;

-- session 2
-- Выводим таблицу пиццерии
select * from pizzeria;

-- session 1
-- Коммитим изменения
commit;

-- session 2
-- Выводим таблицу пиццерии
select * from pizzeria;