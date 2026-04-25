#include "gtest/gtest.h"
#include "map.hpp"
#include "hash_map.hpp"
#include "graph-a.hpp"
TEST(map_tests, Chars) 
{
	sf::map<char, int> mp_str;

	mp_str.insert({ 'A', 1 });
	mp_str.insert({ 'B', 2 });
	mp_str.insert({ 'D', 3 });
	mp_str.insert({ 'Z', 4 });
	mp_str.insert({ 'C', 5 });
	mp_str.insert({ 'X', 6 });

	EXPECT_EQ(mp_str.size(), 6);

	/*mp_str.erase('C');
	mp_str.erase('A');
	mp_str['Y'];
	mp_str['Z'] = 100;

	sf::map<char, int> mp_str_copy(mp_str);

	try
	{
		mp_str.at('F') = 200;
	}
	catch (const std::exception& ex)
	{
		std::cout << ex.what() << std::endl;
	}

	std::cout << "first" << std::endl;
	std::cout << "size: " << mp_str.size() << std::endl;
	mp_str.print();

	std::cout << "second" << std::endl;
	std::cout << "size: " << mp_str_copy.size() << std::endl;
	mp_str_copy.print();*/
}

TEST(map_tests, Exceptions_1)
{
	sf::map<char, int> mp_str;

	//EXCEPT
}

TEST(map_tests, InsertAndSize)
{
	sf::map<int, int> m;
	EXPECT_TRUE(m.insert({1, 10}));
	EXPECT_TRUE(m.insert({2, 20}));
	EXPECT_TRUE(m.insert({3, 30}));
	EXPECT_EQ(m.size(), 3u);
	EXPECT_EQ(m[1], 10);
	EXPECT_EQ(m[2], 20);
	EXPECT_EQ(m[3], 30);
}

TEST(map_tests, InsertDuplicateReturnsFalse)
{
	sf::map<int, int> m;
	EXPECT_TRUE(m.insert({5, 50}));
	EXPECT_FALSE(m.insert({5, 500}));
	EXPECT_EQ(m.size(), 1u);
	EXPECT_EQ(m[5], 50);
}

TEST(map_tests, OperatorBracketInsertsDefault)
{
	sf::map<char, int> m;
	EXPECT_EQ(m.size(), 0u);
	int &v = m['a'];
	EXPECT_EQ(v, 0);
	EXPECT_EQ(m.size(), 1u);
	v = 7;
	EXPECT_EQ(m['a'], 7);
}

TEST(map_tests, AtThrowsOnMissing)
{
	sf::map<int, int> m;
	m.insert({10, 100});
	EXPECT_NO_THROW(m.at(10));
	EXPECT_THROW(m.at(11), std::out_of_range);
}

TEST(map_tests, EraseExistingAndNonExisting)
{
	sf::map<int, int> m;
	m.insert({1,1});
	m.insert({2,2});
	EXPECT_EQ(m.erase(2), 1u);
	EXPECT_EQ(m.erase(2), 0u);
	EXPECT_EQ(m.size(), 1u);
}

TEST(map_tests, ClearAndEmpty)
{
	sf::map<int, int> m;
	for (int i = 0; i < 5; ++i) m.insert({i, i*2});
	EXPECT_EQ(m.size(), 5u);
	m.clear();
	EXPECT_TRUE(m.empty());
	EXPECT_EQ(m.size(), 0u);
}

TEST(map_tests, CopyConstructorIndependence)
{
	sf::map<int, int> a;
	a[1] = 1;
	a[2] = 2;
	sf::map<int, int> b(a);
	EXPECT_EQ(b.size(), 2u);
	a[1] = 10;
	EXPECT_EQ(b[1], 1);
	EXPECT_EQ(a[1], 10);
}

TEST(map_tests, MoveConstructorTransfers)
{
	sf::map<int, int> a;
	a[3] = 3;
	a[4] = 4;
	sf::map<int, int> b(std::move(a));
	EXPECT_EQ(b.size(), 2u);
	EXPECT_TRUE(a.empty());
	EXPECT_EQ(b[3], 3);
}

TEST(map_tests, AtRvalueOverloadWorks)
{
	sf::map<char, int> m;
	m.insert({'K', 11});
	EXPECT_EQ(m.at('K'), 11);
	// call rvalue overload
	EXPECT_EQ(m.at(static_cast<char>('K')), 11);
}

TEST(map_tests, BulkInsertAndErase)
{
	sf::map<int, int> m;
	const int N = 50;
	for (int i = 0; i < N; ++i) m.insert({i, i*3});
	EXPECT_EQ(m.size(), (size_t)N);
	for (int i = 0; i < N; ++i) EXPECT_EQ(m.erase(i), 1u);
	EXPECT_EQ(m.size(), 0u);
}

TEST(hash_map_tests, InsertAndAccess)
{
	sf::hash_map<int, int> hm;

	hm[1] = 10;
	hm[2] = 20;

	EXPECT_EQ(hm.size(), 2);
	EXPECT_EQ(hm[1], 10);
	EXPECT_EQ(hm[2], 20);

	hm[1] = 15;
	EXPECT_EQ(hm[1], 15);

	EXPECT_EQ(hm.erase(2), 1u);
	EXPECT_EQ(hm.size(), 1);
}

TEST(hash_map_tests, CopyAndAssign)
{
	sf::hash_map<int, int> a;
	a[1] = 1;
	a[2] = 2;

	sf::hash_map<int, int> b(a);
	EXPECT_EQ(b.size(), 2);
	EXPECT_EQ(b[1], 1);

	sf::hash_map<int, int> c;
	c = b;
	EXPECT_EQ(c.size(), 2);
	EXPECT_EQ(c[2], 2);
}

TEST(hash_map_tests, EraseNonExisting)
{
	sf::hash_map<int, int> hm;
	hm[1] = 10;
	EXPECT_EQ(hm.erase(2), 0u);
	EXPECT_EQ(hm.size(), 1);
}

TEST(hash_map_tests, OperatorBracketInsertsDefault)
{
	sf::hash_map<int, int> hm;
	EXPECT_EQ(hm.size(), 0);
	int &v = hm[5];
	EXPECT_EQ(v, 0);
	EXPECT_EQ(hm.size(), 1);
	v = 42;
	EXPECT_EQ(hm[5], 42);
}

TEST(hash_map_tests, AtThrowsOnMissing)
{
	sf::hash_map<int, int> hm;
	hm[1] = 7;
	EXPECT_NO_THROW(hm.at(1));
	EXPECT_THROW(hm.at(2), std::out_of_range);
}

TEST(hash_map_tests, ClearResetsTable)
{
	sf::hash_map<int, int> hm;
	for (int i = 0; i < 10; ++i) hm[i] = i * 2;
	EXPECT_EQ(hm.size(), 10u);
	hm.clear();
	EXPECT_EQ(hm.size(), 0u);
	EXPECT_EQ(hm.capacity(), 16u);

	hm[3] = 11;
	EXPECT_EQ(hm.size(), 1u);
}

struct BadHasher
{
	size_t operator()(const int&) const noexcept { return 0; }
};

TEST(hash_map_tests, CollisionHandling)
{
	sf::hash_map<int, int, BadHasher> hm;
	const int N = 20;
	for (int i = 0; i < N; ++i) hm[i] = i + 100;
	EXPECT_EQ(hm.size(), (size_t)N);
	for (int i = 0; i < N; ++i) EXPECT_EQ(hm[i], i + 100);

	EXPECT_EQ(hm.erase(5), 1u);
	EXPECT_EQ(hm.erase(1000), 0u);
	EXPECT_EQ(hm.size(), (size_t)(N - 1));
}

TEST(hash_map_tests, AssignExistingKeyDoesNotIncreaseSize)
{
	sf::hash_map<int, int> hm;
	hm[1] = 1;
	EXPECT_EQ(hm.size(), 1u);
	hm[1] = 2;
	EXPECT_EQ(hm.size(), 1u);
	EXPECT_EQ(hm[1], 2);
}

TEST(hash_map_tests, CopyIndependence)
{
	sf::hash_map<int, int> a;
	a[1] = 10;
	sf::hash_map<int, int> b(a);
	a[1] = 20;
	EXPECT_EQ(b[1], 10);
	EXPECT_EQ(a[1], 20);
}

TEST(hash_map_tests, BulkInsertAndErase)
{
	sf::hash_map<int, int> hm;
	const int N = 100;
	for (int i = 0; i < N; ++i) hm[i] = i;
	EXPECT_EQ(hm.size(), (size_t)N);
	for (int i = 0; i < N; ++i) EXPECT_EQ(hm.erase(i), 1u);
	EXPECT_EQ(hm.size(), 0u);
}

TEST(graph_tests, BFS)
{
	sf::graph gr;

	for (size_t i = 1; i <= 6; i++)
	{
		gr.addVertex(i);
	}

	gr.addEdge(1, 4, true);
	gr.addEdge(1, 3, true);
	gr.addEdge(3, 4, true);
	gr.addEdge(1, 5, true);
	gr.addEdge(3, 6, true);
	gr.addEdge(2, 6, true);
	gr.addEdge(2, 5, true);
	gr.addEdge(5, 6, true);

	std::vector<unsigned int> expect{ 1, 4, 3, 5, 6, 2 };
	EXPECT_TRUE(expect == gr.BFS(1));
}

