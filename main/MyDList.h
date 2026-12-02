#pragma once
#include <iostream>
using std::cout;
using std::endl;

template <typename T>
class DNode {
public:
	T info;
	DNode* next;
	DNode* prev;

	DNode(T value) {
		info = value;
		next = nullptr;
		prev = nullptr;
	}

	void showDNode() const {
		cout << "Info: " << info << endl;
		cout << "\t Previous: " << prev << endl;
		cout << "\t Next: " << next << endl;
	}
};

template <typename U>
class DList {
	DNode<U>* head;
	DNode<U>* tail;
public:
	DList() { head = nullptr; tail = nullptr; }

	DList(const DList&) = delete;
	DList& operator=(const DList&) = delete;

	~DList() {
		while (head != nullptr) {
			DNode<U>* temp = head;
			head = head->next;
			delete temp;
		}
		tail = nullptr;
	}

	void push_back(U value) {
		DNode<U>* new_element = new DNode<U>(value);
		if (head == nullptr || tail == nullptr) {
			head = tail = new_element;
		}
		else {
			tail->next = new_element;
			new_element->prev = tail;
			tail = new_element;
		}
	}

	void show() const {
		DNode<U>* p = head;
		while (p != nullptr) {
			cout << p->info << " ";
			p = p->next;
		}
		cout << endl;
	}

	void show_reverse() const {
		DNode<U>* p = tail;
		while (p != nullptr) {
			cout << p->info << " ";
			p = p->prev;
		}
		cout << endl;
	}

	DNode<U>* search(U value) const {
		DNode<U>* p = head;
		while (p != nullptr) {
			if (p->info == value) {
				return p;
			}
			p = p->next;
		}
		return nullptr;
	}

	void push_front(U value) {
		DNode<U>* new_element = new DNode<U>(value);  
		if (head == nullptr) {
			head = tail = new_element;     
		}
		else {
			new_element->next = head;      
			head->prev = new_element;      
			head = new_element;             
		}
	}
	void insertBefore(U before, U value) {
		DNode<U>* current = search(before);
		if (current == nullptr) {
			cout << "Element " << before << " not found" << endl;
			return;
		}
		DNode<U>* new_element = new DNode<U>(value);
		new_element->next = current;
		new_element->prev = current->prev;
		if (current->prev != nullptr) {
			current->prev->next = new_element;
		}
		else {
			head = new_element;
		}
		current->prev = new_element;

	}
	void insertAfter(U after, U value) {
		DNode<U>* current = search(after);
		if (current == nullptr) {
			cout << "Element " << after << " not found" << endl;
			return;
		}
		DNode<U>* new_element = new DNode<U>(value);
		new_element->prev = current;          
		new_element->next = current->next;    

		if (current->next != nullptr) {
			current->next->prev = new_element;  
		}
		else {
			tail = new_element;                 
		}
		current->next = new_element;

	}
	void erase(U value) {
		DNode<U>* current = search(value);
		if (current == nullptr) {
			cout << "Element " << value << " not found" << endl;
			return;
		}
		if (current->prev != nullptr) {
			current->prev->next = current->next;
		}
		else {
			head = current->next;
		}
		if (current->next != nullptr) {
			current->next->prev = current->prev;
		}
		else {
			tail = current->prev;
		}
		delete current;
	}
	// для такси 
	DNode<U>* getHead() const { return head; }
};