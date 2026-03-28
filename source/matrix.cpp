#include <matrix.h>
#include <stdexcept>
#include <iostream>
#include <iomanip>
#include <sstream>


namespace linalg {

    // КОНСТРУКТОРЫ
    // Конструктор с параметрами
    Matrix::Matrix(size_t rows, size_t columns) :
        m_rows(rows), m_columns(columns) {
        if (m_rows == 0 && m_columns == 0){
            m_rows = 0;
            m_columns = 0;
            m_capacity = 0;
            m_ptr = nullptr;
            return;
        }
        if (m_rows == 0 || m_columns == 0){
            throw std::runtime_error("Parametres must be > 0");
        }
        m_capacity = columns * rows;
        m_ptr = new double[m_capacity];
        for (size_t i = 0; i < m_capacity; ++i) {
            m_ptr[i] = 0;
        }
    }

    Matrix::Matrix(size_t rows) :
        m_rows(rows), m_columns(1) {
        if (m_rows == 0){
            m_ptr = nullptr;
            m_rows = 0;
            m_columns = 0;
            m_capacity = 0;
        }
        m_capacity = rows;
        m_ptr = new double[m_capacity]();
    }

    // Конструктор копирования
    Matrix::Matrix(const Matrix& obj) :
        m_rows(obj.rows()), m_columns(obj.columns()) {
        if (this == &obj) return;

        if (obj.m_ptr != nullptr){
            if (m_capacity < obj.size()){
                m_capacity = m_columns * m_rows;
                delete m_ptr;
                m_ptr = new double[m_capacity];
                for (size_t i = 0; i < obj.size(); ++i){
                    m_ptr[i] = obj.m_ptr[i];
                }
            }

            m_ptr = new double[m_capacity];
            for (size_t i = 0; i < obj.size(); ++i){
                m_ptr[i] = obj.m_ptr[i];
            }
        }
    }

    // Конструктор перемещения
    Matrix::Matrix(Matrix&& obj) noexcept{
        m_ptr = obj.m_ptr;
        obj.m_ptr = nullptr;
        m_rows = obj.m_rows;
        m_columns = obj.m_columns;
        m_capacity = obj.m_capacity;
    }

    // Унифицированная инициализация
    Matrix::Matrix(std::initializer_list<std::initializer_list<double>> list){
        m_rows = list.size();
        if (m_rows > 0)
            m_columns = list.begin() -> size();
        else
            m_columns = 0;
        m_capacity = m_rows * m_columns;
        m_ptr = new double[m_capacity];
        size_t i = 0;
        for (const std::initializer_list<double> & row: list)
        {
            if (row.size() != m_columns)
            {
                delete[] m_ptr;
                throw std::runtime_error("Rows can't have different sizes!");
            }
            for (double elem : row)
            {
                m_ptr[i] = elem;
                ++i;
            }
        }
    }

    Matrix::Matrix(std::initializer_list<double> vector) {
        m_rows = vector.size();
        m_capacity = vector.size();
        if (vector.size() == 0){
            m_columns = 0;
        }
        else{
            m_columns = 1;
        }
        if (m_capacity > 0) {
            m_ptr = new double[m_capacity];
            size_t i = 0;
            for (const double &elem : vector) {
                m_ptr[i] = elem;
                ++i;
            }
        }
        else {
            m_ptr = nullptr;
        }
    }

    // ОПЕРАТОРЫ ПРИСВАИВАНИЯ
    // Оператор копирующего присваивания
    Matrix& Matrix::operator=(const Matrix& obj) {
        if (this == &obj)
            return *this;
        if (obj.m_rows * obj.m_columns > m_capacity) {
            delete[] m_ptr;
            m_ptr = new double[obj.m_rows * obj.m_columns];
            m_capacity = obj.m_rows * obj.m_columns;
        }
        m_rows = obj.m_rows;
        m_columns = obj.m_columns;
        for (size_t i = 0; i < m_rows * m_columns; i++) {
            m_ptr[i] = obj.m_ptr[i];
        }
        return *this;
    }

    // Оператор перемещающего присваивания
    Matrix& Matrix::operator=(Matrix&& moved) noexcept {
        if (this == &moved)
            return *this;

        swap(moved);
        return *this;
    }

    // МЕТОДЫ ИЗМЕНЕНИЯ
    void Matrix::reshape(size_t rows, size_t cols) {
        if ((rows != 0 && cols == 0) || (rows == 0 && cols != 0)){
            throw std::runtime_error("New parametres must be > 0");
        }
        size_t new_size = rows * cols;

        if (new_size > m_capacity) {
            delete[] m_ptr;
            m_capacity = new_size;
            m_ptr = new double[m_capacity]();
            m_rows = rows;
            m_columns = cols;
        }

        m_rows = rows;
        m_columns = cols;
    }

    void Matrix::clear() noexcept{
        m_rows = 0;
        m_columns = 0;
    }

    void Matrix::swap(Matrix& other) noexcept{
        std::swap(m_ptr, other.m_ptr);
        std::swap(m_rows, other.m_rows);
        std::swap(m_columns, other.m_columns);
        std::swap(m_capacity, other.m_capacity);
    }

    void Matrix::shrink_to_fit(){
        size_t new_size = m_rows * m_columns;
        if (new_size == m_capacity)
            return;
        if (new_size == 0) {
            delete[] m_ptr;
            m_ptr = nullptr;
            m_capacity = 0;
            return;
        }
        double* new_ptr = new double[new_size];
        for (size_t i = 0; i < new_size; ++i) {
            new_ptr[i] = m_ptr[i];
        }
        delete[] m_ptr;
        m_ptr = new_ptr;
        m_capacity = new_size;
    }

    void Matrix::reserve(size_t new_capacity){
        if (new_capacity <= m_capacity)
            return;

        double* new_ptr = new double[new_capacity];
        if (!(empty())){
            for (size_t i = 0; i < size(); ++i) {
                new_ptr[i] = m_ptr[i];
            }
        }

        delete m_ptr;
        m_ptr = new_ptr;
        m_capacity = new_capacity;
    }

    // АРИФМЕТИЧЕСКИЕ ОПЕРАТОРЫ
    Matrix Matrix::operator+() const {
        return *this; // унарный плюс возвращает копию
    }

    Matrix Matrix::operator-() const {
        Matrix result(m_rows, m_columns);
        for (size_t i = 0; i < size(); ++i) {
            result.m_ptr[i] = -m_ptr[i];
        }
        return result;
    }


    Matrix& Matrix::operator+=(const Matrix& other) {
        if (m_rows != other.m_rows || m_columns != other.m_columns) {
            throw std::runtime_error("Matrix dimensions don't match for addition");
        }

        for (size_t i = 0; i < size(); ++i) {
            m_ptr[i] += other.m_ptr[i];
        }
        return *this;
    }

    Matrix& Matrix::operator-=(const Matrix& other) {
        if (m_rows != other.m_rows || m_columns != other.m_columns) {
            throw std::runtime_error("Matrix dimensions don't match for subtraction");
        }

        for (size_t i = 0; i < size(); ++i) {
            m_ptr[i] -= other.m_ptr[i];
        }
        return *this;
    }

    Matrix& Matrix::operator*=(const Matrix& other) {
        if (m_columns != other.m_rows) {
            throw std::runtime_error("Matrix dimensions don't match for multiplication");
        }

        Matrix result(m_rows, other.m_columns);
        for (size_t i = 0; i < m_rows; ++i) {
            for (size_t j = 0; j < other.m_columns; ++j) {
                double sum = 0.0;
                for (size_t k = 0; k < m_columns; ++k) {
                    sum += (*this)(i, k) * other(k, j);
                }
                result(i, j) = sum;
            }
        }

        *this = std::move(result);
        return *this;
    }

    Matrix& Matrix::operator*=(double scalar) noexcept{
        for (size_t i = 0; i < size(); ++i) {
            m_ptr[i] *= scalar;
        }
        return *this;
    }

    // Операторы сравнения
    bool Matrix::operator==(const Matrix& other) const {
        if (m_rows != other.m_rows || m_columns != other.m_columns) {
            return false;
        }

        for (size_t i = 0; i < size(); ++i) {
            if (abs(m_ptr[i] - other.m_ptr[i]) > 1e-10) {
                return false;
            }
        }
        return true;
    }

    bool Matrix::operator!=(const Matrix& other) const {
        return !(*this == other);
    }

    // Оператор доступа к элементам
    double& Matrix::operator()(size_t row, size_t col){
        if (row >= m_rows || col >= m_columns) {
            throw std::runtime_error("Matrix indices out of range");
        }
        return m_ptr[row * m_columns + col];
    }

    const double& Matrix::operator()(size_t row, size_t col) const{
        if (row >= m_rows || col >= m_columns) {
            throw std::out_of_range("Matrix indices out of range");
        }
        return m_ptr[row * m_columns + col];
    }


    // Бинарные арифметические операторы
    Matrix operator+(const Matrix& left, const Matrix& right) {
        Matrix result = left;
        result += right;
        return result;
    }

    Matrix operator-(const Matrix& left, const Matrix& right) {
        Matrix result = left;
        result -= right;
        return result;
    }

    Matrix operator*(const Matrix& left, const Matrix& right) {
        Matrix result = left;
        result *= right;
        return result;
    }

    Matrix operator*(const Matrix& matrix, double scalar) {
        Matrix result = matrix;
        result *= scalar;
        return result;
    }

    Matrix operator*(double scalar, const Matrix& matrix) {
        return matrix * scalar;
    }

    // ВЫЧИСЛИТЕЛЬНЫЕ ОПЕРАЦИИ
    // След матрицы
    double Matrix::trace() const {
        if (m_rows != m_columns){
            throw std::runtime_error("Trace is definied only for square matrix!");
        }
        if (empty()){
            throw std::runtime_error("Matrix must not be empty!");
        }

        double res = 0;
        for (size_t i = 0; i < m_rows; ++i){
            res += (*this)(i, i);
        }
        return res;
    }

    // Норма Фробениуса
    double Matrix::norm() const {
        if (empty()){
            throw std::runtime_error("Matrix must not be empty!");
        }

        double res = 0;
        for (size_t i = 0; i < m_rows * m_columns; ++i){
            res += m_ptr[i] * m_ptr[i];
        }
        return sqrt(res);
    }

    void gauss_forward_help(linalg::Matrix& m, bool normalize, size_t& swap_count) {
        size_t min_dim = std::min(m.rows(), m.columns());

        for (size_t pivot = 0; pivot < min_dim; ++pivot) {
            // Ищем ПЕРВЫЙ ненулевой элемент в столбце pivot (начиная с pivot строки)
            size_t first_nonzero_row = pivot;
            while (first_nonzero_row < m.rows() &&
                   std::abs(m(first_nonzero_row, pivot)) < 1e-10) {
                first_nonzero_row++;
            }

            // Если во всем столбце нет ненулевых элементов - пропускаем
            if (first_nonzero_row >= m.rows()) {
                continue;
            }

            // Если первый ненулевой элемент не на диагонали - меняем строки
            if (first_nonzero_row != pivot) {
                for (size_t j = 0; j < m.columns(); ++j) {
                    std::swap(m(pivot, j), m(first_nonzero_row, j));
                }
                swap_count += 1;
            }

            // Сохраняем значение pivot ДО нормировки
            double pivot_value = m(pivot, pivot);

            // Если требуется нормировка
            if (normalize) {
                for (size_t j = pivot; j < m.columns(); ++j) {
                    m(pivot, j) /= pivot_value;
                }
                // Теперь m(pivot, pivot) = 1
            }

            // Обнуляем столбец ниже pivot
            for (size_t i = pivot + 1; i < m.rows(); ++i) {
                // Используем сохраненное значение pivot_value
                double factor = m(i, pivot) / pivot_value;
                for (size_t j = pivot; j < m.columns(); ++j) {
                    m(i, j) -= factor * m(pivot, j);
                }
            }
        }
    }

    void gauss_forward_help(linalg::Matrix &m, bool normalize) {
        size_t swap_count = 0;
        gauss_forward_help(m, normalize, swap_count);
    }

    // Прямой ход метода Гаусса
    // a = {{2,1,-1}, {-3,-1,2}, {-2,1, 2}}
    Matrix& Matrix::gauss_forward() {
        if (empty()) return *this;
        gauss_forward_help(*this, true);
        return *this;
    }

    // Обратный ход метода Гаусса
    Matrix& Matrix::gauss_backward() {
        if (empty()) return *this;
        size_t min_dim = std::min(m_columns, m_rows);

        for (size_t i = 0; i < m_rows; ++i){
            for (size_t j = 0; j < i; ++j){
                if (abs((*this)(i,j)) > 1e-10) {
                    throw std::runtime_error("The matrix isn't uppertriangular!");
                }
            }
        }

        for (size_t i = 0; i < min_dim; ++i){
            if (abs((*this)(i,i)) - 1.0 > 1e-10){
                throw std::runtime_error("The diagonal elements are not equal to 1!");
            }
        }

        for (size_t pivot = min_dim - 1; pivot > 0; --pivot){
            if (abs((*this)(pivot, pivot)) < 1e-10) {
                continue;  // Нулевой столбец - пропускаем
            }
            for (size_t i = 0; i < pivot; ++i){
                double num = (*this)(i,pivot);
                for (size_t j = pivot; j < m_columns; ++j){
                    (*this)(i,j) -= num * (*this)(pivot, j);
                }
            }
        }
            return *this;
    }

    // Определитель матрицы
    double Matrix::det() const {
        if (m_rows != m_columns){
            throw std::runtime_error("Determinant is defined only for square matrices!");
        }

        if (empty()){
            throw std::runtime_error("Determined isn't defined for empty matrices!");
        };
        if (m_columns == 1) return (*this)(0,0);

        Matrix det_mat = *this;
        double determinant = 1.0;
        size_t swap_count = 0;
        gauss_forward_help(det_mat, false, swap_count);
        for (std::size_t i = 0; i < det_mat.m_rows; ++i) {
            determinant *= det_mat(i, i);
        }

        return (swap_count % 2 == 0) ? determinant : -determinant;
    }

    // Ранг матрицы
    size_t Matrix::rank() const {
        if (empty()){
            throw std::runtime_error("For rank matrix mustn't be empty!");
        }
        Matrix rank_mat = *this;
        gauss_forward_help(rank_mat, true);

        size_t res = 0;
        for (size_t i = 0; i < rank_mat.rows(); ++i){
            bool iszero = true;
            for (size_t j = 0; j < rank_mat.columns(); ++j){
                if (std::abs(rank_mat(i, j)) > 1e-10){
                    iszero = false;
                    break;
                }
            }
            if (!(iszero)) ++res;
        }

        return res;
    }

    // Конкатенация левой и правой матриц
    Matrix concatenate(const Matrix& left, const Matrix& right){
        if (left.rows() != right.rows()){
            throw std::runtime_error("For concatenation matrices must have the same number of rows!");
        }

        Matrix result(left.rows(), left.columns() + right.columns());
        for (size_t i = 0; i < left.rows(); ++i){ // Копируем элементы левой матрицы в итоговую
            for (std::size_t j = 0; j < left.columns(); ++j) {
                result(i, j) = left(i, j);
            }
        }

        for (size_t i = 0; i < right.rows(); ++i){ // Копируем элементы правой матрицы в итоговую
            for (std::size_t j = 0; j < right.columns(); ++j) {
                result(i, left.columns() + j) = right(i, j);
            }
        }

        return result;
    }

    // Транспонирование матрицы
    Matrix transpose(const Matrix& m){
        if (m.empty()) return m;

        Matrix result(m.columns(), m.rows());
        for (size_t i = 0; i < m.rows(); ++i){
            for (size_t j = 0; j < m.columns(); ++j){
                result(j,i) = m(i,j);
            }
        }
        return result;
    }

    // Обратная матрица
    Matrix invert(const Matrix& m){
        if (m.rows() != m.columns()){
            throw std::runtime_error("You can invert only square matrices!");
        }
        if (m.det() < 1e-10){
            throw std::runtime_error("For inversion determinant of matrix must be > 0!");
        }
        if (m.empty()) return m;

        size_t n = m.rows();
        Matrix augmented(n, 2*n);

        for (size_t i = 0; i < n; ++i){
            for (size_t j = 0; j < n; ++j){
                augmented(i, j) = m(i,j);
                augmented(i, j + n) = (i == j) ? 1.0 : 0.0;
            }
        }

        augmented.gauss_forward().gauss_backward();
        Matrix inverted_mat(n,n);
        for (size_t i = 0; i < n; ++i){
            for (size_t j = 0; j < n; ++j){
                inverted_mat(i, j) = augmented(i, j + n);
            }
        }

        return inverted_mat;
    }

    //Возведение в степень
    Matrix power(const Matrix &m, int deg) {
        if (m.rows() != m.columns()){
            throw std::runtime_error("Power is enable only for square matrices!");
        }

        if (deg < 0) {
            return power(invert(m), -deg);
        }

        if (deg == 0){
            Matrix Identity(m.rows(), m.columns());
            for (size_t i = 0; i < m.rows(); ++i){
                for (size_t j= 0; j < m.columns(); ++j){
                    Identity(i,j) = (i == j) ? 1.0 : 0,0;
                }
            }
            return Identity;
        }

        if (deg == 1) return m;
        Matrix result = power(m, deg / 2);
        result *= result;
        if (deg % 2 == 1) result *= m;

        return result;
    }

    //Решение системы уравнений A*x = f
    Matrix solve(const Matrix& A, const Matrix& f) {
        if (A.rows() < A.columns()) {
            throw std::runtime_error("Not enough arguments for solving");
        }
        if (f.columns() != 1) {
            throw std::runtime_error("Right-hand side must be a column vector");
        }
        if (A.rows() != f.rows()) {
            throw std::runtime_error("Dimensions of A and f don't match");
        }
        if (A.det() < 1e-10){
            throw std::runtime_error("Determinant of matrix A must be not equal to 0!");
        }

        std::size_t n = A.rows();
        Matrix augmented = concatenate(A, f);
        augmented.gauss_forward();

        if (augmented.rank() != A.rank()){
            throw std::runtime_error("Ranks of augmented and origin matrices must be the same!");
        }

        augmented.gauss_backward();

        // Извлечение решения из последнего столбца
        Matrix solution(n, 1);
        for (std::size_t i = 0; i < n; ++i) {
            solution(i, 0) = augmented(i, n);
        }

        return solution;
    }

    std::ostream& operator<<(std::ostream& out, const linalg::Matrix& m) {
        if (m.empty()) {
            out << "||";
            return out;
        }
        // Сохраняем настройки потока
        std::ostream saved_state(nullptr);
        saved_state.copyfmt(out);
        // Находим максимальную ширину для первого столбца
        size_t first_col_width = 0;
        for (size_t i = 0; i < m.rows(); ++i) {
            std::ostringstream oss;
            oss.copyfmt(out); // копируем настройки форматирования
            oss << m(i, 0);
            size_t width = oss.str().length();
            if (width > first_col_width) {
                first_col_width = width;
            }
        }
        //Находим максимальную ширину среди всех остальных элементов
        size_t other_cols_max_width = 0;
        for (size_t i = 0; i < m.rows(); ++i) {
            for (size_t j = 1; j < m.columns(); ++j) {
                std::ostringstream oss;
                oss.copyfmt(out); //Копируем настройки форматирования
                oss << m(i, j);
                size_t width = oss.str().length();
                if (width > other_cols_max_width) {
                    other_cols_max_width = width;
                }
            }
        }
        // Выводим матрицу с выравниванием
        for (size_t i = 0; i < m.rows(); ++i) {
            out << "|";
            for (size_t j = 0; j < m.columns(); ++j) {
                if (j > 0) {
                    out << " ";
                }
                //Для первого столбца используем свою ширину, для остальных - общую
                if (j == 0) {
                    out << std::setw(first_col_width) << m(i, j);
                }
                else {
                    out << std::setw(other_cols_max_width) << m(i, j);
                }
            }
            out << "|";
            if (i < m.rows() - 1) {
                out << std::endl;
            }
        }
        //Восстанавливаем настройки потока
        out.copyfmt(saved_state);
        return out;
    }

    Matrix least_squares(const Matrix& A, const Matrix& b){
        if (A.rows() != b.rows()){
            throw std::runtime_error("Rows of both matrices must be the same!");
        }
        if (b.columns() != 1){
            throw std::runtime_error("Vector b must have only one column!");
        }
        if (A.rows() > A.columns()){
            throw std::runtime_error("Matrix A must have more rows than columns!");
        }

        Matrix A_t = transpose(A);
        Matrix AA_t = A * A_t;
        Matrix A_tb = A_t * b;
        return solve(AA_t, A_tb);
    }

    bool is_symmetric(const Matrix& A){
        if (A.rows() != A.columns()) {
            throw std::runtime_error("Non square matrix can't be symmetric");
        }
        for (size_t i = 0; i < A.rows(); ++i) {
            for (size_t j = i + 1; j < A.columns(); ++j) {
                if (std::abs(A(i, j) - A(j, i)) > 1e-10) {
                    return false;
                }
            }
        }

        return true;
    }

    bool is_positive(const Matrix& A){
        if (A.empty()){
            throw std::runtime_error("Matrix mustn't be empty!");
        }
        for (size_t i = 0; i < A.rows(); ++i){
            for (size_t j = 0; j < A.columns(); ++j){
                if (A(i, j) < 1e-12) return false;
            }
        }
        return true;
    }

    Matrix cholesky_decomposition(const Matrix& A) {
        if (!is_symmetric(A)) {
            throw std::runtime_error("Matrix must be symmetric!");
        }
        if (!is_positive(A)) {
            throw std::runtime_error("Matrix must be positive!");
        }

        size_t n = A.rows();
        Matrix L(n, n);

        for (size_t i = 0; i < n; ++i) {
            // Вычисление диагонального элемента
            double diag_sum = 0.0;
            for (size_t j = 0; j < i; ++j) {
                diag_sum += L(i, j) * L(i, j);
            }
            double diag = A(i, i) - diag_sum;

            if (diag <= 0.0) {
                throw std::runtime_error("Matrix is not positive definite");
            }

            L(i, i) = sqrt(diag);

            // Вычисление элементов под диагональю
            for (size_t k = i + 1; k < n; ++k) {
                double sum = 0.0;
                for (size_t d = 0; d < i; ++d) {
                    sum += L(k, d) * L(i, d);
                }
                L(k, i) = (A(k, i) - sum) / L(i, i);
            }
        }

        return L;
    }


} // namespace linalg