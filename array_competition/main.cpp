#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <cassert>
using namespace std;

int get_second_max(int arr[], const size_t size) {
    assert(size >= 2); // function needs at least 2 elements to be well-defined

    int max = arr[0];
    int second_max = arr[1];

    if (second_max > max) {
        swap(second_max, max);
    }

    for (size_t i = 2; i < size; i++) {
        if (arr[i] > second_max) {
            if (arr[i] > max) {
                second_max = max;
                max = arr[i];
            } else {
                second_max = arr[i];
            }
        }
    }
    return second_max;
}

void TEST_get2ndMax() {
    const size_t ARR_SIZE = 10;
    int arr[ARR_SIZE];

    const size_t TEST_ITERATIONS = 1000;

    for (size_t i = 0; i < TEST_ITERATIONS; i++) {
        for (size_t j = 0; j < ARR_SIZE; j++) {
            int rand_num = rand() % 100;
            arr[j] = rand_num;
        }
        int second_max = get_second_max(arr, ARR_SIZE);
        sort(arr, arr + ARR_SIZE);
        int correct_answer = arr[ARR_SIZE - 2];
        assert(second_max == correct_answer);
    }
    cout << "Perfect" << endl;
}

int main() {
    srand(static_cast<unsigned>(time(nullptr))); // seed once, so runs actually differ
    TEST_get2ndMax();
}