#pragma once
#include <iostream>
using std::cout;
using std::endl;

template<typename T>
class Node {
public:

	T info;
	Node* next;

	Node(T value) { 
		info = value; 
		next = nullptr;
	}
	void showNode()const {
		cout << "Info: " << info << endl;
		cout << "\t Next: " << next << endl;
	}
};

template <typename U>
class MyList {
	Node<U>* head;
	Node<U>* tail;
public:
	MyList() {
		head = tail = nullptr;
	}
	~MyList(){}

	void pushback(U value) {
		Node<U>* new_element = new Node<U>(value);
		if (head == nullptr || tail == nullptr) {
			tail = head = new_element;
		}
		else {
			tail->next = new_element;
			tail = new_element;
		}
	}
	
	void showMyList()const {
		Node<U>* p = head;
		while (p != nullptr) {
			p->showNode();
			p = p->next;
		}
	}
};


