/*
CSCI 104: Homework 1 Problem 1

Use this file to test your split.cpp file.

Create linked lists and split them with your split() function.

You can compile this file like this:
g++ split.cpp test_split.cpp -o test_split
*/

#include "split.h"
#include <vector>
#include <limits>
#include <cstdlib>
#include <iostream>
#include <map>
#include <cstddef>
Node * makeList(std::vector<int> const & content);
bool parseIntArg(const char* s, int& out) {
    char* end = nullptr;
    long v = std::strtol(s, &end, 10);
    if (s[0] == '\0' || *end != '\0') return false;
    
    out = static_cast<int>(v);
    return true;
}
Node* makeList(int argc, char* argv[])
{
    std::vector<int> content;
    content.reserve(argc - 1);
    for (int i = 1; i < argc; ++i) {
        int x;
        if (!parseIntArg(argv[i], x)) {
            std::cerr << "Warning: skip non-integer arg \"" << argv[i] << "\"\n";
            continue;
        }
        content.push_back(x);
    }
    return makeList(content);
}
void deleteList(Node * list)
{
	Node * currElement = list;

	while(currElement != nullptr)
	{
		Node * nextElement = currElement->next;

		delete currElement;

		currElement = nextElement;
	}
}
void printList(const char* name, const Node* h)
{
    std::cout << name << ": [";
    bool first = true;
    for (auto p = h; p; p = p->next) {
        if (!first) std::cout << ", ";
        std::cout << p->value;
        first = false;
    }
    std::cout << "]\n";
}

int main(int argc, char* argv[])
{
  Node* list = nullptr;
	Node* odds = nullptr;
	Node* evens = nullptr;

   if (argc <= 1) {
        std::cout << "Usage:\n  " << argv[0] << " <int1> <int2> ...\n"
                  << "Example:\n  " << argv[0] << " 1 2 3 4 5 6\n";
        return 0;
    }
  list  = makeList(argc, argv);

  split(list, odds ,evens);
    printList("odds",  odds);
    printList("evens", evens);
   deleteList(odds);
  deleteList(evens);
}
Node * makeList(std::vector<int> const & content)
{
	Node * head = nullptr;
	
	if(!content.empty())
	{
		// create head
		head = new Node(content[0], nullptr);

		// create rest of list
		Node * currTail = head;
		std::vector<int>::const_iterator nextValIter(content.cbegin());
		++nextValIter;

		for(; nextValIter != content.cend(); ++nextValIter)
		{
			Node * newNode = new Node(*nextValIter, nullptr);
			currTail->next = newNode;

			currTail = newNode;
		}
	}

	return head;

}

