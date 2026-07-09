## Что сделал сегодня

Сегодня я добавил проверку, может ли рынок потенциально сматчить BUY и SELL ордера по конкретному ресурсу.

В `Market` появился метод:

`bool CanMatchOrdersForResource(const std::string& resourceName) const`

Метод ничего не меняет в рынке. Он только отвечает на вопрос:

“Есть ли потенциальная сделка по этому ресурсу?”

## Условие потенциальной сделки

Сделка потенциально возможна, если:

`best BUY price >= best SELL price`

Пример:

- best BUY Gold = 200
- best SELL Gold = 180

Сделка возможна, потому что покупатель готов купить дороже, чем продавец готов продать.

Другой пример:

- best BUY Gold = 150
- best SELL Gold = 180

Сделка невозможна, потому что покупатель готов купить максимум за 150, а продавец хочет минимум 180.

## Как работает метод

Логика `CanMatchOrdersForResource`:

1. Если `resourceName` пустой — вернуть `false`.
2. Найти best BUY по ресурсу.
3. Найти best SELL по ресурсу.
4. Если best BUY не найден — вернуть `false`.
5. Если best SELL не найден — вернуть `false`.
6. Если best BUY price >= best SELL price — вернуть `true`.
7. Иначе вернуть `false`.

## Почему это важно

Это первый маленький шаг к matching engine.

Но на этом этапе мы ещё не исполняем сделки.

Метод только проверяет возможность сделки, но не делает:

- списание денег;
- изменение quantity;
- удаление ордеров;
- создание Trade;
- создание Transaction.

## Что закрепил

- Как строить бизнес-условие поверх уже готовых методов.
- Почему лучше переиспользовать `FindBestBuyOrderForResource` и `FindBestSellOrderForResource`, а не дублировать поиск.
- Как обрабатывать `nullptr`.
- Почему read-only методы должны быть `const`.
- Почему matching нужно делать постепенно, а не сразу большим куском.

## Проверка в main.cpp

Были проверены сценарии:

- Gold: best BUY ниже best SELL, значит match невозможен.
- Wood: best BUY выше или равен best SELL, значит match возможен.
- Stone: ресурса нет, значит match невозможен.
- Пустой resourceName: match невозможен.

## Текущий результат

Для Gold:

- best BUY = 150
- best SELL = 180
- `CanMatchOrdersForResource("Gold") = false`

Для Wood:

- best BUY = 20
- best SELL = 15
- `CanMatchOrdersForResource("Wood") = true`

Для Stone:

- нет BUY;
- нет SELL;
- `CanMatchOrdersForResource("Stone") = false`