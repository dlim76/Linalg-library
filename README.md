# Библиотека линейной алгебры (linalg)

Библиотека для работы с матрицами и решения задач линейной алгебры на C++17.

## Основной класс: Matrix

Класс `Matrix` представляет матрицу с элементами типа `double`. Элементы хранятся в одномерном массиве последовательно по строкам.

### Приватные поля

- `double* m_ptr` - указатель на динамический массив элементов матрицы
- `size_t m_rows` - количество строк
- `size_t m_columns` - количество столбцов
- `size_t m_capacity` - размер выделенной памяти (в элементах)

### Конструкторы

- `Matrix()` - создаёт пустую матрицу. Инициализирует `m_ptr = nullptr`, `m_rows = 0`, `m_columns = 0`, `m_capacity = 0`
- `Matrix(size_t rows)` - создаёт вектор-столбец размером `rows×1`, заполненный нулями. Выделяет память с запасом: `m_capacity = 2 * rows`
- `Matrix(size_t rows, size_t columns)` - создаёт матрицу размером `rows×columns`, заполненную нулями. Выделяет память с запасом: `m_capacity = 2 * rows * columns`
- `Matrix(std::initializer_list<double> l)` - создаёт вектор-столбец из списка значений
- `Matrix(std::initializer_list<std::initializer_list<double>> l)` - создаёт матрицу из двумерного списка
- `Matrix(const Matrix& obj)` - конструктор копирования
- `Matrix(Matrix&& other)` - конструктор перемещения

### Методы доступа к информации о матрице

- `bool empty() const` - проверяет, пустая ли матрица (возвращает `true`, если `m_rows == 0` или `m_columns == 0`)
- `size_t rows() const` - возвращает количество строк
- `size_t columns() const` - возвращает количество столбцов
- `size_t size() const` - возвращает общее количество элементов (rows × columns)
- `size_t capacity() const` - возвращает размер выделенной памяти

### Методы управления памятью

- `void reserve(size_t n)` - резервирует память для `n` элементов
- `void shrink_to_fit()` - освобождает неиспользуемую память
- `void reshape(size_t rows, size_t columns)` - изменяет размеры матрицы

### Методы модификации

- `void clear()` - очищает матрицу (устанавливает `m_rows = 0` и `m_columns = 0`)
- `void swap(Matrix& other)` - обменивает содержимое двух матриц
- `double* begin() const` - возвращает указатель на первый элемент
- `double* end() const` - возвращает указатель за последний элемент

### Арифметические операторы

- `Matrix operator+() const` - унарный плюс
- `Matrix operator+(const Matrix& other) const` - сложение матриц
- `Matrix& operator+=(const Matrix& other)` - сложение с присваиванием
- `Matrix operator-() const` - унарный минус (меняет знак всех элементов)
- `Matrix operator-(const Matrix& other) const` - вычитание матриц
- `Matrix& operator-=(const Matrix& other)` - вычитание с присваиванием
- `Matrix operator*(const Matrix& other) const` - умножение матриц
- `Matrix& operator*=(const Matrix& other)` - умножение с присваиванием
- `Matrix operator*(double value) const` - умножение матрицы на число
- `Matrix& operator*=(double value)` - умножение на число с присваиванием
- `double &operator()(size_t row, size_t col)` - доступ к элементу матрицы. индексация начинается с 0

### Операторы сравнения

- `bool operator==(const Matrix& other) const` - проверка на равенство
- `bool operator!=(const Matrix& other) const` - проверка на неравенство

### Операторы присваивания

- `Matrix& operator=(const Matrix& other)` - копирующее присваивание
- `Matrix& operator=(Matrix&& other)` - перемещающее присваивание

### Методы линейной алгебры

- `Matrix& gauss_forward()` - прямой ход метода Гаусса
- `Matrix& gauss_backward()` - обратный ход метода Гаусса
- `double norm() const` - норма Фробениуса (корень из суммы квадратов всех элементов)
- `double trace() const` - след матрицы (сумма диагональных элементов)
- `double det() const` - определитель матрицы (для квадратных матриц)
- `size_t rank() const` - ранг матрицы

## Функции в namespace linalg

### Арифметические операции

- `Matrix operator*(const double lhs, Matrix rhs)` - умножение числа на матрицу слева

### Операции с матрицами

- `void swap(Matrix &a, Matrix &b)` - обмен двух матриц местами
- `Matrix concatenate(const Matrix& matr1, const Matrix& matr2)` - горизонтальное объединение матриц (склеивание по столбцам)
- `Matrix transpose(const Matrix& matr)` - транспонирование матрицы
- `Matrix invert(const Matrix& matr)` - вычисление обратной матрицы
- `Matrix power(const Matrix& matr, int power)` - возведение матрицы в степень

### Решение систем

- `Matrix solve(Matrix matr_A, Matrix vec_f)` - решение системы линейных уравнений `A·x = f` методом Гаусса

## Примеры использования

### Создание матриц

```cpp
#include <linalg.h>
#include <iostream>

using namespace linalg;

int main() {
    // Пустая матрица
    Matrix empty;
    
    // Вектор-столбец из 3 элементов
    Matrix vec1(3);
    
    // Матрица 2×3, заполненная нулями
    Matrix zeros(2, 3);
    
    // Вектор из списка значений
    Matrix vec2 = {1.0, 2.0, 3.0};
    
    // Матрица из двумерного списка
    Matrix A = {{1, 2, 3},
                {4, 5, 6},
                {7, 8, 9}};
    
    std::cout << "Матрица A:\n" << A << std::endl;
    
    return 0;
}
```

### Арифметические операции

```cpp
Matrix A = {{1, 2},
            {3, 4}};

Matrix B = {{5, 6},
            {7, 8}};

// Сложение матриц
Matrix C = A + B;
std::cout << "A + B:\n" << C << std::endl;

// Вычитание матриц
Matrix D = A - B;
std::cout << "A - B:\n" << D << std::endl;

// Умножение матриц
Matrix E = A * B;
std::cout << "A * B:\n" << E << std::endl;

// Умножение на число
Matrix F = A * 2.5;
Matrix G = 3.0 * A;
std::cout << "A * 2.5:\n" << F << std::endl;

// Унарный минус
Matrix H = -A;
std::cout << "-A:\n" << H << std::endl;
```

### Характеристики матриц

```cpp
Matrix A = {{1, 2, 3},
{0, 4, 5},
{0, 0, 6}};

// Определитель
double det = A.det();
std::cout << "Определитель: " << det << std::endl;

// След матрицы
double tr = A.trace();
std::cout << "След: " << tr << std::endl;

// Ранг матрицы
size_t r = A.rank();
std::cout << "Ранг: " << r << std::endl;

// Норма Фробениуса
double norm = A.norm();
std::cout << "Норма: " << norm << std::endl;

// Информация о размерах
std::cout << "Строк: " << A.rows() << std::endl;
std::cout << "Столбцов: " << A.columns() << std::endl;
std::cout << "Размер: " << A.size() << std::endl;
std::cout << "Пустая: " << (A.empty() ? "да" : "нет") << std::endl;
```

### Операции с матрицами

```cpp
Matrix A = {{1, 2},
{3, 4}};

// Транспонирование
Matrix At = transpose(A);
std::cout << "A^T:\n" << At << std::endl;

// Обратная матрица
Matrix Ainv = invert(A);
std::cout << "A^(-1):\n" << Ainv << std::endl;

// Возведение в степень
Matrix A2 = power(A, 2);
std::cout << "A^2:\n" << A2 << std::endl;

Matrix A_neg = power(A, -1);
std::cout << "A^(-1):\n" << A_neg << std::endl;

// Объединение матриц
Matrix B = {{5, 6},
{7, 8}};
Matrix AB = concatenate(A, B);
std::cout << "[A | B]:\n" << AB << std::endl;
```

### Решение систем линейных уравнений

```cpp
// Решение системы: 2x + y = 5
//                   x + 3y = 7
Matrix A = {{2, 1},
            {1, 3}};

Matrix f = {5, 7};

Matrix x = solve(A, f);
std::cout << "Решение системы Ax = f:\n" << x << std::endl;
```

### Метод Гаусса

```cpp
Matrix A = {{2, 1, -1, 8},
            {-3, -1, 2, -11},
            {-2, 1, 2, -3}};

// Прямой ход
Matrix forward = A;
forward.gauss_forward();
std::cout << "После прямого хода:\n" << forward << std::endl;

// Обратный ход
forward.gauss_backward();
std::cout << "После обратного хода:\n" << forward << std::endl;
```

### Работа с памятью

```cpp
Matrix A(2, 2);

std::cout << "Capacity: " << A.capacity() << std::endl;

// Резервирование памяти
A.reserve(100);
std::cout << "После reserve(100): " << A.capacity() << std::endl;

// Уменьшение памяти до необходимого размера
A.shrink_to_fit();
std::cout << "После shrink_to_fit(): " << A.capacity() << std::endl;

// Изменение размеров
A.reshape(3, 4);
std::cout << "После reshape(3, 4):\n" << A << std::endl;
```

### Итерация по элементам

```cpp
Matrix A = {{1, 2, 3},
            {4, 5, 6}};

// Range-based for
std::cout << "Элементы матрицы: ";
for (double elem : A) {
    std::cout << elem << " ";
}
std::cout << std::endl;

// С использованием begin() и end()
std::cout << "Через итераторы: ";
for (double* it = A.begin(); it != A.end(); ++it) {
    std::cout << *it << " ";
}
std::cout << std::endl;
```

## Требования
- C++17 или выше
- Стандартная библиотека C++
