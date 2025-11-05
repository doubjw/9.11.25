#include <iostream>

int* Memory(int size)
{
    int* arr = new int[size];
    return arr;
}

void Array(int*& arr, int& size)
{
    size = 0;
    arr = Memory(10);
    std::cout << "Массив создан!\n";
}

void PrintArray(int* arr, int size)
{
    if (size == 0)
    {
        std::cout << "Массив пустой!\n";
        return;
    }

    std::cout << "Элементы массива: ";
    for (int i = 0; i < size; i++)
    {
        std::cout << arr[i] << " ";
    }
    std::cout << "\n";
}

void DeleteArray(int*& arr, int& size)
{
    delete[] arr;
    arr = nullptr;
    size = 0;
    std::cout << "Массив удалён!\n";
}

void AddElement(int*& arr, int& size, int el)
{
    int* newArr = new int[size + 1];

    for (int i = 0; i < size; i++)
    {
        newArr[i] = arr[i];
    }

    newArr[size] = el;

    delete[] arr;

    arr = newArr;
    size++;

    std::cout << "Добавлен элемент " << el << "!\n";
}

void ElementToIndex(int*& arr, int& size, int index, int el)
{
    if (index < 0 || index > size)
    {
        std::cout << "Ошибка! Индекс " << index << " вне диапазона!\n";
        return;
    }

    if (index == size)
    {
        AddElement(arr, size, el);
        return;
    }

    int* newArr = Memory(size + 1);

    for (int i = 0; i < index; i++)
    {
        newArr[i] = arr[i];
    }

    newArr[index] = el;

    for (int i = index; i < size; i++)
    {
        newArr[i + 1] = arr[i];
    }

    delete[] arr;

    arr = newArr;
    size++;

    std::cout << "Элемент " << el << " вставлен на позицию " << index << "!\n";
}

void DeleteElement(int*& arr, int& size, int index)
{
    if (index < 0 || index >= size)
    {
        std::cout << "Ошибка! Индекс " << index << " вне диапазона!\n";
        return;
    }

    if (size == 0)
    {
        std::cout << "Ошибка! Массив пустой!\n";
        return;
    }

    if (size == 1)
    {
        DeleteArray(arr, size);
        return;
    }

    int* newArr = Memory(size - 1);

    for (int i = 0; i < index; i++)
    {
        newArr[i] = arr[i];
    }

    for (int i = index + 1; i < size; i++)
    {
        newArr[i - 1] = arr[i];
    }

    delete[] arr;

    arr = newArr;
    size--;

    std::cout << "Элемент на позиции " << index << " удалён!\n";
}

int main()
{
    int* arr = nullptr;
    int size = 0;

    Array(arr, size);

    AddElement(arr, size, 5);
    AddElement(arr, size, 10);
    AddElement(arr, size, 15);

    PrintArray(arr, size);

    AddElement(arr, size, 20);
    AddElement(arr, size, 25);

    PrintArray(arr, size);

    ElementToIndex(arr, size, 1, 15);
    PrintArray(arr, size);

    DeleteElement(arr, size, -5);

    DeleteArray(arr, size);

    return 0;
}