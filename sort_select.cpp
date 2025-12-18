#include <iostream>
#include <vector>
#include<time.h>
using namespace std;

// Сортировка выбором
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



int main() {
    vector<int> sp = {4,10,3,5,1};

    sort_choice(sp,5);

    for (int i = 0; i < sp.size(); i++) {
        cout << sp[i] << " ";
    }


    return 0;
}