#pragma once

#include "Fwd.h"

namespace Daydream
{
	// 회전, 관성 텐서처럼 위치가 필요 없는 변환. 규약은 Matrix4x4와 같다
	//   v * A * B   → A를 먼저, B를 나중에 적용
	//   회전 행렬의 행이 로컬 축이다
	// 책의 열 벡터 식 y = M x는 여기서 y = x * Mᵀ이다
	template<typename T>
	struct Matrix<3, 3, T>
	{
		union
		{
			T values[9];
			T mat[3][3];
		};

		// Matrix4x4처럼 기본값은 단위행렬이다. 더해 나갈 값이면 Zero()로 시작할 것
		Matrix()
		{
			for (UInt64 i = 0; i < 9; ++i) values[i] = static_cast<T>(0);
			mat[0][0] = static_cast<T>(1);
			mat[1][1] = static_cast<T>(1);
			mat[2][2] = static_cast<T>(1);
		}

		Matrix(std::initializer_list<T> _values)
		{
			assert(_values.size() <= 9 && "initializer list size must be less than or equal to 9");

			for (UInt64 i = 0; i < 9; ++i) values[i] = static_cast<T>(0);

			auto it = _values.begin();
			for (UInt64 i = 0; i < _values.size(); ++i, ++it)
			{
				values[i] = *it;
			}
		}

		[[nodiscard]] static Matrix Identity() { return Matrix(); }
		[[nodiscard]] static Matrix Zero() { return CreateDiagonal(Vector<3, T>()); }

		T* operator[](UInt64 _row) { return mat[_row]; }
		const T* operator[](UInt64 _row) const { return mat[_row]; }

		[[nodiscard]] Matrix operator+(const Matrix& _other) const;
		[[nodiscard]] Matrix operator-(const Matrix& _other) const;
		[[nodiscard]] Matrix operator*(const Matrix& _other) const;
		[[nodiscard]] Matrix operator*(T _scalar) const;

		[[nodiscard]] Matrix Transposed() const;

		// 주의: 역행렬이 없으면 단위행렬을 주는 Matrix4x4와 달리 영행렬이다
		// 관성이 무한대인 물체처럼 "어떤 힘에도 움직이지 않는다"로 이어지게 한다
		[[nodiscard]] Matrix Inversed() const;

		[[nodiscard]] static Matrix CreateDiagonal(const Vector<3, T>& _diagonal);
		[[nodiscard]] static Matrix CreateRotation(const Quat<T>& _unitQuaternion);
		[[nodiscard]] static Matrix CreateSkew(const Vector<3, T>& _v);         // x * CreateSkew(v) == Cross(v, x)
	};
}
