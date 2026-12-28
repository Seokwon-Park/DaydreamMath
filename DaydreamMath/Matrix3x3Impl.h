#pragma once

#include "Matrix3x3.h"
#include "Vector3.h"
#include "Quaternion.h"

namespace Daydream
{
	template<typename T>
	inline Vector<3, T> operator*(const Vector<3, T>& _v, const Matrix<3, 3, T>& _m)
	{
		return Vector<3, T>(
			_v.x * _m[0][0] + _v.y * _m[1][0] + _v.z * _m[2][0],
			_v.x * _m[0][1] + _v.y * _m[1][1] + _v.z * _m[2][1],
			_v.x * _m[0][2] + _v.y * _m[1][2] + _v.z * _m[2][2]);
	}

	// 행 벡터만 쓴다. 벡터는 왼쪽에 와야 한다
	template<typename T>
	inline Vector<3, T> operator*(const Matrix<3, 3, T>& _m, const Vector<3, T>& _v) = delete;

	template<typename T>
	inline Matrix<3, 3, T> Matrix<3, 3, T>::operator+(const Matrix& _other) const
	{
		Matrix result;
		for (UInt64 i = 0; i < 9; ++i)
		{
			result.values[i] = values[i] + _other.values[i];
		}
		return result;
	}

	template<typename T>
	inline Matrix<3, 3, T> Matrix<3, 3, T>::operator-(const Matrix& _other) const
	{
		Matrix result;
		for (UInt64 i = 0; i < 9; ++i)
		{
			result.values[i] = values[i] - _other.values[i];
		}
		return result;
	}

	template<typename T>
	inline Matrix<3, 3, T> Matrix<3, 3, T>::operator*(const Matrix& _other) const
	{
		Matrix result;
		for (UInt64 r = 0; r < 3; ++r)
		{
			for (UInt64 c = 0; c < 3; ++c)
			{
				result[r][c] = mat[r][0] * _other[0][c] + mat[r][1] * _other[1][c] + mat[r][2] * _other[2][c];
			}
		}
		return result;
	}

	template<typename T>
	inline Matrix<3, 3, T> Matrix<3, 3, T>::operator*(T _scalar) const
	{
		Matrix result;
		for (UInt64 i = 0; i < 9; ++i)
		{
			result.values[i] = values[i] * _scalar;
		}
		return result;
	}

	template<typename T>
	inline Matrix<3, 3, T> Matrix<3, 3, T>::Transposed() const
	{
		Matrix result;
		for (UInt64 r = 0; r < 3; ++r)
		{
			for (UInt64 c = 0; c < 3; ++c)
			{
				result[r][c] = mat[c][r];
			}
		}
		return result;
	}

	template<typename T>
	inline Matrix<3, 3, T> Matrix<3, 3, T>::Inversed() const
	{
		const T c00 = mat[1][1] * mat[2][2] - mat[1][2] * mat[2][1];
		const T c01 = mat[1][2] * mat[2][0] - mat[1][0] * mat[2][2];
		const T c02 = mat[1][0] * mat[2][1] - mat[1][1] * mat[2][0];

		// 작은 물체의 관성처럼 값이 작으면 행렬식도 아주 작다. 더한 항들의 크기에 비해 0에 가까운지를 본다
		const T t0 = mat[0][0] * c00;
		const T t1 = mat[0][1] * c01;
		const T t2 = mat[0][2] * c02;
		const T determinant = t0 + t1 + t2;
		const T size = std::abs(t0) + std::abs(t1) + std::abs(t2);
		if (std::abs(determinant) <= size * Math::GenericEpsilon<T>)
		{
			return Zero();
		}

		const T s = static_cast<T>(1) / determinant;
		Matrix result;
		result[0][0] = c00 * s;
		result[0][1] = (mat[0][2] * mat[2][1] - mat[0][1] * mat[2][2]) * s;
		result[0][2] = (mat[0][1] * mat[1][2] - mat[0][2] * mat[1][1]) * s;
		result[1][0] = c01 * s;
		result[1][1] = (mat[0][0] * mat[2][2] - mat[0][2] * mat[2][0]) * s;
		result[1][2] = (mat[0][2] * mat[1][0] - mat[0][0] * mat[1][2]) * s;
		result[2][0] = c02 * s;
		result[2][1] = (mat[0][1] * mat[2][0] - mat[0][0] * mat[2][1]) * s;
		result[2][2] = (mat[0][0] * mat[1][1] - mat[0][1] * mat[1][0]) * s;
		return result;
	}

	template<typename T>
	inline Matrix<3, 3, T> Matrix<3, 3, T>::CreateDiagonal(const Vector<3, T>& _diagonal)
	{
		Matrix result;
		result[0][0] = _diagonal.x;
		result[1][1] = _diagonal.y;
		result[2][2] = _diagonal.z;
		return result;
	}

	template<typename T>
	inline Matrix<3, 3, T> Matrix<3, 3, T>::CreateRotation(const Quat<T>& _q)
	{
		const T xx = _q.x * _q.x, yy = _q.y * _q.y, zz = _q.z * _q.z;
		const T xy = _q.x * _q.y, xz = _q.x * _q.z, yz = _q.y * _q.z;
		const T wx = _q.w * _q.x, wy = _q.w * _q.y, wz = _q.w * _q.z;

		Matrix result;
		result[0][0] = 1 - 2 * (yy + zz);
		result[0][1] = 2 * (xy + wz);
		result[0][2] = 2 * (xz - wy);
		result[1][0] = 2 * (xy - wz);
		result[1][1] = 1 - 2 * (xx + zz);
		result[1][2] = 2 * (yz + wx);
		result[2][0] = 2 * (xz + wy);
		result[2][1] = 2 * (yz - wx);
		result[2][2] = 1 - 2 * (xx + yy);
		return result;
	}

	template<typename T>
	inline Matrix<3, 3, T> Matrix<3, 3, T>::CreateSkew(const Vector<3, T>& _v)
	{
		Matrix result;
		result[0][0] = 0;     result[0][1] = _v.z;  result[0][2] = -_v.y;
		result[1][0] = -_v.z; result[1][1] = 0;     result[1][2] = _v.x;
		result[2][0] = _v.y;  result[2][1] = -_v.x; result[2][2] = 0;
		return result;
	}
}
