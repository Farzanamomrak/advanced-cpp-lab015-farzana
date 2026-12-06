# Graph Theory Laboratory

## Objective

The objective of this lab was to understand how graphs work and how they can be implemented using an adjacency list. I implemented a weighted, directed graph and practiced important graph operations, including adding and removing vertices and edges, checking connections, and finding neighboring vertices. I also implemented BFS, DFS, path detection, and shortest path algorithms. This lab helped me understand how graphs represent relationships between different objects and how graph algorithms can be used to explore those relationships.

## Required Operations

- addVertex: Adds a new vertex to the graph while preventing duplicate vertices.
- addEdge: Creates a directed edge between two vertices and stores its weight. It also creates the vertices if they do not already exist.
- removeVertex: Removes a vertex and all incoming and outgoing edges connected to it.
- removeEdge: Removes a specific directed edge and its associated weight.
- containsVertex: Checks whether a vertex exists in the graph.
- containsEdge: Checks whether an edge exists between two vertices.
- neighbors: Returns the vertices directly connected to a given vertex.
- weight: Returns the weight associated with a specific edge.
- BFS (Breadth-First Search): Traverses the graph level by level using a queue.
- DFS (Depth-First Search): Explores one branch as deeply as possible using a stack.
- hasPath: Determines whether a path exists between two vertices using BFS.
- shortestPath: Uses Dijkstra's algorithm to find a path with the lowest total edge weight.

## Analysis Expectations

1. Adjacency List Representation and Its Benefits

An adjacency list represents a graph by storing each vertex along with a list of its neighboring vertices. In my implementation, I used an unordered map containing vectors to store the adjacency information. I also used a separate unordered map to store edge weights. One benefit of this representation is that it only stores existing connections instead of reserving space for every possible connection. This makes it memory-efficient, especially for sparse graphs.

2. Time Complexity of Graph Traversal Operations

Graph traversal operations depend on the number of vertices and edges. BFS and DFS both have a time complexity of O(V + E), where V represents the number of vertices and E represents the number of edges. This is because each reachable vertex is visited once, and its outgoing edges are examined during traversal.

3. Difference Between BFS and DFS

BFS and DFS are two different ways of exploring a graph. BFS visits neighboring vertices level by level and uses a queue to keep track of which vertex to visit next. DFS explores one branch as far as possible before returning to explore another branch. It uses a stack to manage the traversal. Both algorithms are useful, but they approach graph exploration differently.

4. Why Shortest Path Is More Complex Than Connectivity Testing

Connectivity testing only determines whether one vertex can reach another. A shortest-path algorithm must do more than check whether a connection exists. It must compare possible routes and determine which one has the lowest total cost. My implementation uses Dijkstra's algorithm to calculate the shortest weighted path, which requires tracking distances and updating them when a better route is found.

5. How Edge Weights Affect Shortest Path Calculations

Edge weights represent the cost or distance of traveling between two vertices. In an unweighted graph, each edge is treated equally, so BFS can find a path with the fewest edges. In a weighted graph, the path with fewer edges is not necessarily the cheapest path. Dijkstra's algorithm considers the total weight of each route to find the lowest-cost path. This implementation assumes nonnegative edge weights.

6. How Graph Algorithms Scale for Large Networks

Graph algorithms can handle large networks by efficiently exploring vertices and their connections. Using an adjacency list helps reduce memory usage when the graph has relatively few edges compared to the number of possible connections. BFS and DFS have linear complexity relative to the number of vertices and edges, making them useful for exploring large networks. However, shortest-path calculations can require additional processing and memory because they must track distances and compare routes.

## Big-O Focus

- Vertex insertion: O(1) average because it uses an unordered map.
- Vertex lookup: O(1) average because it ses hash map lookup. 
- Edge insertion: O(d) average because it checks the source vertex's neighbor vector before insertion.
- Edge removal : O(d) average because it searches the neighbor vector for the edge. 
- Vertex removal: O(V + E) because it removes the vertex and its connected edges.
- Adjacency list traversal:  O(d) because it visits the neighbors of one vertex.
- BFS: O(V + E) because it visits reachable vertices and edges.
- DFS:  O(V + E) because it explores reachable vertices and edges.
- Path detection: O(V + E) because it uses BFS to check connectivity.
- Shortest path: O((V + E) log V) because it uses Dijkstra's algorithm with a priority queue.

Space Complexity

The adjacency list representation requires O(V + E) space because it stores all vertices and their existing edges. The separate weight map also requires O(E) space, which does not change the overall complexity. BFS and DFS additionally use O(V) space for their visited sets and traversal structures.

## Short Writing Prompt

Adjacency lists are often preferred over adjacency matrices when working with sparse graphs because they use memory more efficiently. An adjacency matrix requires O(V²) space because it stores a possible connection between every pair of vertices, even when most of those connections do not exist. An adjacency list only stores the vertices and their actual connections, requiring O(V + E) space. This makes it a better choice for large graphs with relatively few edges.

A weighted graph is more realistic when connections have different costs or distances. For example, a road network can be represented as a weighted graph where intersections are vertices and roads are edges. Each road can have a different weight based on its distance. Finding the shortest route between two locations would require considering those weights instead of simply counting the number of roads. This shows why weighted graphs are useful for representing real-world situations.
