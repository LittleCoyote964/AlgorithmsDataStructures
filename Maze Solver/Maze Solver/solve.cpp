/*Maze consists of several lines of the same length each terminated by the 'n' newline character
Besides these new line characters all characters are either '#' hash or space ' '
The hash denotes a wall while the space denotes an empty location
Exactly two locations on the boundary of the maze are spaces. 
All other locations are hashes. The two spaces are the exits.*/

#include "solve.h"
#include "vertex.h"
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <queue>
using namespace std;


unordered_map<Vertex*, Vertex*> BFS(Vertex* start, Vertex* goal);

string solve(string maze)
{	//first step:
	//adding this grid to make it easier to access rows and columns.
	//Each element of the vector grid is a string that represents a row of the maze.
	vector <string> grid; 
	string line = "";

	for (char block : maze)
	{
		if (block == '\n')
		{
			grid.push_back(line);
			line.clear();
		}
		else
		{
			line += block;
		}
	}
// did not have this check for the last line if no new line at end of maze
	if (!line.empty())
	{
		grid.push_back(line);
	}
	int rows = grid.size();
	int columns = grid[0].size();

	//Step 2 is to create a vertex objects for each empty location.
	vector<vector<Vertex* >> vertices(rows, vector<Vertex*>(columns, nullptr));

	for (int r = 0; r < rows; r++)
	{
		for (int c = 0; c < columns; c++)
		{
			if (grid[r][c] == ' ')
			{
				//create a vertex object for this location
				vertices[r][c] = new Vertex(r, c);
			}
		}
	}

	//step 3 is to connect each Vertex to its neighboring open spaces.
	int dr[4] = { -1, 1, 0, 0 };//row direction offset
	int dc[4] = { 0, 0, -1, 1 };//column direction offset

	for (int r = 0; r < rows; r++)
	{
		for (int c = 0; c < columns; c++)
		{
			if (!vertices[r][c]) continue;

			for (int k = 0; k < 4; k++)
			{
				int nr = r + dr[k];
				int nc = c + dc[k];

				if (nr >= 0 && nr < rows && nc >= 0 && nc < columns && vertices[nr][nc])
				{
					vertices[r][c]->neighs.push_back(vertices[nr][nc]);
				}
			}
		}
	}

	//next step is to find the two exit vertices.

	pair<int, int> salida1 = { -1, -1 }, salida2 = { -1, -1 };
	for (int r = 0; r < rows; r++)
	{
		for (int c = 0; c < columns; c++)
		{
			if (grid[r][c] == ' ')
			{
				if (r == 0 || r == rows - 1 || c == 0 || c == columns - 1)
				{
					if (salida1.first == -1)
					{
						salida1 = { r,c };
					}
					else
					{
						salida2 = { r,c };
					}
				}
			}
		}
	}

	if (salida1.first > salida2.first || (salida1.first == salida2.first && salida1.second > salida2.second))
	{
		swap(salida1, salida2);
	}

	Vertex* start = vertices[salida1.first][salida1.second];
	Vertex* endGoal = vertices[salida2.first][salida2.second];

	unordered_map<Vertex*, Vertex*> parent = BFS(start, endGoal);
	if (parent.find(endGoal) == parent.end())
	{
		return maze;
	}
	
	for (Vertex* current = endGoal; current != nullptr; current = parent[current])
	{
		grid[current->row][current->col] = 'o';
	}

	string solvedMaze;
	for (int r = 0; r < rows; r++)
	{
		solvedMaze += grid[r];
		//if (r != rows - 1) <-- this was my issue all along. 
		solvedMaze += '\n';
	}


	for (int r = 0; r < rows; r++)
	{
		for (int c = 0; c < columns; c++)
		{
			delete vertices[r][c];
		}
	}

	return solvedMaze;

}

unordered_map<Vertex*, Vertex*> BFS(Vertex* start, Vertex* goal)
{
	queue<Vertex*> q;
	unordered_map<Vertex*, Vertex*> parent;

	parent[start] = nullptr;
	q.push(start);

	while (!q.empty())
	{
		Vertex* current = q.front();
		q.pop();

		if (current == goal)
		{
			break;
		}

		for (Vertex* v : current->neighs)
		{
			if (parent.find(v) == parent.end())
			{
				parent[v] = current;
				q.push(v);
			}
		}
	}

	return parent;
}