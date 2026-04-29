#ifndef VECTOR_H_INCLUDED
#define VECTOR_H_INCLUDED

#include <vector>
#include <iostream>

	/**
     * @class Vector
     * @brief Template class for a resizable array (vector) implementation.
     *
     * Vector is a lightweight, resizable container for elements of type T.
     * It supports adding elements, accessing by index, copying, and assignment.
     * The class follows the Rule of Three (destructor, copy constructor, assignment).
     *
     * @param T Type of elements stored in the vector.
     *
     * @author Justin
     * @version 01
     * @date 03/10/2025 Justin, Created template Vector class
     *
     * @todo Add iterator support for easier looping.
     * @todo Implement bounds checking in operator[] for safety.
     * @bug No bounds checking may lead to undefined behavior.
     */

template <class T>
class Vector
{
public:
    /**
     * @brief Default constructor. Initializes the vector with capacity 10.
     */
    Vector();
    /**
     * @brief Constructor with specified initial capacity.
     * @param n Initial capacity of the vector.
     */
    Vector(int n); //Constructor
    /**
     * @brief Destructor. Frees dynamically allocated memory.
     */
    ~Vector(); //Destructor 1st Rule
    /**
     * @brief Copy constructor.
     * @param otherVec Vector to copy from.
     */
    Vector(const Vector& otherVec); //Copy 2nd Rule
    /**
     * @brief Overloaded assignment operator to avoid shallow copy.
     * @param otherVec Vector to assign from.
     * @return Reference to this vector.
     */
    Vector& operator = (const Vector& otherVec); //Overload of operator = to ensure no shallow copy 3rd Rule
    /**
     * @brief Access element by index (read-only).
     * @param index Position of the element.
     * @return Const reference to element at index.
     */
    const T& operator[](int index) const;
    /**
     * @brief Returns the current number of elements stored.
     * @return Number of elements currently stored.
     */
    int VecCurSize() const;
    /**
     * @brief Adds an element to the end of the vector.
     *
     * Automatically resizes (doubles capacity) if needed.
     * @param element Element to add to the vector.
     */
    void AddEle(const T& element);


private:
    /**
     * @brief Helper method to copy data from another vector.
     * @param otherVec Vector to copy from.
     * @return True if copy succeeds, false if otherVec.data is null.
     */
    bool Copy (const Vector& otherVec);
    void Resize();
    int n;
    int count;
    std::vector<T> data;

};
template <class T>
Vector<T>::Vector()
{
    data.reserve(10);
}
// Constructor with parameter implementation
template <class T>
Vector<T>::Vector(int n)

{
    data.reserve(n);
}
// Destructor implementation
template <class T>
Vector<T>::~Vector() // destructor
{

}
// Copy constructor method implementation
template<class T>
Vector<T>::Vector(const Vector& otherVec): data(otherVec.data)
{

}
// Copy helper method
template <class T>
bool Vector<T>::Copy(const Vector& otherVec) //Copy constructor method
{
    if(otherVec.data == nullptr) //Check if what you are copying is null
    {
        return false;
    }
    n = otherVec.n; // Copy otherVec current capacity
    count = otherVec.count; //Copy otherVec current number of elements

    data = new T[n]; // Deep copy
    for (int i = 0; i < count; i++)
    {
        data[i] = otherVec.data[i]; //Iterates through otherVec and stores into data[i]
    }
    return true;
}
//Overloaded assignment operator
template<class T>
Vector<T>& Vector<T>::operator=(const Vector& otherVec) //= copy operator overload. This is to copy vector over to another vector.
{
    if(this!= &otherVec) // Ensure you dont try to copy itself as it will crash
    {
        data =otherVec.data;
    }
    return *this;
}
//Overloaded []
template<class T>
const T& Vector<T>::operator[](int index) const
{
    return data[index]; // Able to read from a const vector does not allow changing of elements. also an overload
}

template <class T>
int Vector<T>::VecCurSize() const
{
    return data.size(); //Self Explanatory
}
// Adding element to the back of the vector using count++ Count is the number of elements inside the vector.
//If count is more than n(Capacity), this helper method will double the capcity as per instruction from Lab05
template <class T>
void Vector<T>::AddEle(const T& element)
{
    data.push_back(element);
}

template <class T>
void Vector<T>::Resize()
{
   int NewCapacity;
        if (n > 0) // If it is it will double the capacity
        {
            NewCapacity = n * 2; //Double
        }
        else
        {
            NewCapacity = 1; // Set the Vector to size 1
        }
        T* newData = new T[NewCapacity]; //Allocates a new Vector  with the new Capacity set above to newData
        for (int i = 0; i < count; i++)
        {
            newData[i] = data[i]; //Copies all existing elements from old Vector to new one
        }
        delete[] data; //Delete the old vector to free space
        data = newData; // Set internal vector with the newData
        n = NewCapacity; //Set n to be the new capacity
}
#endif // VECTOR_H_INCLUDED
