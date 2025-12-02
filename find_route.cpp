// CSE-5120: Shortest Path Finder 
// Finds the shortest route between two cities given a graph of cities and distances

#include <iostream>
#include <fstream>
#include <string>
#include <queue>
#include <unordered_map>
#include <vector>
#include <limits>
#include <algorithm>
using namespace std;

// Node structure for priority queue - represents a city with its cost and parent
struct node {
    string city;
    double cost;      // Total cost from origin to this city
    string parent;    // Previous city in the path
    bool operator>(const node& other) const {
        return cost > other.cost;  
	}
};
int main(int argc, char* argv[])
{
	// Validate command line arguments
	if (argc != 4) {
		cout << "Usage: find_route input_filename origin_city destination_city\n";
		cout << "Example: find_route input1.txt Munich Berlin\n";
		return 1;
	}

	// Parse command line arguments
	string filename = argv[1];
	string origin = argv[2];
	string dest = argv[3];

	// Graph representation: city -> vector of (neighbor_city, distance) pairs
	unordered_map<string, vector<pair<string, double>>> graph;
	ifstream file(filename);
    if (!file) {
		cout << "Unable to open file " << filename << "\n";
        return 1;
    }
    
    string a, b;
    double d;

    // Read graph from input file
    while (file >> a) {
        if (a == "END") {  // Stop reading at END marker
			string start_city, end_city;
			file >> start_city >> end_city;
            break;
    }
        file >> b >> d;
        // Add edges in both directions (undirected graph)
        graph[a].push_back({ b, d });
        graph[b].push_back({ a, d });
    }

    // Handle case where origin and destination are the same
    if (origin == dest) {
        cout << "\ndistance: 0km\n\nroute:\n\n ";
		cout << origin << " to " << dest << ", 0km\n";
        return 0;
    }

	// Initialize algorithm
	priority_queue<node, vector<node>, greater<node>> pq;  // Min-heap priority queue
	unordered_map<string, double> bestCost;   // Shortest known cost to each city
	unordered_map<string, string> parents;    // Track path by storing parent cities

    pq.push({ origin, 0.0, "" });
    bestCost[origin] = 0.0;

    bool found = false;

 
    while (!pq.empty()) {
		node cur = pq.top();
        pq.pop();
        
        // If destination reached, algorithm is complete
        if (cur.city == dest) {
            found = true;
            break;
        }
        
        // Explore all neighbors of current city
        for (auto& neighbor : graph[cur.city]) {
            string nextCity = neighbor.first;
            double step = neighbor.second;
            double newCost = cur.cost + step;
            
            // Update if this is a shorter path
            if (bestCost.find(nextCity) == bestCost.end() || newCost < bestCost[nextCity]) {
                bestCost[nextCity] = newCost;
                parents[nextCity] = cur.city;
                pq.push({ nextCity, newCost, cur.city });
            }
		}
    }

    // Check if a route was found
    if (!found) {
        cout << "No route found from " << origin << " to " << dest << ".\n";
        return 0;
	}

	// Reconstruct and display the shortest path
    vector<string> path;
    string step = dest;
   
    while (step != "") {
        path.push_back(step);
        step = parents[step];
    }
    reverse(path.begin(), path.end());
    
    // Output results
    cout << "\ndistance: " << bestCost[dest] << "km\n\nroute:\n\n ";
    
    // Print each segment of the route
    for (size_t i = 0; i < path.size() - 1; ++i) {
        string from = path[i];
        string to = path[i + 1];
        double segmentCost = 0.0;
        
        // Find the distance for this segment
        for (auto& neighbor : graph[from]) {
            if (neighbor.first == to) {
                segmentCost = neighbor.second;
                break;
            }
        }
        cout << from << " to " << to << ", " << segmentCost << "km\n";
    }
	return 0;

}


