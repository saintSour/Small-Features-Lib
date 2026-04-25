#pragma once

#include <unordered_map>
#include <list>
#include <vector>

namespace sf
{
	template <class K, class V, class Hasher = std::hash<K>>
	class hash_map
	{
	private:
		using key_type = K;
		using value_type = V;
        using bucket_type = std::list<std::pair<K, V>>;
		using container_type = std::vector<bucket_type>;

		container_type _hash_table;
		Hasher _hasher;
		size_t _size;
		size_t _capacity;
        float _load_factor_threshold;

	public:
		hash_map() : _hasher(), _size(0), _capacity(16), _load_factor_threshold(0.75f)
		{
			_hash_table.resize(_capacity);
		}

		hash_map(const hash_map& right) : _hasher(right._hasher), _size(right._size), _capacity(right._capacity), 
			_load_factor_threshold(right._load_factor_threshold)
		{
			_hash_table = right._hash_table;
		}

        hash_map& operator=(const hash_map& right)
		{
			if (this != &right)
			{
				_hasher = right._hasher;
				_size = right._size;
				_capacity = right._capacity;
				_hash_table = right._hash_table;
			}
			return *this;
		}
		
		value_type& operator[](const key_type& key)
		{
			size_t index = _hasher(key) % _capacity;
			bucket_type& bucket = _hash_table[index];

			for (auto& pair : bucket)
			{
				if (pair.first == key)
				{
					return pair.second;
				}
			}

			bucket.emplace_back(key, value_type());
			_size++;
			return bucket.back().second;
		}

        value_type& at(const key_type& key)
		{
			size_t index = _hasher(key) % _capacity;
			bucket_type& bucket = _hash_table[index];

			for (auto& pair : bucket)
			{
				if (pair.first == key)
					return pair.second;
			}

			throw std::out_of_range("Key not found");
		}

		size_t size() const noexcept
		{
			return _size;
		}

		size_t capacity() const noexcept
		{
			return _capacity;
		}

		size_t erase(const key_type& key) noexcept
		{
			size_t index = _hasher(key) % _capacity;
			bucket_type& bucket = _hash_table[index];

			for (auto& it = bucket.begin(); it != bucket.end(); ++it)
			{
				if (it->first == key)
				{
					bucket.erase(it);
					_size--;
					return 1;
				}
			}
			return 0;
		}


		void clear() noexcept
		{
			_hash_table.clear();
			_size = 0;
			_capacity = 16;;
			_hash_table.resize(_capacity);
		}
	};

	void test()
	{
		std::unordered_map<int, int> unmap;
		unmap;
	}
}
