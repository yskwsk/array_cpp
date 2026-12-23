// SPDX-License-Identifier: Apache-2.0

#include <array_cpp/array.hpp>

#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <utility>


template <class E, class F>
void ExpectThrow(F f) {
    bool caught = false;
    try {
        f();
    } catch (const E&) {
        caught = true;
    }
    assert(caught);
}


void TestDefaultConstructor() {
    array::Array2D<double> a;
    assert(a.Empty() && a.Size() == 0 && a.Data() == nullptr);
    assert(a.GetDim1() == 0 && a.GetDim2() == 0);
}


void TestConstructor() {
    array::Array1D<int> a(2, 7);
    array::Array2D<int> b(2, 3, 7);
    array::Array3D<int> c(2, 3, 2, 7);
    array::Array4D<int> d(2, 3, 2, 2, 7);
    array::Array5D<int> e(2, 3, 2, 2, 2, 7);
    array::Array6D<int> f(2, 3, 2, 2, 2, 2, 7);
    assert(a.Size() ==  2 && b.Size() ==  6 && c.Size() == 12);
    assert(d.Size() == 24 && e.Size() == 48 && f.Size() == 96);
    assert(a(1) == 7 && b(1,2) == 7 && c(1,2,1) == 7);
    assert(d(1,2,1,1) == 7 && e(1,2,1,1,1) == 7 && f(1,2,1,1,1,1) == 7);
    array::Array2D<double> z(2,3);
    assert(z(1,2)==0.0);
}


void TestResize() {
    array::Array2D<double> a(2, 3, 5.0);
    a.Resize(3,4);
    assert(a.Size() == 12 && a.GetDim1() == 3 && a.GetDim2() == 4);
    assert(std::all_of(a.begin(), a.end(), [](double x){ return x == 0.0; }));
}


void TestAssign() {
    array::Array2D<double> a;
    a.Assign(3, 4, 2.0);
    assert(a.Size() == 12 && a(2, 3) == 2.0);
    a.Assign(2, 2, a(0, 0));
    assert(a.Size() == 4 && a(1, 1) == 2.0);
}


void TestFill() {
    array::Array1D<double> a(5);
    a.Fill(3.0);
    assert(std::accumulate(a.begin(), a.end(), 0.0) == 15.0);
    a=2.0;
    assert(std::accumulate(a.begin(), a.end(), 0.0) == 10.0);
}


void TestElementAccess() {
    array::Array2D<int> a(2, 3);
    a(1, 2) = 9;
    a.At(0, 1) = 4;
    const auto& b=a;
    assert(b.At(1, 2) == 9 && b(0, 1) == 4);
}


void TestMemoryLayout() {
    array::Array3D<int> a(2, 3, 4);
    for(int i = 0; i < 2; ++i) {
        for(int j = 0; j < 3; ++j) {
            for(int k = 0; k < 4; ++k) {
                const int n = (i * 3 + j) * 4 + k;
                a(i, j, k) = n;
                assert(&a(i, j, k) == a.Data() + n);
                assert(a.At(i, j ,k) == n);
            }
        }
    }
}


void TestCopyConstructor() {
    array::Array2D<int> a(2, 3, 7);
    array::Array2D<int> b(a);
    assert(a.Shape() == b.Shape() && a.Data() != b.Data());
    b(0, 0) = 9;
    assert(a(0, 0) == 7);
}


void TestCopyAssignment() {
    const array::Array2D<int> a(2, 3, 7);
    array::Array2D<int> b(1, 1);
    b = a;
    assert(b.Shape() == a.Shape() && b.Data() != a.Data() && b(1, 2) == 7);

    const auto& self = b;
    b = self;
    assert(b(1, 2) == 7);
}


void TestMoveConstructor() {
    array::Array2D<int> a(2,3,7);
    auto p = a.Data();
    array::Array2D<int> b(std::move(a));
    assert(b.Data() == p && b(1, 2) == 7 && a.Empty() && !a.Data());
    assert(a.GetDim1() == 0 && a.GetDim2() == 0);
}


void TestMoveAssignment() {
    array::Array2D<int> a(2, 3, 7), b(1, 1);
    auto p = a.Data();
    b = std::move(a);
    assert(b.Data() == p && b(1,2) == 7 && a.Empty() && !a.Data());
    auto& self=b;
    b = std::move(self);
    assert(b.Data() == p);
}


void TestSwap() {
    array::Array1D<int> a(2, 3), b(4, 5);
    auto p = a.Data();
    auto q = b.Data();
    a.Swap(b);
    assert(a.Data() == q && b.Data() == p && a.Size() == 4 && b.Size() == 2);
}


void TestIterators() {
    array::Array1D<int> a(5);
    std::iota(a.begin(), a.end(), 1);
    assert(std::accumulate(a.cbegin(), a.cend(), 0) == 15);
    assert(*std::min_element(a.cbegin(), a.cend()) == 1);
    const auto& b = a;
    assert(b.end() - b.begin() == 5);
}


void TestClear() {
    array::Array2D<int> a(2, 3);
    a.Clear();
    a.Clear();
    assert(a.Empty() && !a.Data() && a.GetDim1() == 0 && a.GetDim2() == 0);
}


void TestZeroDimension() {
    array::Array2D<int> a(3, 0);
    assert(a.Empty() && !a.Data() && a.GetDim1() == 3 && a.GetDim2() == 0);
    assert(a.begin() == a.end());
    a.Fill(1);
    ExpectThrow<std::out_of_range>([&]{a.At(0, 0);});
}


void TestInitializeArray1D() {
    array::Array1D<int> a = {4, 5, 3, 4, 1, 2, 9};
    assert(a.Size() == 7 && a(0) == 4 && a(3) == 4 && a(6) == 9);
    a = {6, 3, 2, 5, 1};
    assert(a.Size() == 5 && a(1) == 3 && a(3) == 5);

    array::Array1D<int> b{5};
    assert(b.Size() == 1 && b(0) == 5);

    array::Array1D<int> c{3, 4, 1, 2};
    assert(c.Size() == 4 && c(0) == 3 && c(3) == 2);
}


void TestInitializeArray2D() {
    array::Array2D<int> a = {
        {1, 2, 3, 4},
        {5, 6, 7, 8}
    };
    assert(a.Size() == 8 && a.GetDim1() == 2 && a.GetDim2() == 4);
    assert(a(0, 1) == 2 && a(1, 3) == 8);

    array::Array2D<int> b{
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    assert(b.Size() == 9 && b.GetDim1() == 3 && b.GetDim2() == 3);
    assert(b(0, 0) == 1 && b.At(1, 1) == 5 && b(2, 2) == 9);
}


void TestMinMax() {
    array::Array1D<int> a = {1, 3, 4, 6, 2, 9, 7, 8, 5};
    assert(a.Min() == 1);
    assert(a.Min(3, 7) == 2);
    assert(a.Max() == 9);
    assert(a.Max(1, 4) == 6);
    const auto p1 = a.MinMax();
    assert(p1.first == 1 && p1.second == 9);
    const auto p2 = a.MinMax(1, 5);
    assert(p2.first == 2 && p2.second == 6);
}


void TestExceptions() {
    array::Array2D<double> a(2,3);
    ExpectThrow<std::invalid_argument>([&]{a.Resize(-1, 3);});
    ExpectThrow<std::out_of_range>([&]{a.At(-1, 0);});
    ExpectThrow<std::out_of_range>([&]{a.At(2, 0);});
    ExpectThrow<std::out_of_range>([&]{a.At(0, 3);});
    const auto max=std::numeric_limits<std::size_t>::max();
    ExpectThrow<std::length_error>([&]{a.Resize(max, 2);});
    ExpectThrow<std::length_error>([&]{a.Resize(max, 1);});
}


void TestExceptionSafety() {
    array::Array2D<double> a(2, 3, 7.0);
    auto p = a.Data();
    ExpectThrow<std::invalid_argument>([&]{a.Resize(-1, 3);});
    ExpectThrow<std::invalid_argument>([&]{a.Assign(2, -1, 0.0);});
    assert(a.Data() == p && a.Size() == 6 && a.GetDim1() == 2 && a.GetDim2() == 3 && a(1, 2) == 7.0);
}


int main() {
    const std::pair<const char*,void(*)()> tests[] = {
        {"DefaultConstructor", TestDefaultConstructor},
        {"Constructor", TestConstructor},
        {"Resize", TestResize},
        {"Assign", TestAssign},
        {"Fill", TestFill},
        {"ElementAccess", TestElementAccess},
        {"MemoryLayout", TestMemoryLayout},
        {"CopyConstructor", TestCopyConstructor},
        {"CopyAssignment", TestCopyAssignment},
        {"MoveConstructor", TestMoveConstructor},
        {"MoveAssignment", TestMoveAssignment},
        {"Swap", TestSwap},
        {"Iterators", TestIterators},
        {"Clear", TestClear},
        {"ZeroDimension", TestZeroDimension},
        {"InitializeArray1D", TestInitializeArray1D},
        {"InitializeArray2D", TestInitializeArray2D},
        {"MinMax", TestMinMax},
        {"Exceptions", TestExceptions},
        {"ExceptionSafety", TestExceptionSafety}
    };

    for (const auto& test: tests) {
        test.second();
        std::cout << "[PASS] " << test.first << '\n';
    }

    std::cout << "All tests passed.\n";

    return 0;
}
