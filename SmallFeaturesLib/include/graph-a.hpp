#pragma once

#include <vector>
#include <queue>
#include <stack>
#include <unordered_map>
#include <algorithm>
#include <functional>
#include <stdexcept>
#include <limits>
#include <type_traits>

namespace sf
{
	using vertex_type = unsigned int;

    //Realization for weighted graph
	template <typename Weight>
	class basic_graph
	{
	public:
		static_assert(!std::is_void_v<Weight>, "Use basic_graph<void> for unweighted graphs");
		static_assert(std::is_arithmetic_v<Weight>, "Weight must be an arithmetic type");

		using edge_type = std::pair<vertex_type, Weight>;

		struct Vertex
		{
			std::vector<edge_type> edges;
		};

		std::unordered_map<vertex_type, Vertex> vertices;

	public:
		basic_graph(size_t /*size*/ = 0) {}

		size_t vertexCount() const noexcept { return vertices.size(); }

		void addVertex(vertex_type index)
		{
			vertices.try_emplace(index, Vertex());
		}

		void addEdge(vertex_type from, vertex_type to, Weight w, bool undirected = false)
		{
			if (!findVertex(from) || !findVertex(to))
			{
				throw std::out_of_range("Vertex is invalid");
			}

			vertices.at(from).edges.emplace_back(to, w);
			if (undirected)
			{
				vertices.at(to).edges.emplace_back(from, w);
			}
		}

		std::vector<vertex_type> BFS(vertex_type start_v) const
		{
			if (!findVertex(start_v))
			{
				throw std::out_of_range("Vertex is invalid");
			}

			std::vector<vertex_type> order;
			std::unordered_map<vertex_type, char> seen;
			std::queue<vertex_type> q;

			q.push(start_v);
			seen[start_v] = 1;

			while (!q.empty())
			{
				vertex_type v = q.front(); 
				q.pop();
				order.push_back(v);

				for (const auto &e : vertices.at(v).edges)
				{
					vertex_type nbr = e.first;
					if (!seen[nbr]) { seen[nbr] = 1; q.push(nbr); }
				}
			}
			return order;
		}

		std::vector<vertex_type> DFS(vertex_type start_v) const
		{
			if (!findVertex(start_v))
			{
				throw std::out_of_range("Vertex is invalid");
			}

			std::unordered_map<vertex_type, char> seen;
			std::vector<vertex_type> order;
			std::stack<vertex_type> st; st.push(start_v);

			while (!st.empty())
			{
				auto v = st.top(); st.pop();
				if (seen[v]) continue;
				seen[v] = 1; order.push_back(v);
				const auto &nbrs = vertices.at(v).edges;
				for (auto it = nbrs.rbegin(); it != nbrs.rend(); ++it)
				{
					vertex_type nbr = it->first;
					if (!seen[nbr]) st.push(nbr);
				}
			}
			return order;
		}

		bool findVertex(vertex_type vertex_id) const 
		{ 
			return vertices.find(vertex_id) != vertices.end(); 
		}

		Vertex& getVertexByIndex(vertex_type vertex_id)
		{
			return vertices.at(vertex_id);
		}

		const Vertex& getVertexByIndex(vertex_type vertex_id) const
		{
			return vertices.at(vertex_id);
		}

		const std::unordered_map<vertex_type, Vertex>& getRawGraph() const noexcept 
		{ 
			return vertices; 
		}
	};


	//Specialization for unweighted graph
	template <>
	class basic_graph<void>
	{
	private:
		using edge_type = vertex_type;

		struct Vertex 
		{ 
			std::vector<edge_type> edges; 
		};

		std::unordered_map<vertex_type, Vertex> vertices;

	public:
		basic_graph(size_t size = 0) : vertices(size) {}
		size_t vertexCount() const noexcept { return vertices.size(); }
		void addVertex(vertex_type index)
		{
			if (vertices.find(index) != vertices.end()) return;
			vertices[index] = Vertex();
		}

		void addEdge(vertex_type from, vertex_type to, bool isDirectional = false)
		{
			try
			{
				vertices.at(from).edges.push_back(to);
				if (isDirectional) vertices.at(to).edges.push_back(from);
			}
			catch (...) { throw std::out_of_range("Vertex is invalid"); }
		}

		std::vector<vertex_type> BFS(vertex_type start_v) noexcept(false)
		{
			if (!find(start_v)) throw std::out_of_range("Vertex is invalid");
			std::vector<vertex_type> order;
			std::unordered_map<vertex_type, char> seen;
			std::queue<vertex_type> queue;
			queue.push(start_v); seen[start_v] = 1;
			while (!queue.empty())
			{
				vertex_type vert = queue.front(); queue.pop();
				order.push_back(vert);
				for (auto el : vertices.at(vert).edges)
				{
					vertex_type nbr = el;
					if (!seen[nbr]) { seen[nbr] = 1; queue.push(nbr); }
				}
			}
			return order;
		}

		std::vector<vertex_type> DFS(vertex_type start_v) noexcept(false)
		{
			if (!find(start_v)) 
			{
				throw std::out_of_range("Vertex is invalid");
			}

			std::unordered_map<vertex_type, char> seen;
			std::vector<vertex_type> order;
			std::stack<vertex_type> st; st.push(start_v);

			while (!st.empty())
			{
				auto v = st.top();
				st.pop();

				if (seen[v]) 
				{
					continue;
				}

				seen[v] = 1;
				order.push_back(v);
				const auto &nbrs = vertices.at(v).edges;

				for (auto it = nbrs.rbegin(); it != nbrs.rend(); ++it)
				{
					vertex_type nbr = *it;
					if (!seen[nbr]) st.push(nbr);
				}
			}
			return order;
		}

		bool find(vertex_type vertex_id) const 
		{ 
			return vertices.find(vertex_id) != vertices.end(); 
		}

		const std::unordered_map<vertex_type, Vertex>& getRawGraph() const noexcept 
		{ 
			return vertices; 
		}
	};

	// non-templated alias for backward compatibility (unweighted graph)
	using graph = basic_graph<void>;
	template <typename Weight>
	using weighted_graph = basic_graph<Weight>;
	
    template <typename Weight, typename = std::enable_if_t<!std::is_void_v<Weight>>>
	inline std::unordered_map<vertex_type, std::common_type_t<Weight, unsigned long long>>
	Dijkstra(const basic_graph<Weight>& graph, const vertex_type src, const vertex_type dest)
	{
		using dist_t = std::common_type_t<Weight, unsigned long long>;

		if (!graph.findVertex(src) || !graph.findVertex(dest))
		{
			throw std::out_of_range("Vertex is invalid");
		}

		const auto& raw = graph.getRawGraph();
		std::unordered_map<vertex_type, dist_t> dist;
		dist.reserve(raw.size());

		constexpr dist_t inf = (std::numeric_limits<dist_t>::max)();

		for (const auto& kv : raw) 
		{
			dist[kv.first] = inf;
		}
		dist[src] = 0;

		using PQItem = std::pair<dist_t, vertex_type>;
		std::priority_queue<PQItem, std::vector<PQItem>, std::greater<PQItem>> pq;
		pq.emplace(0, src);

		while (!pq.empty())
		{
			auto [d, u] = pq.top(); 
			pq.pop();

			if (d != dist[u]) 
			{
				continue;
			}

			if (u == dest) 
			{
				break;
			}

			for (const auto &e : graph.getVertexByIndex(u).edges)
			{
				vertex_type v = e.first;
				dist_t w = static_cast<dist_t>(e.second);

				if (dist[u] != inf && dist[u] + w < dist[v])
				{
					dist[v] = dist[u] + w;
					pq.emplace(dist[v], v);
				}
			}
		}

		return dist;
	}

	void Kruskal()
	{

	}

	void Prim()
	{

	}

	void FloydWarshall()
	{

	}

	// Simple adjacency-list based graph with integer vertices [0..n-1]
	class TestGraph
	{
	public:
		using vertex_t = int;

		explicit TestGraph(size_t n = 0) : _adj(n) {}

		size_t vertexCount() const noexcept { return _adj.size(); }

		void addVertex()
		{
			_adj.emplace_back();
		}

		// add edge u->v; if undirected==true adds both directions
		void addEdge(vertex_t u, vertex_t v, bool undirected = false)
		{
			ensureVertex(u);
			ensureVertex(v);
			_adj[u].push_back(v);
			if (undirected)
				_adj[v].push_back(u);
		}

		const std::vector<std::vector<vertex_t>>& adj() const noexcept { return _adj; }

		// BFS from start; returns visited order
		std::vector<vertex_t> bfs(vertex_t start) const
		{
			if (!validVertex(start)) throw std::out_of_range("start vertex out of range");
			std::vector<char> seen(_adj.size());
			std::vector<vertex_t> order;
			std::queue<vertex_t> q;
			q.push(start);
			seen[start] = 1;

			while (!q.empty())
			{
				auto v = q.front(); q.pop();
				order.push_back(v);
				for (auto to : _adj[v])
				{
					if (!seen[to])
					{
						seen[to] = 1;
						q.push(to);
					}
				}
			}

			return order;
		}

		// DFS (iterative) from start; returns visited order
		std::vector<vertex_t> dfs(vertex_t start) const
		{
			if (!validVertex(start)) throw std::out_of_range("start vertex out of range");
			std::vector<char> seen(_adj.size());
			std::vector<vertex_t> order;
			std::stack<vertex_t> st;
			st.push(start);

			while (!st.empty())
			{
				auto v = st.top(); st.pop();
				if (seen[v]) continue;
				seen[v] = 1;
				order.push_back(v);
				// push neighbours in reverse to get natural order
				const auto &nbrs = _adj[v];
				for (auto it = nbrs.rbegin(); it != nbrs.rend(); ++it)
				{
					if (!seen[*it]) st.push(*it);
				}
			}

			return order;
		}

	private:
		std::vector<std::vector<vertex_t>> _adj;

		void ensureVertex(vertex_t v)
		{
			if (v < 0) throw std::out_of_range("negative vertex index");
			if ((size_t)v >= _adj.size()) _adj.resize((size_t)v + 1);
		}

		bool validVertex(vertex_t v) const noexcept
		{
			return v >= 0 && (size_t)v < _adj.size();
		}
	};
}
