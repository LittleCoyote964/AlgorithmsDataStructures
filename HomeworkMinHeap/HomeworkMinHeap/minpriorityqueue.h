#pragma once

#ifndef MINPRIORITYQUEUE_H
#define MINPRIORITYQUEUE_H

// NOTE: You may not include any other libraries!
#include <unordered_map>
#include <vector>
#include <utility> // Has pair and swap

using namespace std;

template <typename T>
class MinPriorityQueue
{
	// For the mandatory running times below:
	//
	// n is the number of elements in the MinPriorityQueue.
	//
	// Assume that the operations of unordered_map are O(1) time 
	// (they are average case, but not worst-case).

public:
	// Creates an empty MinPriorityQueue
	MinPriorityQueue()
	{
		//since  we are using vectors and unordered maps they are already empty when declared, but to make it clear:
		H.clear();
		I.clear();
	}

	// Returns the number of elements in the MinPriorityQueue.
	//
	// Must run in O(1) time.
	int size()
	{
		return H.size();
	}

	// Pushes a new value x with priority p
	// into the MinPriorityQueue.
	//
	// Must run in O(log(n)) time.		 
	void push(T x, int p)
	{
		H.push_back({ x, p });
		I[x] = H.size() - 1;
		bubble_up(H.size() - 1);
	}
	//O(log n) because you might have to bubble up the whole thing
	//adding helper function to the push function
	void bubble_up(int index)
	{
		while (index > 0)
		{ //while we are not at the root, we get the parent index
			int parent_index = (index - 1) / 2;
			if (H[parent_index].second <= H[index].second)//checks if the priority of the parent is less than or equal to the current index
			{
				break;
			}
			swap(H[parent_index], H[index]);
			I[H[parent_index].first] = parent_index;
			I[H[index].first] = index;
			index = parent_index;
		}
	}

	void bubble_down(int index)
	{
		int size = H.size();
		while (true)
		{
			int left = 2 * index + 1;
			int right = 2 * index + 2;
			int smallest = index;
			//checks if the priority of the left child is smaller than the current smallest
			if (left < size && H[left].second < H[smallest].second)
			{
				smallest = left;

			}

			if (right < size && H[right].second < H[smallest].second)
			{ 
				smallest = right;
			}
			//if neither child is smaller, we are done.
			if (smallest == index)
			{
				break;
			}
			//switching parent with the smallest child.
			swap(H[index], H[smallest]);
			I[H[index].first] = index;
			I[H[smallest].first] = smallest;

			index = smallest;
		}
	}
	// Returns the value at the front of the MinPriorityQueue.
	// Undefined behavior if the MinPriorityQueue is empty.
	// 
	// Must run in O(1) time.
	T front()
	{
		return H[0].first;
	}

	// Removes the value at the front of the MinPriorityQueue.
	// Undefined behavior if the MinPriorityQueue is empty.
	//
	// Must run in O(log(n)) time. 
	void pop()
	{
		if (H.empty())
		{
			return;
		}

		I.erase(H[0].first);
		if (H.size() == 1)
		{
			H.pop_back();
			return;
		}

		H[0] = H.back();
		I[H[0].first] = 0;
		H.pop_back();

		bubble_down(0);
	}

	// If x is in the MinPriorityQueue 
	// with current priority at least new_p,  
	// then changes the priority of x to new_p.
	// Undefined behavior otherwise.
	//
	// Must run in O(log(n)) time. 
	void decrease_key(T x, int new_p)
	{
		int index = I[x];
		H[index].second = new_p;
		bubble_up(index);
	}

private:
	// You don't need any other instance variables,
	// but you can add some if you want to.
	vector< pair<T, int> > H; // The heap.
	unordered_map<T, int> I;  // Maps values to their indices in H.
};

#endif 

