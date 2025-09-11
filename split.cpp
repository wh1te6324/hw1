/*
CSCI 104: Homework 1 Problem 1

Write a recursive function to split a sorted singly-linked
list into two sorted linked lists, where one has the even 
numbers and the other contains the odd numbers. Students 
will receive no credit for non-recursive solutions. 
To test your program write a separate .cpp file and #include
split.h.  **Do NOT add main() to this file**.  When you submit
the function below should be the only one in this file.
*/

#include "split.h"

/* Add a prototype for a helper function here if you need */
void RecuriveSort(Node* start,Node*& odds, Node*& evens);
Node* FindEnd(Node* in);
void AddOdd(Node*& odds,Node* Added);
void AddEven(Node*& evens,Node* Added);

void split(Node*& in, Node*& odds, Node*& evens)
{
  /* Add code here */
// WRITE YOUR CODE HERE
  odds = nullptr;
  evens = nullptr;

  RecuriveSort(in,odds,evens);
  in=nullptr;



}

/* If you needed a helper function, write it here */
void RecuriveSort(Node* start,Node*& odds, Node*& evens){
  if(start==nullptr) return;


  Node* nxt = start->next;
  start->next = nullptr;

  if(start->value%2==0){
    AddEven(evens,start);
  }
  else{
    AddOdd(odds,start);
  }
  RecuriveSort(nxt,odds,evens);


}

Node* FindEnd(Node* in){
if (in == nullptr) return nullptr;
if(in->next!=nullptr){
  return FindEnd(in->next);
}
else{
  return in;
}
}



void AddOdd(Node*& odds,Node* Added){
if(odds==nullptr){
    odds=Added;
  }
else{
    Node* end= FindEnd(odds);
    end->next = Added;
    
  }
}



void AddEven(Node*& evens,Node* Added){
if(evens==nullptr){
    evens=Added;
  }
else{
    Node* end= FindEnd(evens);
    end->next = Added;
  }
  
}