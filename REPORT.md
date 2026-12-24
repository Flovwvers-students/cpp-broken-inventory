# Отчёт по заданию «Сломанный инвентарь»

**ФИО:** Ролинская Диана
**Группа:** 24/2

## Ошибка → Причина → Исправление → Проверка

1. **Отрицательные значения характеристик**
   - Причина: в конструкторах и сеттерах не было проверок на отрицательные числа.
   - Исправление: добавлено тернарное условие `(value < 0 ? 0 : value)`.
   - Проверка: `assert(sword.GetDamage() == 0)`, `assert(shield.GetDefense() == 0)`, `assert(potion.GetHealing() == 0)`, `assert(negativeQuantityItem.GetQuantity() == 0)`.

2. **Отсутствие полиморфизма (`Use`)**
   - Причина: в базовом классе `Item` метод `Use()` не был помечен как `virtual`.
   - Исправление: добавлено `virtual` в `Item` и `override` в наследниках.
   - Проверка: `assert(emptyNameItem.Use() == "Item: ")`, `assert(shield.Use() == "Equip: Shield")`, `assert(messages[0] == "Attack: Sword")`.

3. **Логика зелья (`Potion`)**
   - Причина: зелье увеличивало количество вместо уменьшения, а при нуле возвращало `Drink` вместо `Empty`.
   - Исправление: уменьшение количества и проверка на 0.
   - Проверка: `assert(secondPotion.GetQuantity() == 0)`, `assert(secondPotion.Use() == "Empty: P2")`, `assert(secondPotion.GetQuantity() == 0)`.

4. **Метод `Inventory::Add`**
   - Причина: возвращал `true` даже при добавлении `nullptr` или дубликата.
   - Исправление: проверки, возврат `false` при ошибке.
   - Проверка: `assert(!inventory.Add(nullptr))`, `assert(!inventory.Add(&sword))`.

5. **Метод `Inventory::GetSize`**
   - Причина: возвращал размер вектора + 1.
   - Исправление: убран `+ 1`.
   - Проверка: `assert(inventory.GetSize() == 0)`, `assert(inventory.GetSize() == 1)`, `assert(inventory.GetSize() == 3)`.

6. **Метод `Inventory::Find`**
   - Причина: логика была инвертирована (`!=` вместо `==`).
   - Исправление: изменено на `==`.
   - Проверка: `assert(inventory.Find("Sword") == &sword)`, `assert(inventory.Find("sword") == nullptr)`, `assert(inventory.Find("Unknown") == nullptr)`.

7. **Метод `Inventory::Remove`**
   - Причина: использовался `pop_back()`, удаляющий последний элемент, вместо указанного индекса.
   - Исправление: использован `erase(m_items.begin() + index)`.
   - Проверка: удаление среднего (`assert(removeInventory.Remove(1))`, оба оставшихся указателя), первого (`assert(removeInventory.Remove(0))`), последнего (`assert(removeInventory.Remove(0))` при размере 1), неверного индекса (`assert(!removeInventory.Remove(5))`).

8. **Метод `Inventory::Clear`**
   - Причина: метод был пустым.
   - Исправление: добавлен `m_items.clear()`.
   - Проверка: `assert(removeInventory.GetSize() == 0)` после `Clear()`, повторный `Clear()`.

## Модель невладения объектами

`Inventory` хранит `Item*` и не владеет предметами. Все предметы (`sword`, `otherSword`, `shield`, `potion`, `firstPotion`, `secondPotion`, `firstWeapon`, `secondWeapon`, `thirdWeapon`) объявляются раньше соответствующих `Inventory` и живут дольше них. `Remove` и `Clear` удаляют только указатели из `std::vector<Item*>`, сами объекты не удаляются. Умные указатели, `new`/`delete`, клонирование не используются.

## Стиль

Классы разделены по заголовкам в `include/`: `item.h`, `weapon.h`, `armor.h`, `potion.h`, `inventory.h`; реализации — в `src/`. Методы — PascalCase (`Use`, `Add`, `GetSize`, `Find`, `Remove`, `Clear`, `UseAll`), поля — `m_camelCase`. Форматирование — Allman, 4 пробела. Поля `Item` в `private`, наследники работают через методы.

## Команды сборки

    cmake -S . -B build
    cmake --build build --config Debug
    ctest --test-dir build -C Debug --output-on-failure

## Результаты тестирования

Все тесты проходят: `All tests passed successfully!`
