#pragma once

#include <cstddef>

/***************************************************
* @ Description Class NODE
*
* @ Gom cac thong tin ve mot cuon sach :
* + _data : Chua data cua mot NODE
* + _pNext : Con tro chi toi Node tiep theo
***************************************************/
template <class DataType>
class Node
{
public:
	DataType _data;
	Node* _pNext;
public:
	Node(DataType data);
	void display();
};

/***************************************************
* @ Description Ham khoi tao gia tri cho con tro
*
* @ return NODE
* @ para data
***************************************************/
template <class DataType>
Node<DataType>::Node(DataType data)
{
	_data = data;
	_pNext = NULL;
}

/***************************************************
* @ Description Ham bieu dien gia tri cua con tro
*
* @ return None
***************************************************/
template <class DataType>
void Node<DataType>::display()
{
	_data.display();
}
