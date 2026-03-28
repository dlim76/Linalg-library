#include <initializer_list>
#include <iostream>
#include <iomanip>

namespace linalg{

class Matrix {
private:
    double *m_ptr = nullptr;
    std::size_t m_rows = 0;
    std::size_t m_columns = 0;
    std::size_t m_capacity = 0;

public:
    // КОНСТРУКТОРЫ И ДЕСТРУКТОР
    Matrix() = default; // дефолтный конструктор
    Matrix(std::size_t m_rows, std::size_t m_columns); // конструктор с параметрами
    Matrix(size_t rows);
    Matrix(const Matrix& obj); // конструктор копирования
    Matrix(Matrix&& obj) noexcept; // конструктор перемещения
    Matrix(std::initializer_list<std::initializer_list<double>> list); // унифицированная инициализация
    Matrix(std::initializer_list<double> vector);
    ~Matrix(){delete[] m_ptr;} // деструктор

    // МЕТОДЫ ДОСТУПА
    bool empty() const noexcept {return m_rows == 0 || m_columns == 0;}
    size_t rows() const noexcept {return m_rows;}
    size_t columns() const noexcept {return m_columns;}
    size_t capacity() const noexcept {return m_capacity;}
    size_t size() const noexcept {return m_rows * m_columns;}
    const double* begin() const noexcept {return m_ptr;}
    const double* end () const noexcept {return m_ptr + size();}
    double* begin() noexcept {return m_ptr;}
    double* end() noexcept {return m_ptr + size();}

    // МЕТОДЫ ИЗМЕНЕНИЯ
    void reshape(size_t rows, size_t cols);
    void clear() noexcept;
    void swap(Matrix& other) noexcept;
    void shrink_to_fit();
    void reserve(size_t new_capacity);

    // ОПЕРАТОРЫ
    Matrix& operator=(const Matrix& obj); // копирующий оператор
    Matrix& operator=(Matrix&& obj) noexcept; // перемещающий оператор

    // Арифметические операторы
    Matrix operator+() const;  // унарный плюс
    Matrix operator-() const;  // унарный минус
    Matrix& operator+=(const Matrix& other);  // сложение с присваиванием
    Matrix& operator-=(const Matrix& other);  // вычитание с присваиванием
    Matrix& operator*=(const Matrix& other);  // умножение с присваиванием
    Matrix& operator*=(double scalar) noexcept;  // умножение на скаляр с присваиванием

    // Операторы сравнения
    bool operator==(const Matrix& other) const;   // проверка на равенство
    bool operator!=(const Matrix& other) const;   // проверка на неравенство

    // Оператор вызова функции для доступа к элементам
    double& operator()(std::size_t row, std::size_t col);
    const double& operator()(std::size_t row, std::size_t col) const;

    // ВЫЧИСЛИТЕЛЬНЫЕ ОПЕРАЦИИ
    double norm() const;
    double trace() const;
    double det() const;
    size_t rank() const;
    Matrix& gauss_forward();
    Matrix& gauss_backward();
};

// БИНАРНЫЕ АРИФМЕТИЧЕСКИЕ ОПЕРАТОРЫ
Matrix operator+(const Matrix& lhs, const Matrix& rhs);  // сложение матриц
Matrix operator-(const Matrix& left, const Matrix& rhs);  // вычитание матриц
Matrix operator*(const Matrix& lhs, const Matrix& rhs);  // умножение матриц
Matrix operator*(const Matrix& matrix, double scalar);  // умножение матрицы на число
Matrix operator*(double scalar, const Matrix& matrix); // умножение числа на матрицу

// Внешняя функция swap()
inline void swap(Matrix& a, Matrix& b){
    a.swap(b);
}

std::ostream& operator << (std::ostream& stream, const Matrix& matrix);

// Вычислительные операции
Matrix concatenate(const Matrix& left, const Matrix& right);
Matrix transpose(const Matrix& m);
Matrix invert(const Matrix& m);
Matrix power(const Matrix& m, int deg);
Matrix solve(const Matrix& A, const Matrix& f);

// Вспомогательные функции
void gauss_forward_help(linalg::Matrix& m, bool normalize, size_t& swap_count);
void gauss_forward_help(linalg::Matrix& m, bool normalize); // перегрузка для работы, где не нужно swap_count
Matrix least_squares(const Matrix& A, const Matrix& b);
bool is_symmetric(const Matrix& A);
bool is_positive(const Matrix& A);
Matrix cholesky_decomposition(const Matrix& A);
}

