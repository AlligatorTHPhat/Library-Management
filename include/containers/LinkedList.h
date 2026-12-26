#pragma once

#include "containers/Node.h"

/***************************************************
* @ Description Class LinkedList
*
* @ Gom cac thong tin ve mot cuon sach :
* + _pHead : NODE dau tien cua Linked List (Kieu du lieu NODE)
* + _pTail : NODE cuoi cung cua Linked List (Kieu du lieu NODE)
***************************************************/
template <class DataType>
class LinkedList
{
public:
	Node<DataType>* _pHead;
	Node<DataType>* _pTail;
	int _iSize;
public:
	LinkedList();
	~LinkedList();
	void addTail(DataType data);
	Node<DataType>* search(DataType data);
	void display();
	void remove(DataType data);
};

/***************************************************
* @ Description Ham khoi tao NODE rong
*
* @ return LinkedList
***************************************************/
template <class DataType>
LinkedList<DataType>::LinkedList()
{
	_pHead = NULL;
	_pTail = NULL;
	_iSize = 0;
}

/***************************************************
* @ Description Ham them Node cuoi vao tail
*
* @ return None
***************************************************/
template <class DataType>
void LinkedList<DataType>::addTail(DataType data)
{
	Node<DataType>* pAdd = new Node<DataType>(data);
	if (_pHead == NULL)
	{
		_pHead = _pTail = pAdd;
	}
	else
	{
		_pTail->_pNext = pAdd;
		_pTail = pAdd;
	}
	_iSize++;
}

/***************************************************
* @ Description Bieu dien gia tri cua Linked List
*
* @ return None
***************************************************/
template <class DataType>
void LinkedList<DataType>::display()
{
	Node<DataType>* pWalker = _pHead;
	while (pWalker != NULL) {
		pWalker->display();
		pWalker = pWalker->_pNext;
	}
}

/***************************************************
* @ Description Tim kiem Node co gia tri cho truoc
*
* @ return Node
***************************************************/
template <class DataType>
Node<DataType>* LinkedList<DataType>::search(DataType data)
{
	Node<DataType>* p = _pHead;
	while ((p != NULL) && (p->_data.getID() != data.getID()))
	{
		p = p->_pNext;
	}
	return p;
}

/***************************************************
* @ Description Xoa Node co gia tri cho truoc
*
* @ return None
***************************************************/
template <class DataType>
void LinkedList<DataType>::remove(DataType data)
{
	Node<DataType>* pWalker = _pHead, * pTemp = NULL;
	if (pWalker->_data.getID() == _pHead->_data.getID())
	{
		pTemp = _pHead->_pNext;
		_pHead = pTemp;
		delete pWalker;
		return;
	}
	while ((pWalker != NULL) && (pWalker->_data.getID() != data.getID()))
	{
		pTemp = pWalker; pWalker = pWalker->_pNext;
	}
	if (pWalker == NULL) return;
	if (pTemp != NULL)
	{
		if (pWalker == _pTail)
		{
			_pTail = pTemp;
			_pTail->_pNext = NULL;
		}
		pTemp->_pNext = pWalker->_pNext;
		delete pWalker;
		_iSize--;
	}
}

/***************************************************
* @ Description Xoa LinkedList
*
* @ return None
***************************************************/
template <class DataType>
LinkedList<DataType>::~LinkedList()
{
	Node<DataType>* pWalker = _pHead;
	while (pWalker != NULL)
	{
		Node<DataType>* pTemp = pWalker;
		pWalker = pWalker->_pNext;
		delete pTemp;
	}
	_pHead = _pTail = NULL;
	_iSize = 0;
}
