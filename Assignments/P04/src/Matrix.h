#pragma once

#include <initializer_list>
#include <ostream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

// A rows x cols grid of any element type, stored row by row in one vector.
// Everything is in the header because the compiler needs the full template
// definition wherever a Matrix<T> is used.
template <typename T>
class Matrix {
public:
    Matrix() = default;
    // Throws std::invalid_argument if rows or cols is negative.
    Matrix(int rows, int cols, const T& fill = T{});
    // Values are given row by row. Throws if the count isn't rows * cols.
    Matrix(int rows, int cols, std::initializer_list<T> values);

    int rows() const;
    int cols() const;
    bool empty() const;

    // Bounds-checked: throws std::out_of_range.
    T& at(int r, int c);
    const T& at(int r, int c) const;

    // Unchecked, for tight loops.
    T& operator()(int r, int c);
    const T& operator()(int r, int c) const;

    template <typename F> void forEach(F f);
    template <typename F> void forEach(F f) const;

    // A new matrix holding f(element). Its element type is whatever f returns.
    template <typename F>
    auto map(F f) const -> Matrix<std::decay_t<std::invoke_result_t<F&, const T&>>>;

    bool operator==(const Matrix& other) const;
    bool operator!=(const Matrix& other) const;

    auto begin() { return data_.begin(); }
    auto end() { return data_.end(); }
    auto begin() const { return data_.begin(); }
    auto end() const { return data_.end(); }

private:
    // Rejects negative sizes before the vector is built.
    static std::size_t count(int rows, int cols);
    void checkBounds(int r, int c) const;

    int rows_ = 0;
    int cols_ = 0;
    std::vector<T> data_;   // element (r, c) is at data_[r * cols_ + c]
};

template <typename T>
Matrix<T>::Matrix(int rows, int cols, const T& fill)
    : rows_(rows), cols_(cols), data_(count(rows, cols), fill) {}

template <typename T>
Matrix<T>::Matrix(int rows, int cols, std::initializer_list<T> values)
    : rows_(rows), cols_(cols), data_(values) {
    if (data_.size() != count(rows, cols))
        throw std::invalid_argument("Matrix: wrong number of values");
}

template <typename T>
std::size_t Matrix<T>::count(int rows, int cols) {
    if (rows < 0 || cols < 0)
        throw std::invalid_argument("Matrix: size cannot be negative");
    return static_cast<std::size_t>(rows) * static_cast<std::size_t>(cols);
}

template <typename T>
int Matrix<T>::rows() const { return rows_; }

template <typename T>
int Matrix<T>::cols() const { return cols_; }

template <typename T>
bool Matrix<T>::empty() const { return data_.empty(); }

template <typename T>
void Matrix<T>::checkBounds(int r, int c) const {
    if (r < 0 || r >= rows_ || c < 0 || c >= cols_)
        throw std::out_of_range("Matrix::at(" + std::to_string(r) + ", " +
                                std::to_string(c) + ") is out of range");
}

template <typename T>
T& Matrix<T>::at(int r, int c) {
    checkBounds(r, c);
    return (*this)(r, c);
}

template <typename T>
const T& Matrix<T>::at(int r, int c) const {
    checkBounds(r, c);
    return (*this)(r, c);
}

template <typename T>
T& Matrix<T>::operator()(int r, int c) { return data_[r * cols_ + c]; }

template <typename T>
const T& Matrix<T>::operator()(int r, int c) const { return data_[r * cols_ + c]; }

template <typename T>
template <typename F>
void Matrix<T>::forEach(F f) {
    for (T& x : data_) f(x);
}

template <typename T>
template <typename F>
void Matrix<T>::forEach(F f) const {
    for (const T& x : data_) f(x);
}

template <typename T>
template <typename F>
auto Matrix<T>::map(F f) const -> Matrix<std::decay_t<std::invoke_result_t<F&, const T&>>> {
    using U = std::decay_t<std::invoke_result_t<F&, const T&>>;
    Matrix<U> result(rows_, cols_);
    for (int r = 0; r < rows_; ++r)
        for (int c = 0; c < cols_; ++c)
            result(r, c) = f((*this)(r, c));
    return result;
}

template <typename T>
bool Matrix<T>::operator==(const Matrix& other) const {
    // Shape matters: a 1x4 and a 2x2 with the same values are different.
    return rows_ == other.rows_ && cols_ == other.cols_ && data_ == other.data_;
}

template <typename T>
bool Matrix<T>::operator!=(const Matrix& other) const { return !(*this == other); }

// One row per line, elements separated by spaces.
template <typename T>
std::ostream& operator<<(std::ostream& os, const Matrix<T>& m) {
    for (int r = 0; r < m.rows(); ++r) {
        for (int c = 0; c < m.cols(); ++c) {
            if (c > 0) os << ' ';
            os << m(r, c);
        }
        os << '\n';
    }
    return os;
}
