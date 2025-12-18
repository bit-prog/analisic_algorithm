#include <iostream>
#include <chrono>
#include <vector>
#include <fstream>
#include <sstream>
using namespace std;

void sort_choice(vector<int> &sp, int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_index = i; // Индекс минимального элемента в неотсортированной части

        for (int j = i + 1; j < n; j++) {
            if (sp[j] < sp[min_index]) {
                min_index = j; // Обновляем индекс минимума
            }
        }
        if (i!=min_index) swap(sp[i], sp[min_index]); // Меняем текущий элемент и минимальный
    }
}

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

    int sp[]={10,20,50,100,200,500,1000,2000,5000,10000};
    const int iterations = 1000;
    std::ifstream file("random_numbers.txt");

    if (!file.is_open()) {
        std::cout << "Ошибка: не удалось открыть файл!" << std::endl;
        return 1;
    }

    for (int i:sp) {
        chrono::nanoseconds t1(0);
        chrono::nanoseconds t2(0);
        for (int j=0;j<iterations;j++) {
            std::string line;
            vector<int> v;
            vector<int> v3;

            getline(file, line);

            std::stringstream ss(line);
            int value;

            while (ss >> value) {
                v.push_back(value);
                v3.push_back(value);
            }
            auto start = chrono::high_resolution_clock::now();
            sort_choice(v,i);
            auto end = chrono::high_resolution_clock::now();
            t1+=end-start;

            start = chrono::high_resolution_clock::now();
            heap_sort(v3,i);
            end = chrono::high_resolution_clock::now();
            t2+=end-start;
        }
        cout << i << " ";
        double avg1 = t1.count() / 1e9 / iterations; // nanoseconds -> seconds
        double avg2 = t2.count() / 1e9 / iterations;
        cout << avg1 << " "<< avg2 << endl;
    }


    return 0;
}