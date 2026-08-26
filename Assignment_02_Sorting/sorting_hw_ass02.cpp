#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib>
using namespace std;

void selectionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        int temp = arr[i];
        arr[i] = arr[minIndex];
        arr[minIndex] = temp;
    }
}

void insertionSort(vector<int>& arr) {
    int n = arr.size();
    for (int j = 1; j < n; j++) {
        int key = arr[j];
        int i = j - 1;
        while (i >= 0 && arr[i] > key) {
            arr[i + 1] = arr[i];
            i--;
        }
        arr[i + 1] = key;
    }
}

void merge(vector<int>& arr, int left, int mid, int right) {
    vector<int> temp(right - left + 1);
    int i = left;
    int j = mid + 1;
    int k = 0;

    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) {
            temp[k] = arr[i];
            i++;
        }
        else {
            temp[k] = arr[j];
            j++;
        }
        k++;
    }

    while (i <= mid) {
        temp[k] = arr[i];
        i++;
        k++;
    }

    while (j <= right) {
        temp[k] = arr[j];
        j++;
        k++;
    }

    for (int x = 0; x < (int)temp.size(); x++) {
        arr[left + x] = temp[x];
    }
}

void mergeSort(vector<int>& arr, int left, int right) {
    if (left < right) {
        int mid = (left + right) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

int partitionArray(vector<int>& arr, int left, int right) {
    int pivot = arr[left];
    int i = left + 1;
    int j = right;

    while (true) {
        while (i <= right && arr[i] <= pivot) {
            i++;
        }
        while (j >= left + 1 && arr[j] > pivot) {
            j--;
        }
        if (i < j) {
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
        else {
            break;
        }
    }

    int temp = arr[left];
    arr[left] = arr[j];
    arr[j] = temp;
    return j;
}

void quickSort(vector<int>& arr, int left, int right) {
    if (left < right) {
        int p = partitionArray(arr, left, right);
        quickSort(arr, left, p - 1);
        quickSort(arr, p + 1, right);
    }
}

void shiftDown(vector<int>& arr, int i, int n) {
    int temp = arr[i];
    int child;
    while (2 * i + 1 < n) {
        child = 2 * i + 1;
        if (child + 1 < n && arr[child] < arr[child + 1]) {
            child = child + 1;
        }
        if (arr[child] > temp) {
            arr[i] = arr[child];
            i = child;
        }
        else {
            break;
        }
    }
    arr[i] = temp;
}

void heapSort(vector<int>& arr) {
    int n = arr.size();

    for (int i = n / 2 - 1; i >= 0; i--) {
        shiftDown(arr, i, n);
    }

    for (int i = n - 1; i >= 1; i--) {
        int temp = arr[0];
        arr[0] = arr[i];
        arr[i] = temp;
        shiftDown(arr, 0, i);
    }
}

void countingSort(vector<int>& arr) {
    int n = arr.size();
    int k = 100;
    vector<int> count(k + 1, 0);
    vector<int> output(n);

    for (int i = 0; i < n; i++) {
        count[arr[i]]++;
    }

    for (int i = 1; i <= k; i++) {
        count[i] = count[i] + count[i - 1];
    }

    for (int i = n - 1; i >= 0; i--) {
        output[count[arr[i]] - 1] = arr[i];
        count[arr[i]]--;
    }

    for (int i = 0; i < n; i++) {
        arr[i] = output[i];
    }
}

vector<int> generateRandomArray(int n) {
    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100 + 1;
    }
    return arr;
}

void printArraySizes() {
    cout << "Array sizes : 10000, 20000, 30000, 50000" << endl;
}

int main() {
    srand(time(NULL));

    int choice;
    int sizes[4] = { 10000, 20000, 30000, 50000 };

    do {
        cout << "\n========== Sorting Algorithms Menu ==========\n";
        cout << "1. Selection Sort\n";
        cout << "2. Insertion Sort\n";
        cout << "3. Merge Sort\n";
        cout << "4. Quick Sort\n";
        cout << "5. Heap Sort\n";
        cout << "6. Counting Sort\n";
        cout << "7. Run All Sorts\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6: {
            cout << "\nRunning experiment #1 and experiment #2\n";
            printArraySizes();

            for (int s = 0; s < 4; s++) {
                int n = sizes[s];
                cout << "\nArray size = " << n << "\n";

                for (int exp = 1; exp <= 2; exp++) {
                    vector<int> arr = generateRandomArray(n);

                    clock_t start = clock();

                    switch (choice) {
                    case 1: selectionSort(arr); break;
                    case 2: insertionSort(arr); break;
                    case 3: mergeSort(arr, 0, n - 1); break;
                    case 4: quickSort(arr, 0, n - 1); break;
                    case 5: heapSort(arr); break;
                    case 6: countingSort(arr); break;
                    }

                    clock_t end = clock();
                    double timeTaken = (double)(end - start) / CLOCKS_PER_SEC;

                    cout << "Experiment #" << exp
                        << " time = " << timeTaken << " seconds\n";
                }
            }
            break;
        }

        case 7: {
            for (int alg = 1; alg <= 6; alg++) {

                switch (alg) {
                case 1: cout << "\n===== Selection Sort =====\n"; break;
                case 2: cout << "\n===== Insertion Sort =====\n"; break;
                case 3: cout << "\n===== Merge Sort =====\n"; break;
                case 4: cout << "\n===== Quick Sort =====\n"; break;
                case 5: cout << "\n===== Heap Sort =====\n"; break;
                case 6: cout << "\n===== Counting Sort =====\n"; break;
                }

                for (int s = 0; s < 4; s++) {
                    int n = sizes[s];
                    cout << "\nArray size = " << n << "\n";

                    for (int exp = 1; exp <= 2; exp++) {
                        vector<int> arr = generateRandomArray(n);

                        clock_t start = clock();

                        switch (alg) {
                        case 1: selectionSort(arr); break;
                        case 2: insertionSort(arr); break;
                        case 3: mergeSort(arr, 0, n - 1); break;
                        case 4: quickSort(arr, 0, n - 1); break;
                        case 5: heapSort(arr); break;
                        case 6: countingSort(arr); break;
                        }

                        clock_t end = clock();
                        double timeTaken = (double)(end - start) / CLOCKS_PER_SEC;

                        cout << "Experiment #" << exp
                            << " time = " << timeTaken << " seconds\n";
                    }
                }
            }
            break;
        }

        case 0:
            cout << "Program ended" << endl;
            break;

        default:
            cout << "Invalid choice. Please try again" << endl;
        }

    } while (choice != 0);

    return 0;
}
