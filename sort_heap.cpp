#include <iostream>
using namespace std;


// Функция просеивания для пирамидальной сортировки
void sift_through(vector<int> &v, int i, int n) {
    int largest = i;           // Индекс текущего узла
    int left = 2 * i + 1;      // Индекс левого потомка
    int right = 2 * i + 2;     // Индекс правого потомка

    if (left < n && v[left] > v[largest]) {
        largest = left;        // Выбираем наибольший среди узла и левого потомка
    }
    if (right < n && v[right] > v[largest]) {
        largest = right;       // Выбираем наибольший среди предыдущего и правого потомка
    }
    if (largest != i) {
        swap(v[i], v[largest]);     // Меняем текущий узел с наибольшим потомком
        sift_through(v, largest, n); // Рекурсивно просеиваем вниз
    }
}


// Пирамидальная сортировка
void heap_sort(vector<int> &A, int n) {
    // Построение max-кучи
    for (int i = n / 2 - 1; i >= 0; i--) {
        sift_through(A, i, n); // Просеиваем каждый внутренний узел
    }

    // Извлечение элементов из кучи
    for (int i = n - 1; i > 0; i--) {
        swap(A[0], A[i]);      // Перемещаем максимум в конец массива
        sift_through(A, 0, i); // Восстанавливаем свойства кучи для оставшейся части
    }
}

int main() {
    vector<int> sp = {4,10,3,5,1};

    heap_sort(sp,5);

    for (int i = 0; i < sp.size(); i++) {
        cout << sp[i] << " ";
    }

    return 0;
}