#include <iostream>
#include <Windows.h>

//#include "scoped_ptr.hpp"
//#include "priority_queue.hpp"
//#include "map.hpp"
#include "graph-a.hpp"

//#define QUEUE
//#define MAP
//#define HASH_MAP
int main()
{
	setlocale(LC_ALL, "RU");
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	sf::weighted_graph<unsigned int> gr;

	for (size_t i = 1; i <= 6; i++)
	{
		gr.addVertex(i);
	}

	gr.addEdge(1, 4, 3, true);
	gr.addEdge(1, 3, 1, true);
	gr.addEdge(3, 4, 1, true);
	gr.addEdge(1, 5, 9, true);
	gr.addEdge(3, 6, 7, true);
	gr.addEdge(2, 6, 6, true);
	gr.addEdge(2, 5, 11, true);
	gr.addEdge(5, 6, 4, true);
	auto res = sf::Dijkstra(gr, 1, 6);

	for (const auto& el : res)
	{
		std::cout << el.first << ": " << el.second << std::endl;
	}
	/*std::vector<unsigned int> expect{ 1, 4, 3, 5, 6, 2 };
	std::vector<unsigned int> result = gr.BFS(1);
	for (const auto& el : result)
	{
		std::cout << el << ' ';
	}*/

	return 0;
}