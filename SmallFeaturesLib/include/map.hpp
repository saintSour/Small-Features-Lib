#pragma once

#include <iostream>

namespace sf
{
	template <class T>
	class Comparator
	{
	public:
		Comparator() = default;

		bool operator()(const T& left, const T& right) const
		{
			return left < right;
		}

		bool operator()(T&& left, T&& right) const
		{
			return left < right;
		}
	};

	template <class KT, class VT, class Comp = Comparator<KT>>
	class map
	{
	private:
		using key_type = KT;
		using value_type = VT;
		
		struct TreeNode
		{
			std::pair<const KT, VT> kv_pair;
			bool is_red;
			TreeNode* parent;
			TreeNode* left;
			TreeNode* right;

			TreeNode() = delete;

			TreeNode(const std::pair<const KT, VT>& _pair) : kv_pair(_pair)
			{
				is_red = true;
				parent = nullptr;
				left = nullptr;
				right = nullptr;
			}

			static void leftRotate(map& _map, TreeNode* _node)
			{
				TreeNode* y = _node->right;
				_node->right = (_node->right != nullptr) ? y->left : nullptr;

				if (y->left != nullptr)
					y->left->parent = _node;

				y->parent = _node->parent;

				if (_node->parent == nullptr)
					_map.root = y;
				else if (_node == _node->parent->left)
					_node->parent->left = y;
				else
					_node->parent->right = y;

				y->left = _node;
				_node->parent = y;
			}

			static void rightRotate(map& _map, TreeNode* _node)
			{
				TreeNode* x = _node->left;
				_node->left = (_node->left != nullptr) ? x->right : nullptr;

				if (x->right != nullptr)
					x->right->parent = _node;

				x->parent = _node->parent;

				if (_node->parent == nullptr)
					_map.root = x;
				else if (_node == _node->parent->left)
					_node->parent->left = x;
				else
					_node->parent->right = x;

				x->right = _node;
				_node->parent = x;
			}

			static TreeNode* getMin(TreeNode* _node)
			{
				while (_node->left != nullptr)
				{
					_node = _node->left;
				}

				return _node;
			}

			static TreeNode* binarySearch(TreeNode* _node, key_type _key, const Comp& _comp)
			{
				if (_node == nullptr || (!_comp(_node->kv_pair.first, _key) &&
					!_comp(_key, _node->kv_pair.first)))
				{
					return _node;
				}

				if (_comp(_key, _node->kv_pair.first))
				{
					return binarySearch(_node->left, _key, _comp);
				}
				else
				{
					return binarySearch(_node->right, _key, _comp);
				}
			}

			static size_t remove(map& _map, key_type _key)
			{
				TreeNode* nodeToDel = binarySearch(_map.root, _key, _map.comp);

				if (nodeToDel == nullptr)
				{
					return 0;
				}

                bool removedColor = nodeToDel->is_red;
				TreeNode* x = nullptr;            // node that moved into deleted node's position (may be nullptr)
				TreeNode* xParent = nullptr;      // parent to use for fixup when x is nullptr
				TreeNode* nodeRemoved = nullptr;  // the node that will actually be removed

				if (getChildrenCount(nodeToDel) < 2)
				{
					// nodeToDel has at most one non-null child
					nodeRemoved = nodeToDel;
					x = getChildOrMock(nodeToDel);
					transplantNode(_map, nodeToDel, x);
					xParent = (x != nullptr) ? x->parent : nodeRemoved->parent;
				}
				else
				{
					TreeNode* y = getMin(nodeToDel->right);
					removedColor = y->is_red;
					x = y->right;

					if (y->parent == nodeToDel)
					{
						xParent = y;
					}
					else
					{
						transplantNode(_map, y, y->right);
						xParent = y->parent;
						y->right = nodeToDel->right;
						if (y->right)
							y->right->parent = y;
					}

					transplantNode(_map, nodeToDel, y);
					y->left = nodeToDel->left;
					if (y->left)
						y->left->parent = y;
					y->is_red = nodeToDel->is_red;

					nodeRemoved = nodeToDel;
				}

				_map._size--;

				if (!removedColor)
				{
					fixRulesAfterRemoval(_map, x, xParent);
				}

				return 1;
			}

			static bool isBlackOrMock(TreeNode* _node)
			{
				if (_node == nullptr || !_node->is_red)
				{
					return true;
				}

				return false;
			}

            static void fixRulesAfterRemoval(map& _map, TreeNode* _node, TreeNode* _parent)
			{
				TreeNode* x = _node;
				TreeNode* p = _parent;

				if (p == nullptr)
				{
					if (x != nullptr)
					{
						x->is_red = false;
					}
					else if (_map.root != nullptr)
					{
						_map.root->is_red = false;
					}

					return;
				}

				while (x != _map.root && isBlackOrMock(x))
				{
					TreeNode* brother = nullptr;

					if (p->left == x)
					{
						brother = p->right;

						if (!isBlackOrMock(brother))
						{
							brother->is_red = false;
							p->is_red = true;
							leftRotate(_map, p);
							brother = p->right;
						}

						if (brother != nullptr && isBlackOrMock(brother->left) && isBlackOrMock(brother->right))
						{
							brother->is_red = true;
							x = p;
							p = p->parent;
						}
						else
						{
							if (brother != nullptr && isBlackOrMock(brother->right))
							{
								if (brother->left)
									brother->left->is_red = false;
								brother->is_red = true;
								rightRotate(_map, brother);
								brother = p->right;
							}

                            if (brother != nullptr)
							{
								bool parentColor = p->is_red;
								brother->is_red = parentColor;

								if (brother->right != nullptr)
								{
									brother->right->is_red = false;
								}
							}

							p->is_red = false;
							leftRotate(_map, p);
							x = _map.root;
							p = nullptr;
						}
					}
					else
					{
						brother = p->left;

						if (!isBlackOrMock(brother))
						{
							brother->is_red = false;
							p->is_red = true;
							rightRotate(_map, p);
							brother = p->left;
						}

						if (brother != nullptr && isBlackOrMock(brother->left) && isBlackOrMock(brother->right))
						{
							brother->is_red = true;
							x = p;
							p = p->parent;
						}
						else
						{
							if (brother != nullptr && isBlackOrMock(brother->left))
							{
								if (brother->right)
									brother->right->is_red = false;
								brother->is_red = true;
								leftRotate(_map, brother);
								brother = p->left;
							}

                            if (brother != nullptr)
							{
								bool parentColor = p->is_red;
								brother->is_red = parentColor;
								if (brother->left != nullptr)
								{
									brother->left->is_red = false;
								}
							}

							p->is_red = false;
							rightRotate(_map, p);
							x = _map.root;
							p = nullptr;
						}
					}
				}

				if (x)
					x->is_red = false;
				else if (_map.root)
					_map.root->is_red = false;
			}

			static size_t getChildrenCount(TreeNode* _node)
			{
				size_t count = 0;

				if (_node->left != nullptr)
					count++;
				if (_node->right != nullptr)
					count++;

				return count;
			}

			static TreeNode* getChildOrMock(TreeNode* _node)
			{
				return (_node->left != nullptr) ? _node->left : _node->right;
			}

			static void transplantNode(map& _map, TreeNode* to, TreeNode* from)
			{
				if (to == nullptr)
				{
					return;
				}

				TreeNode* parent = to->parent;
				
				if (to == _map.root)
				{
					_map.root = from;
				}
				else if (to == to->parent->left)
				{
					//delete to;
					parent->left = from;
				}
				else
				{
					//delete to;
					parent->right = from;
				}

				if (from != nullptr)
				{
					from->parent = to->parent;
				}
			}

			//ЕСЛИ НЕ ЗАРАБОТАЕТ ТО ДОБАВИТЬ ССЫЛКУ НА УЗЕЛ
			static void rebalance(map& _map, TreeNode* _node)
			{
				TreeNode* uncle;

				while (_node->parent != nullptr && _node->parent->is_red)
				{
					if (_node->parent == _node->parent->parent->left)
					{
						uncle = _node->parent->parent->right;
						
						if (uncle == nullptr || !uncle->is_red)
						{
							if (_node == _node->parent->right)
							{
								_node = _node->parent;
								leftRotate(_map, _node);
							}

							_node->parent->is_red = false;
							_node->parent->parent->is_red = true;
							rightRotate(_map, _node->parent->parent);
						}
						else
						{
							_node->parent->is_red = false;
							uncle->is_red = false;
							_node->parent->parent->is_red = true;
							_node = _node->parent->parent;
						}
					}
					else
					{
						uncle = _node->parent->parent->left;

						if (uncle == nullptr || !uncle->is_red)
						{
							if (_node == _node->parent->left)
							{
								_node = _node->parent;
								rightRotate(_map, _node);
							}

							_node->parent->is_red = false;
							_node->parent->parent->is_red = true;
							leftRotate(_map, _node->parent->parent);
						}
						else
						{
							_node->parent->is_red = false;
							uncle->is_red = false;
							_node->parent->parent->is_red = true;
							_node = _node->parent->parent;
						}
					}
				}
				_map.root->is_red = false;
			}

			static bool insert(map& _map, const std::pair<const key_type, value_type>& _pair)
			{
				TreeNode* current = _map.root;
				TreeNode* parent = nullptr;

				while (current != nullptr)
				{
					parent = current;

					if (_map.comp(_pair.first, current->kv_pair.first))
					{
						current = current->left;
					}
					else if (_map.comp(current->kv_pair.first, _pair.first))
					{
						current = current->right;
					}
					else
					{
						return false;
					}
				}

				TreeNode* node = new TreeNode(_pair);
				node->parent = parent;
				
				if (parent == nullptr)
				{
					_map.root = node;
				}
				else if (_map.comp(_pair.first, parent->kv_pair.first))
				{
					parent->left = node;
				}
				else //if (_map.comp(parent->kv_pair.first, _pair.first))
				{
					parent->right = node;
				}
				
				_map._size++;

				rebalance(_map, node);

				return true;
			}
		};

		void _printInOrder(const TreeNode* _node) const noexcept
		{
			if (_node == nullptr)
			{
				return;
			}

			if (_node->left != nullptr)
			{
				_printInOrder(_node->left);
			}

			std::cout << '{' << _node->kv_pair.first << ", " << _node->kv_pair.second << '}' << std::endl;

			if (_node->right != nullptr)
			{
				_printInOrder(_node->right);
			}
		}

		void _copyInOrder(const TreeNode* _node)
		{
			if (_node == nullptr)
			{
				return;
			}
			
			_copyInOrder(_node->left);
			
			insert(_node->kv_pair);

			_copyInOrder(_node->right);
		}

		size_t _size;
		TreeNode* root;
		Comp comp;

	public:
		map() : comp(), _size(0)
		{
			root = nullptr;
		}

		map(const map& right) : comp(right.comp), _size(0)
		{
			/*
			* Must be sf::map::iterator
			root = nullptr;
			for (const auto& pair : right)
			{
				insert(pair);
			}
			*/
			root = nullptr;
			_copyInOrder(right.root);
		}

		map(map&& right) noexcept : comp(std::move(right.comp)), _size(right._size), root(right.root)
		{
			right.root = nullptr;
			right._size = 0;
		}

		map& operator=(const map& right)
		{
			clear();
			comp = right.comp;
			_size = 0;

			_copyInOrder(right.root);
		}

		~map() noexcept
		{
			clear();
		}

		size_t size() const noexcept
		{
			return _size;
		}

		bool insert(const std::pair<const key_type, value_type>& pair)
		{
			return TreeNode::insert(*this, pair);
		}

		bool empty() const noexcept
		{
			return _size == 0;
		}

		size_t erase(const key_type& key_val) noexcept
		{
			return TreeNode::remove(*this, key_val);
		}

		void clear() noexcept
		{
			while (root != nullptr)
			{
				erase(root->kv_pair.first);
			}
		}

		[[temporary]]
		void print() const noexcept
		{
			_printInOrder(this->root);
		}

		value_type& operator[](const key_type& key)
		{
			TreeNode* found = TreeNode::binarySearch(root, key, comp);

			if (found == nullptr)
			{
				TreeNode::insert(*this, { key, value_type() });
				found = TreeNode::binarySearch(root, key, comp);
			}

			return found->kv_pair.second;
		}

		value_type& at(const key_type& key) noexcept(false)
		{
			TreeNode* found = TreeNode::binarySearch(root, key, comp);

			if (found == nullptr)
			{
				throw std::out_of_range("Element's key is invalid");
			}

			return found->kv_pair.second;
		}

		value_type& at(key_type&& key) noexcept(false)
		{
			TreeNode* found = TreeNode::binarySearch(root, key, comp);

			if (found == nullptr)
			{
				throw std::out_of_range("Element's key is invalid");
			}

			return found->kv_pair.second;
		}
	};
}