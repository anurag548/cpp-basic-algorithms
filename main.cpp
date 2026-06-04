#include <iostream>
#include <vector>
#include <random>
#include <thread>
#include <algorithm>
#include <iomanip>
#include <chrono>

using namespace std;


int random_number(const int max) {
    static random_device rd;
    static mt19937_64 gen(rd());
    uniform_int_distribution<> dist(1, max);
    return dist(gen);
}

vector<int> generate_random(int array_len = 5,const int max = 20) {
    vector<int> v;
    v.reserve(15);
    for (int i = 0; i < array_len; ++i) {
        v.push_back(random_number(max));
    }
    return v;
}


class SortingAlgorithm {
    void visualize_bars(const vector<int>& v, int current_i = -1, int min_j = -1) {
        cout << "\x1b[2J\x1b[h";

        int max_val = *max_element(v.begin(), v.end());

        for (int row = max_val; row > 0; --row) {
            for (int i = 0; i < v.size(); ++i) {
                if (v[i] >= row) {
                    if (i == current_i || i == min_j) {
                        cout << "\x1b[31m██ \x1b[0m";
                    }
                    else {
                        cout << "██ ";
                    }
                } else {
                    cout << "   ";
                }
            }
            cout << "\n";
        }

        for (int i:v) {
            cout << setfill('0') << setw(2) << i << " ";
        }
        cout << "\n---------------------------------------------------\n";
        this_thread::sleep_for(chrono::milliseconds(150));
    }

    static void merge(vector<int> &v, const int low, const int mid, const int high) {
       vector<int> temp_vector;
        int left = low;
        int right = mid + 1;
        while (left <= mid && right <= high) {
            if (v[left] <= v[right]) {
                temp_vector.push_back(v[left]);
                left++;
            } else {
                temp_vector.push_back(v[right]);
                right++;
            }
        }

        while (left <= mid) {
            temp_vector.push_back(v[left]);
            left++;
        }

        while (right <= high) {
            temp_vector.push_back(v[right]);
            right++;
        }

        for (int i = low; i <= high; i++) {
            v[i] = temp_vector[i-low];
        }
    }

    int find_partition(vector<int> &v, const int low, const int high) {
        int left = low;
        int pivot = v[low];
        for (int i = low + 1; i <= high; i++) {
            if (v[i] < pivot) {
                swap(v[left], v[i]);
                left += 1;
            }
        }
        swap(pivot, v[left]);
        return left;
    }

    int partition(vector<int> &v, const int low, const int high) {
        int start = low;
        int end = high;
        int pivot = v[low];
        while (start < end) {
            while (v[start] <= pivot) {
                start++;
            }
            while (v[end] > pivot) {
                end--;
            }

            if (start<end) {
                swap(v[start], v[end]);
            }
        }
        swap(v[low], v[end]);
        cout << "Partition from "<< low <<" to " << high << endl;
        print_vector(v);
        cout << endl;
        return end;
    }

    void qs(vector<int> &v,const int low, const int high) {
        if (low<high) {
            const int partition_index = partition(v, low, high);
            cout << "Partition Index "<< partition_index  << endl;
            qs(v, low, partition_index - 1);
            qs(v, partition_index + 1, high);
        }
    }

public:
    void print_vector(const vector<int> v) {
        for (auto &i: v) {
            cout << i << " ";
        }
    }

    void selection_sort(vector<int> v) {
        for (int i = 0; i < v.size(); ++i) {
            int min = i;
            for (int j = i + 1; j < v.size(); ++j) {
                visualize_bars(v, i, j);
                if (v[j] < v[min]) {
                    min = j;
                }
            }
            swap(v[i], v[min]);
            visualize_bars(v,i,min);
        }

        visualize_bars(v);
    }

    void bubble_sort(vector<int> v) {
        const unsigned long array_size = v.size();
        for (int i = 0; i < array_size; i++) {
            for (int j= 0; j < array_size - i - 1; j++) {
                visualize_bars(v,j,j+1);
                if (v[j] > v[j+1]) {
                    swap(v[j], v[j+1]);
                    visualize_bars(v,j,j+1);
                }
            }
        }
        visualize_bars(v);
    }

    void insertion_sort(vector<int> v) {
        const unsigned long array_size = v.size();

        for (int i = 1; i < array_size; i++) {
            const int temp = v[i];
            int j = i - 1;
            while (j>=0 && v[j] > temp) {
                v[j+1] = v[j];
                j--;
            }
            v[j+1] = temp;
            cout << i << "pass ";
            print_vector(v);
            cout << endl;
        }
        print_vector(v);
    }

    void merge_sort(vector<int> &v,const int low,const int high) {
        if (low >= high) {
            return;
        }
        const int mid = (low + high) / 2;
        merge_sort(v, low, mid);
        merge_sort(v, mid + 1, high);
        merge(v, low, mid, high);
    }

    void quick_sort(vector<int> v) {
        qs(v, 0, v.size() - 1);
        print_vector(v);
    }

};

int main() {
    vector<int> v = generate_random(5, 20);

    SortingAlgorithm sorter = SortingAlgorithm();
    sorter.print_vector(v);
    cout << endl;
    sorter.quick_sort(v);
    return 0;
}
