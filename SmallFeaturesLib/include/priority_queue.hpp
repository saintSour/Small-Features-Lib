#pragma once
#include <vector>
#include <queue>

namespace sf
{
	template <class T, class Container = std::vector<T>, class Predicat = std::less<typename Container::value_type>>
	class priority_queue
	{
	public:
		using value_type = typename Container::value_type;

		priority_queue() = default;

		priority_queue(const Container& container) : cont(container)
		{
			BinaryHeap::make_heap(cont, pred);
		}

		priority_queue(Container&& container) : cont(std::move(container))
		{
			BinaryHeap::make_heap(cont, pred);
		}

		const T& top() const noexcept(false)//noexcept(noexcept(cont.front()))
		{
			if (cont.empty())
			{
				throw std::out_of_range("Cannot top() an empty queue");
			}

			return cont.front();
		}

		void pop() noexcept(false)
		{
			if (cont.empty())
			{
				throw std::out_of_range("Cannot pop() an empty queue");
			}

			T root = cont.front();

			cont[0] = cont.back();
			cont.pop_back();

			if (!cont.empty())
			{
				BinaryHeap::sift_down(cont, pred, 0); //Maybe can cause problems in the future
			}
		}

		void push(const T& value)
		{
			cont.push_back(value);
			BinaryHeap::sift_up(cont, cont.size() - 1);
		}

		void push(T&& value)
		{
			cont.push_back(value);
			BinaryHeap::sift_up(cont, cont.size() - 1);
		}

		bool empty() const noexcept//noexcept(noexcept(cont.empty()))
		{
			return cont.empty();
		}

		size_t size() const noexcept
		{
			return cont.size();
		}

	private:
		class BinaryHeap
		{
		private:
			BinaryHeap() = delete;

		public:
			static size_t get_parent(size_t index)
			{
				return (index - 1) / 2;
			}

			static size_t get_left_child(size_t index)
			{
				return 2 * index + 1;
			}

			static size_t get_right_child(size_t index)
			{
				return 2 * index + 2;
			}

			static void sift_up(Container& cont, const Predicat& pred, const size_t index)
			{
				//for (size_t i = index; i > 0 && cont[get_parent(i)] < cont[i]; i = get_parent(i))
				for (size_t i = index; i > 0 && pred(cont[get_parent(i)], cont[i]); i = get_parent(i))
				{
					std::swap(cont[get_parent(i)], cont[i]);
				}
			}

			static void sift_down(Container& cont, const Predicat& pred, const size_t index)
			{
				int minIndex = index;
				int left = get_left_child(index);
				int right = get_right_child(index);

				//if (left < cont.size() && cont[minIndex] < cont[left])
				if (left < cont.size() && pred(cont[minIndex], cont[left]))
				{
					minIndex = left;
				}

				//if (right < cont.size() && cont[minIndex] < cont[right])
				if (right < cont.size() && pred(cont[minIndex], cont[right]))
				{
					minIndex = right;
				}

				if (minIndex != index)
				{
					std::swap(cont[minIndex], cont[index]);
					sift_down(cont, pred, minIndex);
				}
			}

			static void make_heap(Container& cont, const Predicat& pred)
			{
				for (int i = 0; i < cont.size(); i++)
				{
					BinaryHeap::sift_up(cont, pred, cont.size() - 1 - i);
				}
			}
		};

	protected:
		Container cont;
		Predicat pred;
	};
}