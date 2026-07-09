## Что сделал сегодня

Сегодня я добавил поиск лучших ордеров по конкретному ресурсу.

В `Market` появились методы:

- `CountOrdersByResource(const std::string& resourceName) const`
- `FindBestBuyOrderForResource(const std::string& resourceName) const`
- `FindBestSellOrderForResource(const std::string& resourceName) const`

Теперь рынок умеет искать best BUY и best SELL не только глобально, но и отдельно для Gold, Wood, Stone и других ресурсов.

## Зачем это нужно

Раньше `FindBestBuyOrder()` и `FindBestSellOrder()` искали лучшие ордера по всему рынку.

Но это недостаточно для будущего matching engine.

Пример неправильной пары:

`BUY Gold price 200`

`SELL Wood price 10`

Эти ордера нельзя матчить, потому что ресурсы разные.

Поэтому перед исполнением сделок рынок должен уметь искать лучшие ордера по конкретному ресурсу.

## Best BUY по ресурсу

Best BUY для ресурса — это BUY-ордер по этому ресурсу с максимальной ценой.

Пример для Gold:

- Gold BUY price 100
- Gold BUY price 150

Best BUY для Gold — price 150.

## Best SELL по ресурсу

Best SELL для ресурса — это SELL-ордер по этому ресурсу с минимальной ценой.

Пример для Gold:

- Gold SELL price 200
- Gold SELL price 180

Best SELL для Gold — price 180.

## Что закрепил

- Передачу строки как `const std::string&`.
- Почему read-only методы должны быть `const`.
- Как фильтровать ордера по `resourceName`.
- Как искать best BUY по максимальной цене.
- Как искать best SELL по минимальной цене.
- Как безопасно возвращать `nullptr`, если ресурс не найден.
- Почему нельзя сравнивать ордера по разным ресурсам перед matching engine.

## Проверка в main.cpp

В `main.cpp` были проверены сценарии:

- Gold BUY price 100
- Gold BUY price 150
- Gold SELL price 200
- Gold SELL price 180
- Wood BUY price 20
- Wood SELL price 15
- invalid order
- duplicate order
- unknown resource Stone

Ожидаемые результаты:

- Gold count: 4
- Gold best BUY: 150
- Gold best SELL: 180
- Wood count: 2
- Wood best BUY: 20
- Wood best SELL: 15
- Stone count: 0
- Stone best BUY: nullptr
- Stone best SELL: nullptr

## Важный нюанс

Методы возвращают `const Order*`.

Это non-owning pointer на объект внутри `std::vector<Order>`.

Такой указатель нельзя хранить долго, потому что после добавления новых ордеров vector может перераспределить память, и старый указатель станет невалидным.