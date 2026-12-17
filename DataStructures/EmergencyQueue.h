#ifndef EMERGENCY_QUEUE_H
#define EMERGENCY_QUEUE_H

#include "My_Vector.h"

template <typename T>
class nodeQueue
{
public:
	T data;
	nodeQueue<T>* next;
	nodeQueue(T d) :data(d), next(nullptr)
	{}
};

template <typename T>
class EmergencyQueue
{
private:
	nodeQueue<T>* frontNode;
	int size;
public:
	EmergencyQueue() :frontNode(nullptr), size(0)
	{}
	int getSize() const
	{
		return size;
	}
	bool isEmpty() const
	{
		return frontNode == nullptr;
	}
	void enqueue(T item)
	{
		nodeQueue<T>* newnode = new nodeQueue<T>(item);

		if (frontNode == nullptr || item.getSeverityLevel() > frontNode->data.getSeverityLevel())
		{
			newnode->next = frontNode;
			frontNode = newnode;
		}
		else
		{
			nodeQueue<T>* curr = frontNode;
			while (curr->next != nullptr && curr->next->data.getSeverityLevel() >= item.getSeverityLevel())
			{
				curr = curr->next;
			}
			newnode->next = curr->next;
			curr->next = newnode;
		}
		size++;
	}
	bool dequeue(T& servedItem)
	{
		if (isEmpty()) return false;

		nodeQueue<T>* temp = frontNode;
		servedItem = frontNode->data;
		frontNode = frontNode->next;
		delete temp;
		size--;
		return true;
	}
	T* peek() const
	{
		if (isEmpty())
			return nullptr;
		return &(frontNode->data);
	}
	void toVector(My_Vector<T>& vec) const
	{
		nodeQueue<T>* curr = frontNode;
		while (curr != nullptr)
		{
			vec.push_back(curr->data);
			curr = curr->next;
		}
	}
	void clear()
	{
		while (frontNode != nullptr)
		{
			nodeQueue<T>* temp = frontNode;
			frontNode = frontNode->next;
			delete temp;
		}
		size = 0;
	}
	~EmergencyQueue()
	{
		clear();
	}
};


#endif
