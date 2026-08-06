#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <thread>
#include <vector>
#include <SFML/Graphics.hpp>

using namespace std;

int random_number(const int max) {
    static random_device rd;
    static mt19937_64 gen(rd());
    uniform_int_distribution<> dist(1, max);
    return dist(gen);
}

vector<int> generate_random(int array_len = 10, const int max = 90) {
    vector<int> v;
    v.reserve(array_len);
    for (int i = 0; i < array_len; ++i) {
        v.push_back(random_number(max));
    }
    return v;
}

class SortingAlgorithm {
private:
    bool draw_bars(sf::RenderWindow& window, const vector<int>& v, int current_i = -1, int compared_i = -1) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return false;
            }
        }

        window.clear(sf::Color(20, 20, 20));

        const int max_val = max(1, *max_element(v.begin(), v.end()));
        const float usable_width = 800.f;
        const float bar_width = max(12.f, usable_width / static_cast<float>(max(1, static_cast<int>(v.size()))) - 8.f);
        const float x_offset = 40.f;
        const float height_scale = 500.f / static_cast<float>(max_val);

        for (size_t i = 0; i < v.size(); ++i) {
            const float bar_height = static_cast<float>(v[i]) * height_scale;
            sf::RectangleShape bar(sf::Vector2f(bar_width, bar_height));
            bar.setPosition(x_offset + i * (bar_width + 8.f), 560.f - bar_height);
            bar.setFillColor((i == current_i || i == compared_i) ? sf::Color::Red : sf::Color::Cyan);
            bar.setOutlineColor(sf::Color::White);
            bar.setOutlineThickness(1.f);
            window.draw(bar);
        }

        window.display();
        this_thread::sleep_for(chrono::milliseconds(80));
        return true;
    }

    static void merge(vector<int>& v, const int low, const int mid, const int high) {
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

        for (int i = low; i <= high; ++i) {
            v[i] = temp_vector[i - low];
        }
    }

    int partition(vector<int>& v, const int low, const int high) {
        int start = low;
        int end = high;
        int pivot = v[low];
        while (start < end) {
            while (start < end && v[start] <= pivot) {
                ++start;
            }
            while (start < end && v[end] > pivot) {
                --end;
            }

            if (start < end) {
                swap(v[start], v[end]);
            }
        }
        swap(v[low], v[end]);
        return end;
    }

    void qs(vector<int>& v, const int low, const int high) {
        if (low < high) {
            const int partition_index = partition(v, low, high);
            qs(v, low, partition_index - 1);
            qs(v, partition_index + 1, high);
        }
    }

public:
    void print_vector(const vector<int>& v) {
        for (const auto& i : v) {
            cout << i << ' ';
        }
        cout << '\n';
    }

    void selection_sort(vector<int>& v) {
        for (size_t i = 0; i < v.size(); ++i) {
            size_t min = i;
            for (size_t j = i + 1; j < v.size(); ++j) {
                if (v[j] < v[min]) {
                    min = j;
                }
            }
            swap(v[i], v[min]);
        }
    }

    void bubble_sort_visual(sf::RenderWindow& window, vector<int>& v) {
        const size_t array_size = v.size();
        for (size_t i = 0; i < array_size; ++i) {
            for (size_t j = 0; j + 1 < array_size - i; ++j) {
                if (!draw_bars(window, v, static_cast<int>(j), static_cast<int>(j + 1))) {
                    return;
                }
                if (v[j] > v[j + 1]) {
                    swap(v[j], v[j + 1]);
                    if (!draw_bars(window, v, static_cast<int>(j), static_cast<int>(j + 1))) {
                        return;
                    }
                }
            }
        }
        draw_bars(window, v);
    }

    void insertion_sort(vector<int> v) {
        const size_t array_size = v.size();
        for (size_t i = 1; i < array_size; ++i) {
            const int temp = v[i];
            int j = static_cast<int>(i) - 1;
            while (j >= 0 && v[j] > temp) {
                v[j + 1] = v[j];
                --j;
            }
            v[j + 1] = temp;
            cout << i << " pass ";
            print_vector(v);
        }
        print_vector(v);
    }

    void merge_sort(vector<int>& v, const int low, const int high) {
        if (low >= high) {
            return;
        }
        const int mid = (low + high) / 2;
        merge_sort(v, low, mid);
        merge_sort(v, mid + 1, high);
        merge(v, low, mid, high);
    }

    void quick_sort(vector<int> v) {
        qs(v, 0, static_cast<int>(v.size()) - 1);
        print_vector(v);
    }
};

int main() {
    sf::RenderWindow window(sf::VideoMode(900, 600), "Sorter Visualization", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

    vector<int> values = generate_random(10, 90);
    SortingAlgorithm sorter;

    cout << "Initial values: ";
    sorter.print_vector(values);

    sorter.bubble_sort_visual(window, values);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
        }

        window.clear(sf::Color(20, 20, 20));
        const int max_val = max(1, *max_element(values.begin(), values.end()));
        const float usable_width = 800.f;
        const float bar_width = max(12.f, usable_width / static_cast<float>(max(1, static_cast<int>(values.size()))) - 8.f);
        const float x_offset = 40.f;
        const float height_scale = 500.f / static_cast<float>(max_val);

        for (size_t i = 0; i < values.size(); ++i) {
            const float bar_height = static_cast<float>(values[i]) * height_scale;
            sf::RectangleShape bar(sf::Vector2f(bar_width, bar_height));
            bar.setPosition(x_offset + i * (bar_width + 8.f), 560.f - bar_height);
            bar.setFillColor(sf::Color::Green);
            bar.setOutlineColor(sf::Color::White);
            bar.setOutlineThickness(1.f);
            window.draw(bar);
        }

        window.display();
    }

    return 0;
}
