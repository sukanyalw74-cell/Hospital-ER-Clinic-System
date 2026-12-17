#ifndef WARD_LINKEDLIST_H
#define WARD_LINKEDLIST_H

template <typename T>

class Node
{
public:
	T data;
	Node<T>* next;
	Node(T d): data(d), next(nullptr)
	{}
};
template <typename T>

class WardLinkedList
{
private:
	Node<T>* head;
	Node<T>* tail;
	int size;
public:
	WardLinkedList()
	{
		head = nullptr;
		tail = nullptr;
		size = 0;
	}
	int getsize() const
	{
		return size;
	}
	bool isEmpty() const
	{
		return head == nullptr;
	}
	void insertAtEnd(const T& d)
	{
		Node<T>* newnode = new Node<T>(d);
		if (isEmpty())
		{
			tail = head = newnode;
		}
		else
		{
			tail->next = newnode;
			tail = newnode;
		}
		size++;
	}
	bool dischargePatient(int id)
	{
		if (isEmpty())
		{
			return false;
		}
		else if (head->data.getId() == id)
		{
			Node<T>* temp = head;
			head = head->next;
			delete temp;
			size--;
			if (head == nullptr)
			{
				tail = nullptr;
			}
			return true;
		}
		else 
		{
			Node<T>* curr = head;
			Node<T>* prev = nullptr;
			while (curr->data.getId() != id)
			{
				prev = curr;
				curr = curr->next;
				if (curr == nullptr) {
					return false;
				}
			}
			if (curr->next == nullptr)
			{
				tail = prev;
			}
			prev->next = curr->next;
			delete curr;
			size--;
			return true;
		}
	}
	T* findPatient(int id) const
	{	
		Node<T>* curr = head;
		while (curr != nullptr)
		{
			if (curr->data.getId() == id)
			{
				return &(curr->data);
			}
			curr = curr->next;
		}
		return nullptr;
	}
	void toVector(My_Vector<T>& vec) const
	{
		if (isEmpty())
		{
			return;
		}
		Node<T>* curr = head;
		while (curr != nullptr)
		{
			vec.push_back(curr->data);
			curr = curr->next;
		}
	}
	void clear()
	{
		//Node<T>* curr = head;
		while (head != nullptr)
		{
			Node<T>* temp = head;
			head = head->next;
			delete temp;
		}
		head = tail = nullptr;
		size = 0;
	}
	~WardLinkedList()
	{
		clear();
	}
};

#endif
