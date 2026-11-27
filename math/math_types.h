#pragma once
#include "external/linalg.h"

namespace math {

    // linalg::vec<T,M> defines a fixed-length vector containing exactly M elements of type T
    template <int N, class T>
    using Vec = linalg::vec<T, N>;
    
    template <class T>
    using Vec3 = Vec<3, T>;
    using Vec3f = Vec3<float>;
    
    template <class T>
    using Vec4 = Vec<4, T>;
    using Vec4f = Vec4<float>;
    
    // linalg::mat<T,M,N> defines a fixed-size matrix containing exactly M rows and N columns of type T, in column-major order.
    template <class T, int M, int N>
    using Mat = linalg::mat<T, M, N>;
    
    template <class T>
    using Mat2 = Mat<T, 2, 2>;
    
    template <class T>
    using Mat3 = Mat<T, 3, 3>;
    
    template <class T>
    using Mat4 = Mat<T, 4, 4>;
    
    using Mat2f = Mat2<float>;
    using Mat3f = Mat3<float>;
    using Mat4f = Mat4<float>;
} // namespace math