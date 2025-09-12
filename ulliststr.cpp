#include <cstddef>
#include <stdexcept>
#include "ulliststr.h"

ULListStr::ULListStr()
{
  head_ = NULL;
  tail_ = NULL;
  size_ = 0;
}

ULListStr::~ULListStr()
{
  clear();
}

bool ULListStr::empty() const
{
  return size_ == 0;
}

size_t ULListStr::size() const
{
  return size_;
}

// WRITE YOUR CODE HERE

void ULListStr::set(size_t loc, const std::string& val)
{
  std::string* ptr = getValAtLoc(loc);
  if(ptr == NULL){
    throw std::invalid_argument("Bad location");
  }
  *ptr = val;
}

std::string& ULListStr::get(size_t loc)
{
  std::string* ptr = getValAtLoc(loc);
  if(ptr == NULL){
    throw std::invalid_argument("Bad location");
  }
  return *ptr;
}

std::string const & ULListStr::get(size_t loc) const
{
  std::string* ptr = getValAtLoc(loc);
  if(ptr == NULL){
    throw std::invalid_argument("Bad location");
  }
  return *ptr;
}

void ULListStr::clear()
{
  while(head_ != NULL){
    Item *temp = head_->next;
    delete head_;
    head_ = temp;
  }
  tail_ = NULL;
  size_ = 0;
}

void ULListStr::push_back(const std::string& val){
  if (tail_ == nullptr) {
    tail_ = new Item();
    head_ = tail_;
  }
  if (tail_->last == ARRSIZE) {
    
    Item* n = new Item();
    n->prev = tail_;
    tail_->next = n;
    tail_ = n;
  }
  tail_->val[tail_->last++] = val;
  ++size_;

}

void ULListStr::pop_back(){
  if (tail_ == nullptr) return;

  --tail_->last;
  --size_;
  
  if (tail_->first == tail_->last) {
    Item* dead = tail_;
    tail_ = tail_->prev;
    if (tail_) tail_->next = nullptr;
    else head_ = nullptr;                   
    delete dead;

}
}
void ULListStr::pop_front() {
  if (head_ == nullptr) return;  

  head_->first++;  
  size_--;

  
  if (head_->first == head_->last) {
    Item* temp = head_;
    head_ = head_->next;
    if (head_ != nullptr) {
      head_->prev = nullptr;
    } else {
      tail_ = nullptr; 
    }
    delete temp;
  }
}
void ULListStr::push_front(const std::string& val) {
  if (head_ == nullptr) {
   
    head_ = new Item();
    tail_ = head_;
    head_->first = ARRSIZE - 1;   
    head_->last = ARRSIZE;
    head_->val[head_->first] = val;
  } 
  else if (head_->first > 0) {
    
    head_->first--;
    head_->val[head_->first] = val;
  } 
  else {
    
    Item* newHead = new Item();
    newHead->first = ARRSIZE - 1;
    newHead->last = ARRSIZE;
    newHead->val[newHead->first] = val;
    
    
    newHead->next = head_;
    head_->prev = newHead;
    head_ = newHead;
  }
  size_++;
}
std::string const & ULListStr::front() const {
  if (head_ == nullptr) {
    return NULL;
  }
  return head_->val[head_->first];
}


std::string const & ULListStr::back() const {
  if (tail_ == nullptr) {
    return NULL;
  }
  return tail_->val[tail_->last - 1]; 
}
std::string* ULListStr::getValAtLoc(size_t loc) const {
  if (loc >= size_) return nullptr;

  Item* curr = head_;
  size_t count = 0;

  while (curr != nullptr) {
    size_t blockSize = curr->last - curr->first;
    if (loc < count + blockSize) {
      
      return &curr->val[curr->first + (loc - count)];
    }
    count += blockSize;
    curr = curr->next;
  }
  return nullptr; 
}
