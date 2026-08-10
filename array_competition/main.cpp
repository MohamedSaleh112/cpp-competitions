#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <cassert>
#include <limits>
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

void reverse_inplace(int arr[], size_t arr_size) {
    for(size_t i = 0; i < arr_size / 2; i++) {
        swap(arr[i], arr[arr_size - 1 - i]);
    }
}

void TEST_reverseInPlace() {
    const size_t ARR_SIZE = 7;
    int arr[ARR_SIZE];
    int cpy[ARR_SIZE];

    size_t used_size = ARR_SIZE;

    const size_t TEST_ITERATIONS = 1000;
    for(size_t k = 2; k > 0; k--) {
        for(size_t test = 0; test < TEST_ITERATIONS; test++) {
            for(size_t i = 0; i < used_size; i++) {
                arr[i] = rand() % 100;
                cpy[i] = arr[i];
            }
            reverse(arr, arr+used_size);
            reverse_inplace(cpy, used_size);
            
            for(size_t i = 0; i < used_size; i++) {
                assert(arr[i] == cpy[i]);
            }
        }
        used_size--;
    }
    
    cout << "Passed" << endl;
}

int sliding_window_max_sum(int arr[], size_t arr_size, size_t sliding_window) {
    assert(arr_size > sliding_window);

    int sliding_window_max_sum = std::numeric_limits<int>::min();
    int temp_sum = 0;
    for(size_t i = 0; i < arr_size - sliding_window + 1; i++) {
        for(size_t j = 0; j < sliding_window; j++) {
            temp_sum += arr[i+j];
        }
        if(temp_sum > sliding_window_max_sum) {
            sliding_window_max_sum = temp_sum;
        }
        temp_sum = 0;
    }
    return sliding_window_max_sum;
}

int sliding_window_max_sum_opt(int arr[], size_t arr_size, size_t sliding_window) {
    assert(arr_size > sliding_window);

    int sliding_window_max = 0;

    for(int i = 0; i < sliding_window; i++) {
        sliding_window_max += arr[i];
    }

    int temp_max = sliding_window_max;

    for(int i = 1; i < arr_size - sliding_window + 1; i++) {
        temp_max = temp_max - arr[i - 1] + arr[i + sliding_window - 1];

        if(temp_max > sliding_window_max) {
            sliding_window_max = temp_max;
        }
    }
    return sliding_window_max;
}

void add_to_sorted_array(int src_arr[], size_t sub_array_size, int num) {
    for(size_t i = 0; i < sub_array_size; i++) {
        if(num < src_arr[i]) {         
            for(size_t j = sub_array_size; j > i; j--) {
                src_arr[j] = src_arr[j - 1];
            }
            src_arr[i] = num;
            break;
        }
    }
}

void sort_array(int arr[], size_t arr_size) {
    for(size_t i = 1; i < arr_size; i++) {
        add_to_sorted_array(arr, i, arr[i]);
    }
}

void TEST_sort() {
    size_t ARR_SIZE = 50;
    size_t NUM_TESTS = 1000;

    int arr[ARR_SIZE];
    int cpy[ARR_SIZE];

    for(size_t test = 0; test < NUM_TESTS; test++) {
        for(int i = 0; i < ARR_SIZE; i++) {
            arr[i] = rand() % 100;
            cpy[i] = arr[i];
        }
        sort_array(arr, ARR_SIZE);
        sort(cpy, cpy + ARR_SIZE);

        for(int i = 0; i < ARR_SIZE; i++) {
            assert(arr[i] == cpy[i]);
        }

    }
    cout << "Passed" << endl;
}

void print_array(int arr[], size_t arr_size) {
    for(size_t i = 0; i < arr_size; i++) {
        if(i == arr_size - 1) {
            cout << arr[i];
        }
        else {
            cout << arr[i] <<", ";
        }
    }
    cout << "\n";
}

int main() {
    srand(static_cast<unsigned>(time(nullptr))); // seed once, so runs actually differ
    TEST_get2ndMax();
    TEST_reverseInPlace();
    int arr[] = {1, 2, 3, 4, 5, 6, 7};
    cout << sliding_window_max_sum(arr, 7, 3) << endl;
    cout << sliding_window_max_sum_opt(arr, 7, 3) << endl;
    TEST_sort();
}