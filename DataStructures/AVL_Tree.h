#ifndef PATIENT_BST_H
#define PATIENT_BST_H

#include "My_Vector.h"
template <typename T>
class TreeNode
{
public:
	T data;
	int hight;
	TreeNode<T>* left;
	TreeNode<T>* right;
	TreeNode(const T& data)
	{
		this->data = data;
		hight = 1;
		left = nullptr;
		right = nullptr;
	}
};
template <typename T>
class AVL_Tree
{
private:
	TreeNode<T>* root;
	int size;
	int getHeiht(TreeNode<T>* node) const
	{
		return (node == nullptr) ? -1 : node->hight;
	}
	int maxVal(int a, int b) const
	{
		return (a >= b) ? a : b;
	}
	int getBalance(TreeNode<T>* node) const
	{
		return (node == nullptr) ? 0 : getHeiht(node->right) - getHeiht(node->left);
	}
	void updateHeight(TreeNode<T>* node)
	{
		if (node != nullptr)
		{
			node->hight = maxVal(getHeiht(node->left), getHeiht(node->right)) + 1;
		}
		
	}
	TreeNode<T>* rotateRight(TreeNode<T>* y)
	{
		TreeNode<T>* x = y->left;
		TreeNode<T>* T2 = x->right;

		x->right = y;
		y->left = T2;

		updateHeight(y);
		updateHeight(x);

		return x;
	}
	TreeNode<T>* rotateleft(TreeNode<T>* x)
	{
		TreeNode<T>* y = x->right;
		TreeNode<T>* T2 = y->left;

		y->left = x;
		x->right = T2;

		updateHeight(x);
		updateHeight(y);

		return y;
	}
	TreeNode<T>* balanceNode(TreeNode<T>* node)
	{
		updateHeight(node);
		int balance = getBalance(node);
		if (balance < -1 && getBalance(node->left) <= 0)
		{
			return rotateRight(node);
		}
		if (balance < -1 && getBalance(node->left) > 0)
		{
			node->left = rotateleft(node->left);
			return rotateRight(node);
		}
		if (balance > 1 && getBalance(node->right) >= 0)
		{
			return rotateleft(node);
		}
		if (balance > 1 && getBalance(node->right) < 0)
		{
			node->right = rotateRight(node->right);
			return rotateleft(node);
		}
		return node;
	}
	TreeNode<T>* insertRec(TreeNode<T>* node, T data)
	{
		if (node == nullptr)
		{
			size++;
			return createNewNode(data);
		}
		
		if (data < node->data)
		{
			node->left = insertRec(node->left, data);
		}
		else if (data > node->data)
		{
			node->right = insertRec(node->right, data);
		}
		else
		{
			return node;
		}
		return balanceNode(node);
	}
	TreeNode<T>* minValueNode(TreeNode<T>* node) const
	{
		TreeNode<T>* curr = node;
		while (curr && curr->left != nullptr)//curr->this is a protection because if someone does it a public function
		{
			curr = curr->left;
		}
		return curr;
	}
	TreeNode<T>* removeRec(TreeNode<T>* node, int id, bool& deleted)
	{
		if (node == nullptr)
		{
			return nullptr;
		}

		if (id < node->data.getId())
		{
			node->left = removeRec(node->left, id, deleted);
		}
		else if (id > node->data.getId())
		{
			node->right = removeRec(node->right, id, deleted);
		}
		else
		{
			size--;
			deleted = true;
			if (node->left == nullptr || node->right == nullptr)
			{
				TreeNode<T>* temp = (node->left != nullptr) ? node->left : node->right;
				delete node;
				return temp;
			}
			
			TreeNode<T>* temp = minValueNode(node->right);
			node->data = temp->data;
			bool dummy = false;
			node->right = removeRec(node->right, temp->data.getId(), dummy);
		}
		return balanceNode(node);
	}
	T* searchRec(TreeNode<T>* node, int id) const
	{
		if (node == nullptr)
		{
			return nullptr;
		}
		if (id < node->data.getId())
		{
			return searchRec(node->left, id);
		}
		else if (id > node->data.getId())
		{
			return searchRec(node->right, id);
		}
		return &(node->data);
	}
	void inOrderRec(TreeNode<T>* node, My_Vector<T>& vec) const 
	{
		if (node == nullptr) return;

		inOrderRec(node->left, vec);
		vec.push_back(node->data);
		inOrderRec(node->right, vec);
	}
	void clearRec(TreeNode<T>* node)
	{
		if (node == nullptr) return;
		clearRec(node->left);
		clearRec(node->right);
		delete node;
	}
public:
	AVL_Tree()
	{
		root = nullptr;
		size = 0;
	}
	TreeNode<T>* createNewNode(const T& d)
	{
		return new TreeNode<T>(d);
	}
	void clear()
	{
		clearRec(root);
		root = nullptr;
		size = 0;
	}
	void insert(const T& d)
	{
		root = insertRec(root, d);
	}
	bool remove(int id)
	{
		bool deleted = false;
		root = removeRec(root, id, deleted);
		return deleted;
	}
	T* search(int id) const
	{
		return searchRec(root, id);
	}
	void toVector(My_Vector<T>& vec) const
	{
		inOrderRec(root, vec);
	}
	bool isEmpty() const
	{
		return root == nullptr;
	}
	int getTreeHeight() const
	{
		return getHeiht(root);
	}
	~AVL_Tree()
	{
		clear();
	}


};


#endif
