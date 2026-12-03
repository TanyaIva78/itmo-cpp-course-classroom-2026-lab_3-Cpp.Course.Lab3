#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <string>

// Подключаем заголовочные файлы библиотеки
#include "lab3/body/box.hpp"
#include "lab3/body/cylinder.hpp"
#include "lab3/body/sphere.hpp"
#include "lab3/body/world.hpp"

// Открываем пространство имён, чтобы не писать каждый раз lab3::body::
using namespace lab3::body;

// Очищаем ввод, если пользователь ввёл буквы вместо числа
void clearBadInput()
{
    std::cin.clear();

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main()
{
    World world; // Создаём наш мир, в котором будут храниться все тела

    // Настраиваем вывод дробных чисел: 3 знака после запятой
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "Программа запущена. Введите команду (add, list, stats, help, exit):\n";

    std::string cmd; // Переменная для хранения главной команды

    // Бесконечный цикл: читаем первое слово (команду) с клавиатуры
    while (true)
    {
        std::cout << "> ";

        if (!(std::cin >> cmd))
        {
            break;
        }
        // 1. Команда выхода из программы
        if (cmd == "exit")
        {
            std::cout << "Выход из программы.\n";
            break;
        }
        // 2. Команда вывода справки
        else if (cmd == "help")
        {
            std::cout << "Доступные команды:\n"
                      << "  add sphere RADIUS DENSITY\n"
                      << "  add box WIDTH HEIGHT DEPTH DENSITY\n"
                      << "  add cylinder RADIUS HEIGHT DENSITY\n"
                      << "  list\n"
                      << "  stats\n"
                      << "  exit\n";
        }
        // 3. Команда вывода списка всех тел в мире
        else if (cmd == "list")
        {
            if (world.count() == 0)
            {
                std::cout << "В мире пока нет ни одного тела.\n";
            }
            else
            {
                int number = 1; // Порядковый номер для красивого списка
                // Проходим по всем телам в мире
                for (const auto& body : world.bodies())
                {
                    // Просим каждое тело само описать себя и выводим на экран
                    std::cout << number << ". " << body->describe() << "\n";
                    number++;
                }
            }
        }
        // 4. Команда вывода общей статистики по миру
        else if (cmd == "stats")
        {
            if (world.count() == 0)
            {
                std::cout << "В мире пока нет тел для подсчёта статистики.\n";
            }
            else
            {
                // Выводим статистику (формат вывода уже описан в world.cpp)
                std::cout << world.stats();
            }
        }
        // 5. Команда добавления нового тела
        else if (cmd == "add")
        {
            std::string type; // Тип фигуры: sphere, box или cylinder
            std::cin >> type;

            // Если добавляем ШАР
            if (type == "sphere")
            {
                double radius = 0.0;
                double density = 0.0;

                // Пытаемся прочитать два числа с клавиатуры
                if (!(std::cin >> radius >> density))
                {
                    std::cout << "Ошибка: нужно ввести два числа (радиус и плотность).\n";
                    clearBadInput();
                    continue; // Возвращаемся в начало цикла
                }

                // Проверяем, что числа больше нуля
                if (radius <= 0 || density <= 0)
                {
                    std::cout << "Ошибка: радиус и плотность должны быть больше нуля.\n";
                    continue;
                }

                // Создаём шар в динамической памяти и передаём во владение миру
                world.addBody(std::make_unique<Sphere>(radius, density));
                std::cout << "Added sphere: r=" << radius << ", density=" << density << "\n";
            }
            // Если добавляем ПАРАЛЛЕЛЕПИПЕД
            else if (type == "box")
            {
                double width = 0.0;
                double height = 0.0;
                double depth = 0.0;
                double density = 0.0;

                // Пытаемся прочитать четыре числа с клавиатуры
                if (!(std::cin >> width >> height >> depth >> density))
                {
                    std::cout << "Ошибка: нужно ввести четыре числа (ширина, высота, глубина, плотность).\n";
                    clearBadInput();
                    continue;
                }

                // Проверяем, что все числа больше нуля
                if (width <= 0 || height <= 0 || depth <= 0 || density <= 0)
                {
                    std::cout << "Ошибка: размеры и плотность должны быть больше нуля.\n";
                    continue;
                }

                // Создаём параллелепипед и передаём во владение миру
                world.addBody(std::make_unique<Box>(width, height, depth, density));
                std::cout << "Added parallelepiped: " << width << "x" << height << "x" << depth
                          << ", density=" << density << "\n";
            }
            // Если добавляем ЦИЛИНДР
            else if (type == "cylinder")
            {
                double radius = 0.0;
                double height = 0.0;
                double density = 0.0;

                // Пытаемся прочитать три числа с клавиатуры
                if (!(std::cin >> radius >> height >> density))
                {
                    std::cout << "Ошибка: нужно ввести три числа (радиус, высота, плотность).\n";
                    clearBadInput();
                    continue;
                }

                // Проверяем, что все числа больше нуля
                if (radius <= 0 || height <= 0 || density <= 0)
                {
                    std::cout << "Ошибка: радиус, высота и плотность должны быть больше нуля.\n";
                    continue;
                }

                // Создаём цилиндр и передаём во владение миру
                world.addBody(std::make_unique<Cylinder>(radius, height, density));
                std::cout << "Added cylinder: r=" << radius << ", h=" << height
                          << ", density=" << density << "\n";
            }
            // Если после add написали неизвестную фигуру
            else
            {
                std::cout << "Ошибка: неизвестный тип тела '" << type << "'. Доступны: sphere, box, cylinder.\n";
                clearBadInput();
            }
        }
        // 6. Если ввели вообще неизвестную команду
        else
        {
            std::cout << "Неизвестная команда '" << cmd << "'. Введите 'help' для списка команд.\n";
            clearBadInput();
        }
    }

    return 0; // Успешное завершение программы (мир сам удалит все тела из памяти)
}
