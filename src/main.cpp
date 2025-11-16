#include "../include/array.h"
#include "../include/hexagon.h"
#include "../include/octagon.h"
#include "../include/triangle.h"
#include <iostream>
#include <string>
#include <memory>

int main()
{
    std::cout << "Демонстрация ввода данных фигуры A (шестиугольник) из потока cin:" << std::endl;
    Hexagon A;
    std::cout << "Введите начальные координаты левой нижней точки фигуры A и длину стороны (x_0 y_0 length)" << std::endl;
    std::cin >> A;
    std::cout << "Результат - вывод координат вершин фигуры A (x, y): " << A << std::endl;
    std::cout << std::endl;

    std::cout << "Демонстрация ввода параметров фигуры B (восьмиугольник) через код" << std::endl;
    Octagon B(3, 4, 1);
    std::cout << "Результат работы строки кода ... Octagon B(3, 4, 1); ... : " << B << std::endl;
    std::cout << std::endl;

    std::cout << "Создадим ещё двe фигуры:\nФигуру C (треугольник) и фигуру D (шестиугольник - при помощи конструктора копирования фигуры A)" << std::endl;
    Triangle C(2, 6, 4);
    Hexagon D(A);
    std::cout << "Результат - координаты вершин фигуры C: " << C << std::endl;
    std::cout << "Результат - координаты вершин фигуры D: " << D << std::endl;
    std::cout << std::endl;

    std::cout << "Вычислим геометрические центры фигур вращения A B C D" << std::endl;
    auto centerA = A.center();
    auto centerB = B.center();
    auto centerC = C.center();
    auto centerD = D.center();
    std::cout << "Результат - координаты центра фигуры A: (" << centerA.first << ", " << centerA.second << ")" << std::endl;
    std::cout << "Результат - координаты центра фигуры B: (" << centerB.first << ", " << centerB.second << ")" << std::endl;
    std::cout << "Результат - координаты центра фигуры C: (" << centerC.first << ", " << centerC.second << ")" << std::endl;
    std::cout << "Результат - координаты центра фигуры D: (" << centerD.first << ", " << centerD.second << ")" << std::endl;
    std::cout << std::endl;

    std::cout << "Вычислим поотдельности площади фигур вращения A B C D, путём неявного приведения к double" << std::endl;
    std::cout << "Результат - площадь фигуры A: " << double(A) << std::endl;
    std::cout << "Результат - площадь фигуры B: " << double(B) << std::endl;
    std::cout << "Результат - площадь фигуры C: " << double(C) << std::endl;
    std::cout << "Результат - площадь фигуры D: " << double(D) << std::endl;
    std::cout << std::endl;

    std::cout << "Продемонстрируем вычисление центра, площадей фигур, а также общую площадь фигур A B C D, которые занесём в массив Data" << std::endl;
    Array Data;
    Data.add(std::make_unique<Hexagon>(A));
    Data.add(std::make_unique<Octagon>(B));
    Data.add(std::make_unique<Triangle>(C));
    Data.add(std::make_unique<Hexagon>(D));
    std::cout << "Размер массива Data после занесения фигур A B C D: " << Data.getSize() << std::endl;
    std::cout << "Посмотрим на первый элемент массива (Фигура A) и выведем для неё координаты центра и площадь соответственно: ";
    centerA = Data[0]->center();
    std::cout << "Результат - координаты центра фигуры A как первого элемента массива и площадь фигуры: (" << centerA.first << ", " << centerA.second << "), " << double(*Data[0]) << std::endl;
    std::cout << "Выведем общую площадь фигур массива: " << Data.totalArea() << std::endl;
    std::cout << "Удалим первый элемент массива" << std::endl;
    Data.remove(0);
    std::cout << "Длина массива теперь: " << Data.getSize() << std::endl;
    std::cout << std::endl;
    std::cout << "Заметим, что сам элемнет удалился только из массива, но всё равно существует как отдельный объект" << std::endl;
    std::cout << "Координаты фигуры A, удалённой из массива: " << A << std::endl;
    std::cout << std::endl;

    std::cout << "Скопируем массив Data в массив Data_copy при помощи оператора = и сравним их при помощи ==" << std::endl;
    Array Data_copy;
    Data_copy = Data;
    std::cout << std::boolalpha;
    std::cout << "Результат работы оператора == : " << (Data_copy == Data) << std::endl;
    return 0;
}
