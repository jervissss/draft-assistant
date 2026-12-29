# data — снапшоты глобальных данных (OpenDota, без токена)
Скачано: 2026-12-27. Файлы коммитим, чтобы парсинг был воспроизводимым офлайн.
Обновление — curl-командами в конце; качаем байт-в-байт, НЕ через JSON-viewer.

## heroes.json
GET https://api.opendota.com/api/heroes
Массив всех героев. Берём:
- id — числовой id; им говорят API и GSI.
- localized_name — человеческое имя для вывода.
- name — внутренний npc_dota_hero_* (пригодится для иконок/CDN).
Игнорируем пока: primary_attr, attack_type, roles, legs (не нужны для скоринга v0).
Назначение: словарь id → имя.

## heroStats.json
GET https://api.opendota.com/api/heroStats
По каждому герою счётчики по медалям: N_pick / N_win, N=1..8
(1 Herald, 2 Guardian, 3 Crusader, 4 Archon, 5 Legend, 6 Ancient, 7 Divine, 8 Immortal).
Берём: id, localized_name, N_pick, N_win.
Игнорируем: pro_*, turbo_*, pub_* и *_trend (другие режимы/агрегаты),
базовые статы (base_*, *_gain, vision и т.п.) — не для скоринга.
cm_enabled — доступность в Captain's Mode; позже используем как фильтр.

## Как считаем WR
WR героя в бремете b = b_win / b_pick.
Объединение «медаль ±1»: складываем pick и win по трём брекетам, ПОТОМ делим.
Не усредняем готовые проценты — у брекетов разный размер выборки.
Защита: если суммарный pick == 0, WR недоступен → fallback.
В этом снапшоте 8_pick = 0 у всех героев, поэтому защита обязательна.

## Обновление
curl -o data/heroes.json https://api.opendota.com/api/heroes
curl -o data/heroStats.json https://api.opendota.com/api/heroStats