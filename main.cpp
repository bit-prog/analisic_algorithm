#include <iostream>
#include <chrono>
#include <vector>
#include <time.h>
using namespace std;

void sort_choice(vector<int> &sp,int n) {

    for (int i = 0; i < n - 1; i++) {
        int min_index = i;

        for (int j = i + 1; j < n; j++) {
            if (sp[j] < sp[min_index]) {
                min_index = j;
            }
        }
        swap(sp[i], sp[min_index]);
    }
}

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

void  heap_sort(vector<int> &A,int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        sift_through(A, i, n);
    }
    for (int i = n - 1; i > 0; i--) {
        swap(A[0], A[i]);
        sift_through(A, 0, i);
    }
}

int main() {
    srand(time(0));
    int sp[]={10,20,50,100,200,500,1000,2000,5000,10000};
    const int iterations = 1000;
    for (int i:sp) {
        chrono::nanoseconds t1(0);
        chrono::nanoseconds t2(0);
        for (int j=0;j<iterations;j++) {
            vector<int> v;
            vector<int> v3;
            for (int k=0;k<i;k++) {
                long long r = rand()%1000000 ;
                v.push_back(r);
                v3.push_back(r);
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
        // long long timeValue = duration_cast<chrono::nanoseconds>(t1).count();
        //
        // double result = static_cast<double>(timeValue) / 5.0;
        // cout << result << " ";
        // timeValue = duration_cast<chrono::nanoseconds>(t2).count();
        //
        // result = static_cast<double>(timeValue) / 5.0;
        // cout << result << " ";
        // cout<<endl;
        double avg1 = t1.count() / 1e9 / iterations; // nanoseconds -> seconds
        double avg2 = t2.count() / 1e9 / iterations;
        cout << avg1 << " "<< avg2 << endl;

    }


    return 0;
}