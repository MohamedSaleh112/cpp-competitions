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

    for(size_t i = 0; i < sliding_window; i++) {
        sliding_window_max += arr[i];
    }

    int temp_max = sliding_window_max;

    for(size_t i = 1; i < arr_size - sliding_window + 1; i++) {
        temp_max = temp_max - arr[i - 1] + arr[i + sliding_window - 1];

        if(temp_max > sliding_window_max) {
            sliding_window_max = temp_max;
        }
    }
    return sliding_window_max;
}

void TEST_sliding_window_max_sum()
{
    int arr[] = {1, 2, 3, 4, 5, 6, 7};
    cout << sliding_window_max_sum(arr, 7, 3) << endl;
    cout << sliding_window_max_sum_opt(arr, 7, 3) << endl;
}

void add_to_sorted_array(int src_arr[], size_t sub_array_size, int num) {
    for(size_t i = 0; i < sub_array_size; i++) {
        if(num < src_arr[i]) {
            for(size_t j = sub_array_size; j > i; j--) {
                src_arr[j] = src_arr[j - 1];
            }
            src_arr[i] = num;
            return;
        }
    }
    src_arr[sub_array_size] = num;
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
        for(size_t i = 0; i < ARR_SIZE; i++) {
            arr[i] = rand() % 100;
            cpy[i] = arr[i];
        }
        sort_array(arr, ARR_SIZE);
        sort(cpy, cpy + ARR_SIZE);

        for(size_t i = 0; i < ARR_SIZE; i++) {
            assert(arr[i] == cpy[i]);
        }

    }
    cout << "Passed" << endl;
}

void TEST_sort_cases() {
    // Sort case: Sort an array of one element
    size_t ARR_SIZE = 1;
    int arr[ARR_SIZE];
    int cpy[ARR_SIZE];

    cpy[0] = arr[0] = rand() % 100;

    sort_array(arr, ARR_SIZE);
    sort(cpy, cpy + ARR_SIZE);

    for(size_t i = 0; i < ARR_SIZE; i++) {
        assert(arr[i] == cpy[i]);
    }
    // Sort array of 2 elements (2 cases: not sorted and already sorted)
    ARR_SIZE = 2;
    int arr2[ARR_SIZE];
    int cpy2[ARR_SIZE];
    int tmp2[ARR_SIZE];

    for(size_t i = 0; i < ARR_SIZE; i++) {
        tmp2[i] = cpy2[i] = arr2[i] = rand() % 100;
    }

    sort_array(arr2, ARR_SIZE);
    sort(cpy2, cpy2 + ARR_SIZE);

    swap(tmp2[0], tmp2[1]);
    sort_array(tmp2, ARR_SIZE);

    for(size_t i = 0; i < ARR_SIZE; i++) {
        assert(tmp2[i] == arr2[i]);
        assert(arr2[i] == cpy2[i]);
    }
    // Test with array size > 2
    ARR_SIZE = 50;

    int arr3[ARR_SIZE];
    int cpy3[ARR_SIZE];

    for(size_t i = 0; i < ARR_SIZE; i++) {
        cpy3[i] = arr3[i] = rand() % 100;
    }
    sort_array(arr3, ARR_SIZE);
    sort(cpy3, cpy3 + ARR_SIZE);

    for(size_t i = 0; i < ARR_SIZE; i++) {
        assert(arr3[i] == cpy3[i]);
    }
    // Test arrays with negative numbers
    int arr4[ARR_SIZE];
    int cpy4[ARR_SIZE];

    for(size_t i = 0; i < ARR_SIZE; i++) {
        int mult_factor = (rand() > RAND_MAX/2) ? 1 : -1;
        cpy4[i] = arr4[i] = (rand() % 100) * mult_factor;
    }
    sort_array(arr4, ARR_SIZE);
    sort(cpy4, cpy4 + ARR_SIZE);
    

    for(size_t i = 0; i < ARR_SIZE; i++) {
        assert(arr4[i] == cpy4[i]);
    }

    // Test arrays with duplicates
    int arr5[ARR_SIZE];
    int cpy5[ARR_SIZE];

    size_t duplication_offset = rand() % 100;

    for(size_t i = 0; i < ARR_SIZE; i++) {
        if(i < duplication_offset) {
            cpy5[i] = arr5[i] = rand() % 100;
        }
        else {
            cpy5[i] = arr5[i] = cpy5[i - duplication_offset];
        }
    }

    for(size_t i = 0; i < ARR_SIZE; i++) {
        assert(arr5[i] == cpy5[i]);
    }
    sort_array(arr5, ARR_SIZE);
    sort(cpy5, cpy5 + ARR_SIZE);

    cout << "Passed" << endl;

}

void merge_arrays(int arr1[], size_t arr1_size, int arr2[], size_t arr2_size, int merged_array[]) {
    size_t merged_array_size = arr1_size + arr2_size;

    int arr1_index_ptr = 0;
    int arr2_index_ptr = 0;
    int merged_array_ptr = 0;

    while(merged_array_ptr < merged_array_size) {
        while(arr1_index_ptr < arr1_size && arr1[arr1_index_ptr] <= arr2[arr2_index_ptr]) {
            merged_array[merged_array_ptr] = arr1[arr1_index_ptr];
            arr1_index_ptr++;
            merged_array_ptr++;
        }

        if(arr1_index_ptr == arr1_size) {
            for(size_t i = arr2_index_ptr; arr2_index_ptr < arr2_size; arr2_index_ptr++, merged_array_ptr++) {
                merged_array[merged_array_ptr] = arr2[arr2_index_ptr];
            }
            break;
        }

        while(arr2_index_ptr < arr2_size && arr2[arr2_index_ptr] < arr1[arr1_index_ptr]) {
            merged_array[merged_array_ptr] = arr2[arr2_index_ptr];
            arr2_index_ptr++;
            merged_array_ptr++;
        }

        if(arr2_index_ptr == arr2_size) {
            for(size_t i = arr1_index_ptr; arr1_index_ptr < arr1_size; arr1_index_ptr++, merged_array_ptr++) {
                merged_array[merged_array_ptr] = arr1[arr1_index_ptr];
            }
            break;
        }
    } 
}

void TEST_merge_arrays() {
    size_t ARR1_SIZE = 500;
    size_t ARR2_SIZE = 800;
    size_t MERGED_ARRAY_SIZE = ARR1_SIZE + ARR2_SIZE;

    size_t NUM_TESTS = 1000;

    int arr1[ARR1_SIZE];
    int arr2[ARR2_SIZE];
    int merged_array[MERGED_ARRAY_SIZE];

    for(size_t test = 0; test < NUM_TESTS; test++) {
        for(size_t i = 0; i < ARR1_SIZE; i++) {
            merged_array[i] = arr1[i] = rand() % 1000;
        }
        for(size_t j = 0; j < ARR2_SIZE; j++) {
            merged_array[ARR1_SIZE+j] = arr2[j] = rand() % 1000;
        }
        // Sort all arrays
        sort(arr1, arr1 + ARR1_SIZE);
        sort(arr2, arr2 + ARR2_SIZE);
        sort(merged_array, merged_array + MERGED_ARRAY_SIZE);
        // Now merge the two sorted arrays
        int merge_sorted_array[MERGED_ARRAY_SIZE];
        merge_arrays(arr1, ARR1_SIZE, arr2, ARR2_SIZE, merge_sorted_array);

        for(size_t k = 0; k < MERGED_ARRAY_SIZE; k++) {
            assert(merged_array[k] == merge_sorted_array[k]);
        }
    } 
    
    cout << "Perfect" << endl;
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
    TEST_sliding_window_max_sum();
    TEST_sort();
    TEST_sort_cases();
    TEST_merge_arrays();
}