#include <iostream>
using namespace std;

void sift_through(vector<int> &v, int i,int n) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    if (left < n&& (v[left] > v[largest])) {
        largest = left;
    }
    if (right < n&& (v[right] > v[largest])) {
        largest = right;
    }
    if (largest != i) {
        swap(v[i], v[largest]);
        sift_through(v,largest,n);
    }


}

void heap_sort(vector<int> &A,int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        sift_through(A, i, n);
    }
    for (int i = n - 1; i > 0; i--) {
        swap(A[0], A[i]);
        sift_through(A, 0, i);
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