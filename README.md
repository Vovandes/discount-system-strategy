# DiscountSystem – гибкая система расчёта скидок

Учебный проект на C++20, демонстрирующий паттерн **Strategy**,
полиморфизм, умные указатели и изоляцию бизнес-логики.

## 📌 Что внутри

- Абстрактный интерфейс `DiscountStrategy`
- Конкретные стратегии: без скидки, процентная, фиксированная, по лояльности
- Класс `Order`, меняющий поведение расчёта цены «на лету»
- Полное разделение интерфейсов и реализаций
- Валидация входных данных на этапе конструирования стратегий
- Чистый C++20, `std::format`, `[[nodiscard]]`, `explicit`

## 🏗️ Сборка и запуск

### Обычная сборка (Release)

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
./discount_app   # или discount_app.exe
```

### Debug с санитайзерами

```bash
mkdir build-asan && cd build-asan
cmake .. -DENABLE_ASAN=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build .
./discount_app
```

Программа выведет демонстрацию работы разных стратегий для одного заказа.

## 📁 Структура проекта

```
DiscountSystem/
├── include/
│   ├── discount_strategy.hpp
│   ├── no_discount.hpp
│   ├── percentage_discount.hpp
│   ├── fixed_discount.hpp
│   ├── loyalty_discount.hpp
│   └── order.hpp
├── src/
│   ├── order.cpp
│   └── main.cpp
├── CMakeLists.txt
└── README.md
```

## 🧠 Паттерн Strategy

Интерфейс `DiscountStrategy` определяет контракт расчёта цены.  
Класс `Order` владеет указателем на текущую стратегию (`std::unique_ptr<DiscountStrategy>`)  
и делегирует ей расчёт итоговой цены. Стратегию можно заменить в любой момент без изменения кода заказа.

## 📚 Используемые технологии

- C++20
- CMake 3.20+
- `std::unique_ptr`
- `std::format`
- Паттерн Strategy

## 📝 Автор

VS – учебный проект
```