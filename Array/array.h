#ifndef ARRAY_H
#define ARRAY_H

#include <iostream>

template<typename T,size_t S>
class Array
{
	public:
		constexpr T* begin() noexcept {return m_Data;}
		constexpr T* end() noexcept {return m_Data + S;}

		constexpr T* begin() const noexcept {return m_Data;}
		constexpr T* end() const noexcept {return m_Data + S;}

		constexpr size_t Size() const { return S;}

		T& operator[](size_t index) {return m_Data[index];}
		const T& operator[](size_t index) const {return m_Data[index];}

		T* Data() {return m_Data;}
		const T* Data() const {return m_Data;}

	private:
		T m_Data[S];

};

#endif //ARRAY_H
