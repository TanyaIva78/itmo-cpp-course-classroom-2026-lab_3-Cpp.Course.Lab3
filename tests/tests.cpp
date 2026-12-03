#include <catch2/catch_approx.hpp>     // Для удобного сравнения дробных чисел с погрешностью (Approx)
#include <catch2/catch_test_macros.hpp> // Основные макросы тестов (TEST_CASE, REQUIRE)
#include <memory>                       // Для создания умных указателей (std::make_unique)
#include <numbers>                      // Для стандартного числа Пи (std::numbers::pi)
#include <sstream>                      // Для проверки вывода статистики в строку (std::ostringstream)

// Подключаем все заголовочные файлы нашей библиотеки
#include "lab3/body/box.hpp"
#include "lab3/body/cylinder.hpp"
#include "lab3/body/sphere.hpp"
#include "lab3/body/world.hpp"

using namespace lab3::body;
using Catch::Approx;

// 1. Тестируем ШАР (Sphere)
TEST_CASE("Проверка класса Sphere (Шар)", "[sphere]")
{
    // Создаём шар с радиусом 1.0 и плотностью 2.5
    Sphere s(1.0, 2.5);

    // Проверяем, что геттеры возвращают переданные при создании числа
    REQUIRE(s.radius() == Approx(1.0));
    REQUIRE(s.density() == Approx(2.5));

    // Проверяем формулу объёма: V = (4/3) * pi * r^3
    double expectedVolume = (4.0 / 3.0) * std::numbers::pi * 1.0 * 1.0 * 1.0;
    REQUIRE(s.volume() == Approx(expectedVolume));

    // Проверяем формулу массы: m = плотность * объём
    double expectedMass = 2.5 * expectedVolume;
    REQUIRE(s.mass() == Approx(expectedMass));

    // Проверяем, что текстовое описание не пустое и содержит слово "Sphere"
    std::string text = s.describe();
    REQUIRE_FALSE(text.empty());
    REQUIRE(text.find("Sphere") != std::string::npos);
}

// 2. Тестируем ПАРАЛЛЕЛЕПИПЕД (Box)
TEST_CASE("Проверка класса Box (Параллелепипед)", "[box]")
{
    // Создаём коробку со сторонами 2, 3, 4 и плотностью 1.5
    Box b(2.0, 3.0, 4.0, 1.5);

    // Проверяем геттеры размеров и плотности
    REQUIRE(b.width() == Approx(2.0));
    REQUIRE(b.height() == Approx(3.0));
    REQUIRE(b.depth() == Approx(4.0));
    REQUIRE(b.density() == Approx(1.5));

    // Объём = 2 * 3 * 4 = 24.0; Масса = 1.5 * 24.0 = 36.0
    REQUIRE(b.volume() == Approx(24.0));
    REQUIRE(b.mass() == Approx(36.0));

    // Проверяем, что описание не пустое
    REQUIRE_FALSE(b.describe().empty());
}

// 3. Тестируем ЦИЛИНДР (Cylinder)
TEST_CASE("Проверка класса Cylinder (Цилиндр)", "[cylinder]")
{
    // Создаём цилиндр с радиусом 1.0, высотой 2.0 и плотностью 3.0
    Cylinder c(1.0, 2.0, 3.0);

    // Проверяем геттеры
    REQUIRE(c.radius() == Approx(1.0));
    REQUIRE(c.height() == Approx(2.0));
    REQUIRE(c.density() == Approx(3.0));

    // Объём = pi * r^2 * h = pi * 1 * 2
    double expectedVolume = std::numbers::pi * 1.0 * 1.0 * 2.0;
    REQUIRE(c.volume() == Approx(expectedVolume));

    // Масса = 3.0 * объём
    REQUIRE(c.mass() == Approx(3.0 * expectedVolume));

    // Проверяем, что описание не пустое
    REQUIRE_FALSE(c.describe().empty());
}

// 4. Тестируем ПУСТОЙ МИР (защита от деления на ноль)
TEST_CASE("Проверка пустого мира World", "[world]")
{
    World w;

    REQUIRE(w.count() == 0);
    REQUIRE(w.totalMass() == Approx(0.0));
    REQUIRE(w.totalVolume() == Approx(0.0));
    REQUIRE(w.avgMass() == Approx(0.0));
    REQUIRE(w.avgDensity() == Approx(0.0));
    REQUIRE(w.minMass() == Approx(0.0));
    REQUIRE(w.maxMass() == Approx(0.0));
    REQUIRE(w.minVolume() == Approx(0.0));
    REQUIRE(w.maxVolume() == Approx(0.0));
}

// 5. Тестируем МИР с несколькими разными телами (полиморфизм и статистика)
TEST_CASE("Проверка расчётов World для нескольких тел", "[world]")
{
    World w;

    // Добавляем в мир куб 2x2x2 (объём = 8, масса = 8) и шар r=1, p=2.5
    w.addBody(std::make_unique<Box>(2.0, 2.0, 2.0, 1.0));
    w.addBody(std::make_unique<Sphere>(1.0, 2.5));

    REQUIRE(w.count() == 2);

    double vBox = 8.0;
    double vSphere = (4.0 / 3.0) * std::numbers::pi;
    double mBox = 8.0;
    double mSphere = 2.5 * vSphere;

    // Проверяем все агрегированные характеристики из задания
    REQUIRE(w.totalVolume() == Approx(vBox + vSphere));
    REQUIRE(w.totalMass() == Approx(mBox + mSphere));
    REQUIRE(w.avgMass() == Approx((mBox + mSphere) / 2.0));
    REQUIRE(w.avgDensity() == Approx((mBox + mSphere) / (vBox + vSphere)));


    REQUIRE(w.minMass() == Approx(mBox));
    REQUIRE(w.maxMass() == Approx(mSphere));
    REQUIRE(w.minVolume() == Approx(vSphere));
    REQUIRE(w.maxVolume() == Approx(vBox));
}

// 6. Тестируем сборку структуры WorldStats и её вывод в поток <<
TEST_CASE("Проверка структуры WorldStats и оператора вывода", "[world]")
{
    World w;
    w.addBody(std::make_unique<Box>(1.0, 1.0, 1.0, 2.0)); // Объём 1.0, масса 2.0

    WorldStats s = w.stats();

    REQUIRE(s.count == 1);
    REQUIRE(s.totalMass == Approx(2.0));
    REQUIRE(s.totalVolume == Approx(1.0));
    REQUIRE(s.avgMass == Approx(2.0));
    REQUIRE(s.avgDensity == Approx(2.0));

    // Проверяем, что оператор << успешно записывает статистику в строковый поток
    std::ostringstream out;
    out << s;
    std::string outputText = out.str();
    REQUIRE(outputText.find("Bodies:") != std::string::npos);
    REQUIRE(outputText.find("Total mass:") != std::string::npos);
}
