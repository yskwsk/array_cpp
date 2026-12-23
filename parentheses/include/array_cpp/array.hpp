// SPDX-License-Identifier: Apache-2.0

#ifndef ARRAY_HPP_
#define ARRAY_HPP_

#include <algorithm>
#include <array>
#include <cstddef>
#include <initializer_list>
#include <memory>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <type_traits>
#include <utility>


namespace array {

// Multidimensional array with contiguous memory storage.
//
// - Supports ranks from 1 to 6.
// - Uses zero-based indexing and row-major layout.
// - operator() provides unchecked element access.
// - At() provides bounds-checked element access.
template <typename T, std::size_t Rank>
class ArrayND {
    static_assert(1 <= Rank && Rank <= 6, "Rank must be between 1 and 6");

public:
    ArrayND() = default;

    template <
        typename... Dims,
        typename = std::enable_if_t<
            sizeof...(Dims) == Rank &&
            (std::is_integral_v<std::decay_t<Dims> > && ...)
        >
    >
    explicit ArrayND(Dims... dims) {
        Resize(dims...);
    }

    template <std::size_t R = Rank, typename = std::enable_if_t<R == 1> >
    ArrayND(const int n1, const T& value) {
        Assign(n1, value);
    }

    template <std::size_t R = Rank, typename = std::enable_if_t<R == 1> >
    ArrayND(std::initializer_list<T> values) {
        Assign(values);
    }

    template <std::size_t R = Rank, typename = std::enable_if_t<R == 2> >
    ArrayND(const int n1, const int n2, const T& value) {
        Assign(n1, n2, value);
    }

    template <std::size_t R = Rank, typename = std::enable_if_t<R == 2> >
    ArrayND(std::initializer_list<std::initializer_list<T> > values) {
        Assign(values);
    }

    template <std::size_t R = Rank, typename = std::enable_if_t<R == 3> >
    ArrayND(const int n1, const int n2, const int n3, const T& value) {
        Assign(n1, n2, n3, value);
    }

    template <std::size_t R = Rank, typename = std::enable_if_t<R == 4> >
    ArrayND(const int n1, const int n2, const int n3, const int n4, const T& value) {
        Assign(n1, n2, n3, n4, value);
    }

    template <std::size_t R = Rank, typename = std::enable_if_t<R == 5> >
    ArrayND(const int n1, const int n2, const int n3, const int n4, const int n5, const T& value) {
        Assign(n1, n2, n3, n4, n5, value);
    }

    template <std::size_t R = Rank, typename = std::enable_if_t<R == 6> >
    ArrayND(const int n1, const int n2, const int n3, const int n4, const int n5, const int n6, const T& value) {
        Assign(n1, n2, n3, n4, n5, n6, value);
    }

    // Copy constructor
    ArrayND(const ArrayND& rhs) : shape_(rhs.shape_), size_(rhs.size_) {
        if (size_) {
            data_ = std::make_unique<T[]>(size_);
            std::copy_n(rhs.data_.get(), size_, data_.get());
        }
    }

    // Move constructor
    ArrayND(ArrayND&& rhs) noexcept {
        Swap(rhs);
    }

    // Copy assignment operator
    ArrayND& operator=(const ArrayND& rhs) {
        if (this != &rhs) {
            ArrayND tmp(rhs);
            Swap(tmp);
        }

        return *this;
    }

    // Move assignment operator
    ArrayND& operator=(ArrayND&& rhs) noexcept {
        if (this != &rhs) {
            Clear();
            Swap(rhs);
        }

        return *this;
    }

    ArrayND& operator=(const T& value) {
        Fill(value);
        return *this;
    }

    template <std::size_t R = Rank, typename = std::enable_if_t<R == 1> >
    ArrayND& operator=(std::initializer_list<T> values) {
        Assign(values);
        return *this;
    }

    template <std::size_t R = Rank, typename = std::enable_if_t<R == 2> >
    ArrayND& operator=(std::initializer_list<std::initializer_list<T> > values) {
        Assign(values);
        return *this;
    }

    void Swap(ArrayND& rhs) noexcept {
        data_.swap(rhs.data_);
        shape_.swap(rhs.shape_);
        std::swap(size_, rhs.size_);
    }

    // Resize the array and value-initialize all elements.
    // Existing elements are not preserved.
    template <typename... Dims>
    void Resize(Dims... dims) {
        static_assert(sizeof...(Dims) == Rank, "Wrong number of dimensions");

        const std::array<std::size_t, Rank> shape = MakeShape(dims...);
        const std::size_t size = ComputeSize(shape);

        std::unique_ptr<T[]> next = size 
            ? std::make_unique<T[]>(size)
            : nullptr;

        data_.swap(next);
        shape_ = shape;
        size_ = size;
    }

    template <std::size_t R = Rank, typename = std::enable_if_t<R == 1> >
    void Assign(const int n1, const T& value) {
        AssignImpl(value, n1);
    }

    template <std::size_t R = Rank, typename = std::enable_if_t<R == 1> >
    void Assign(std::initializer_list<T> values) {
        ArrayND tmp;
        tmp.Resize(values.size());

        if (!tmp.Empty()) {
            std::copy(values.begin(), values.end(), tmp.data_.get());
        }

        Swap(tmp);
    }

    template <std::size_t R = Rank, typename = std::enable_if_t<R == 2> >
    void Assign(const int n1, const int n2, const T& value) {
        AssignImpl(value, n1, n2);
    }

    template <std::size_t R = Rank, typename = std::enable_if_t<R == 2> >
    void Assign(std::initializer_list<std::initializer_list<T> > values) {
        const std::size_t n1 = values.size();
        const std::size_t n2 = (n1 == 0) ? 0 : values.begin()->size();

        // Check that all rows have the same size.
        for (const auto& row : values) {
            if (row.size() != n2) {
                throw std::invalid_argument("Assign: Inconsistent initializer list dimensions");
            }
        }

        ArrayND tmp;
        tmp.Resize(n1, n2);

        // Copy elements in row-major order.
        if (!tmp.Empty()) {
            T* dest = tmp.data_.get();

            for (const auto& row : values) {
                dest = std::copy(row.begin(), row.end(), dest);
            }
        }

        Swap(tmp);
    }

    template <std::size_t R = Rank, typename = std::enable_if_t<R == 3> >
    void Assign(const int n1, const int n2, const int n3, const T& value) {
        AssignImpl(value, n1, n2, n3);
    }

    template <std::size_t R = Rank, typename = std::enable_if_t<R == 4> >
    void Assign(const int n1, const int n2, const int n3, const int n4, const T& value) {
        AssignImpl(value, n1, n2, n3, n4);
    }

    template <std::size_t R = Rank, typename = std::enable_if_t<R == 5> >
    void Assign(const int n1, const int n2, const int n3, const int n4, const int n5, const T& value) {
        AssignImpl(value, n1, n2, n3, n4, n5);
    }

    template <std::size_t R = Rank, typename = std::enable_if_t<R == 6> >
    void Assign(const int n1, const int n2, const int n3, const int n4, const int n5, const int n6, const T& value) {
        AssignImpl(value, n1, n2, n3, n4, n5, n6);
    }

    template <typename... Indices>
    T& operator()(Indices... indices) noexcept {
        return data_[OffsetUnchecked(indices...)];
    }

    template <typename... Indices>
    const T& operator()(Indices... indices) const noexcept {
        return data_[OffsetUnchecked(indices...)];
    }

    template <typename... Indices>
    T& At(Indices... indices) {
        return data_[OffsetChecked(indices...)];
    }

    template <typename... Indices>
    const T& At(Indices... indices) const {
        return data_[OffsetChecked(indices...)];
    }

    [[nodiscard]] T* Data() noexcept {
        return data_.get();
    }

    [[nodiscard]] const T* Data() const noexcept {
        return data_.get();
    }

    T* begin() noexcept {
        return data_.get();
    }

    const T* begin() const noexcept {
        return data_.get();
    }

    T* end() noexcept {
        return size_ == 0 ? data_.get() : data_.get() + size_;
    }

    const T* end() const noexcept {
        return size_ == 0 ? data_.get() : data_.get() + size_;
    }

    const T* cbegin() const noexcept {
        return begin();
    }

    const T* cend() const noexcept {
        return end();
    }

    [[nodiscard]] std::size_t Size() const noexcept {
        return size_;
    }

    [[nodiscard]] bool Empty() const noexcept {
        return size_ == 0;
    }

    void Clear() noexcept {
        data_.reset();
        shape_.fill(0);
        size_ = 0;
    }

    void Fill(const T& value) {
        if (size_) {
            std::fill_n(data_.get(), size_, value);
        }
    }

    [[nodiscard]] std::size_t GetDim1() const noexcept {
        return shape_[0];
    }

    [[nodiscard]] std::size_t GetDim2() const noexcept {
        static_assert(Rank >= 2);
        return shape_[1];
    }

    [[nodiscard]] std::size_t GetDim3() const noexcept {
        static_assert(Rank >= 3);
        return shape_[2];
    }

    [[nodiscard]] std::size_t GetDim4() const noexcept {
        static_assert(Rank >= 4);
        return shape_[3];
    }

    [[nodiscard]] std::size_t GetDim5() const noexcept {
        static_assert(Rank >= 5);
        return shape_[4];
    }

    [[nodiscard]] std::size_t GetDim6() const noexcept {
        static_assert(Rank >= 6);
        return shape_[5];
    }

    [[nodiscard]] const std::array<std::size_t, Rank>& Shape() const noexcept {
        return shape_;
    }

    [[nodiscard]] T Min(const std::size_t first, const std::size_t last) const {
        CheckNonEmptyRange(first, last);

        return *std::min_element(data_.get() + first, data_.get() + last);
    }

    [[nodiscard]] T Min() const {
        return Min(0, size_);
    }

    [[nodiscard]] T Max(const std::size_t first, const std::size_t last) const {
        CheckNonEmptyRange(first, last);

        return *std::max_element(data_.get() + first, data_.get() + last);
    }

    [[nodiscard]] T Max() const {
        return Max(0, size_);
    }

    [[nodiscard]] std::pair<T, T> MinMax(const std::size_t first, const std::size_t last) const {
        CheckNonEmptyRange(first, last);

        const auto [min_it, max_it] = std::minmax_element(data_.get() + first, data_.get() + last);
        return {*min_it, *max_it};
    }

    [[nodiscard]] std::pair<T, T> MinMax() const {
        return MinMax(0, size_);
    }

    template <typename U = T>
    [[nodiscard]] U Sum(const std::size_t first, const std::size_t last) const {
        CheckRange();

        if (first == last) {
            return U{};
        }

        return std::accumulate(data_.get() + first, data_.get() + last, U{});
    }

    template <typename U = T>
    [[nodiscard]] U Sum() const {
        return Sum<U>(0, size_);
    }

private:
    std::unique_ptr<T[]> data_;
    std::array<std::size_t, Rank> shape_{};
    std::size_t size_ = 0;

    template <typename... Dims>
    void AssignImpl(const T& value, Dims... dims) {
        ArrayND tmp;
        tmp.Resize(dims...);
        tmp.Fill(value);
        Swap(tmp);
    }

    template <typename D>
    static std::size_t CheckedDimension(D value) {
        static_assert(std::is_integral_v<D>, "Dimensions must be integral");

        if constexpr (std::is_signed_v<D>) {
            if (value < 0) {
                throw std::invalid_argument("Negative array dimension.");
            }
        }

        if constexpr (std::numeric_limits<D>::digits > std::numeric_limits<std::size_t>::digits) {
            if (value > static_cast<D>(std::numeric_limits<std::size_t>::max())) {
                throw std::length_error(
                    "Array dimension overflow"
                );
            }
        }

        return static_cast<std::size_t>(value);
    }

    template <typename... Dims>
    static std::array<std::size_t, Rank> MakeShape(Dims... dims) {
        return {CheckedDimension(dims)...};
    }

    static std::size_t ComputeSize(const std::array<std::size_t, Rank>& shape) {
        for (const std::size_t d : shape) {
            if (d == 0) {
                return 0;
            }
        }

        std::size_t size = 1;

        for (const std::size_t d : shape) {
            if (size > std::numeric_limits<std::size_t>::max() / d) {
                throw std::length_error("Array dimensions overflow");
            }
            size *= d;
        }

        if (size > std::numeric_limits<std::size_t>::max() / sizeof(T)) {
            throw std::length_error("Array byte size overflow");
        }

        return size;
    }

    template <typename... Indices>
    std::size_t OffsetUnchecked(Indices... indices) const noexcept {
        static_assert(sizeof...(Indices) == Rank, "Wrong number of indices");
        static_assert((std::is_integral_v<Indices> && ...), "Indices must be integral");

        const std::array<std::size_t, Rank> idx{static_cast<std::size_t>(indices)...};

        std::size_t offset = idx[0];

        for (std::size_t i = 1; i < Rank; ++i) {
            offset = offset * shape_[i] + idx[i];
        }

        return offset;
    }

    template <typename I>
    static std::size_t CheckedIndex(I value) {
        static_assert(std::is_integral_v<I>, "Indices must be integral");

        if constexpr (std::is_signed_v<I>) {
            if (value < 0) {
                throw std::out_of_range("Negative array index");
            }
        }

        if constexpr (std::numeric_limits<I>::digits > std::numeric_limits<std::size_t>::digits) {
            if (value > static_cast<I>(std::numeric_limits<std::size_t>::max())) {
                throw std::out_of_range("Array index overflow");
            }
        }

        return static_cast<std::size_t>(value);
    }

    template <typename... Indices>
    std::size_t OffsetChecked(Indices... indices) const {
        static_assert(sizeof...(Indices) == Rank, "Wrong number of indices");

        const std::array<std::size_t, Rank> idx{CheckedIndex(indices)...};

        std::size_t offset = 0;

        for (std::size_t i = 0; i < Rank; ++i) {
            if (idx[i] >= shape_[i]) {
                throw std::out_of_range("Array index out of range");
            }

            offset = offset * shape_[i] + idx[i];
        }

        return offset;
    }

    void CheckRange(const std::size_t first, const std::size_t last) const {
        if (first > last || last > size_) {
            throw std::out_of_range("Invalid array range");
        }
    }

    void CheckNonEmptyRange(const std::size_t first, const std::size_t last) const {
        CheckRange(first, last);

        if (first == last) {
            throw std::domain_error("Array range is empty");
        }
    }
};

template <typename T> using Array1D = ArrayND<T, 1>;
template <typename T> using Array2D = ArrayND<T, 2>;
template <typename T> using Array3D = ArrayND<T, 3>;
template <typename T> using Array4D = ArrayND<T, 4>;
template <typename T> using Array5D = ArrayND<T, 5>;
template <typename T> using Array6D = ArrayND<T, 6>;

}

#endif /* ARRAY_HPP_ */
