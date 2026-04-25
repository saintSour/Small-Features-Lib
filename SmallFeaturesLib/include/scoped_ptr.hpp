#pragma once

namespace sf
{
	template <class T>
	class scoped_ptr
	{
	private:
		T* ptr;
	public:
		using value_type = T;

		explicit scoped_ptr(T* ptr = 0) noexcept
		{
			std::cout << "CTOR" << std::endl;
			this->ptr = ptr;
		}

		~scoped_ptr()
		{
			if (ptr != 0)
			{
				delete ptr; //or delete[]
				std::cout << "DESCTOR" << std::endl;
			}
		}

		T& operator*() const noexcept
		{
			static_assert(ptr != 0);
			return *ptr;
		}

		T* operator->() const noexcept
		{
			static_assert(ptr != 0);
			return ptr;
		}

		T* get() const noexcept
		{
			return ptr;
		}

		void swap(scoped_ptr& other) noexcept
		{
			T* temp = other.ptr;
			other.ptr = ptr;
			ptr = temp;
		}

		explicit operator bool() const noexcept
		{
			return ptr != 0;
		}

		/*operator unspecified - bool - type() const
		{

		}*/
	};

	template <class T>
	inline bool operator==(scoped_ptr<T> const& ptr, std::nullptr_t)
	{
		return ptr.get() == 0;
	}

	template <class T>
	inline bool operator==(std::nullptr_t, scoped_ptr<T> const& ptr)
	{
		return ptr.get() == 0;
	}

	template <class T>
	inline bool operator!=(scoped_ptr<T> const& ptr, std::nullptr_t)
	{
		return ptr.get() != 0;
	}

	template <class T>
	inline bool operator!=(std::nullptr_t, scoped_ptr<T> const& ptr)
	{
		return ptr.get() != 0;
	}

	template <class T>
	inline void swap(scoped_ptr<T>& left, scoped_ptr<T>& right)
	{
		left.swap(right);
	}
}