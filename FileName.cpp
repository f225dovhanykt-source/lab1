#include <iostream>
#include <locale>
#include <stdexcept>
#include <windows.h>
using namespace std;

template <typename T>
T maxElement(const T* arr, int size) {
    if (size <= 0) throw runtime_error("Розмір масиву має бути > 0");
    T maxVal = arr[0];
    for (int i = 1; i < size; i++)
        if (arr[i] > maxVal) maxVal = arr[i];
    return maxVal;
}

template <class T>
class DescSorter {
private:
    T* data;
    int size;
public:
    DescSorter(int n) : size(n) {
        data = new T[size];
    }

    ~DescSorter() {
        delete[] data;
    }

    void input() {
        cout << "Введіть " << size << " елемент(ів) масиву:\n";
        for (int i = 0; i < size; i++) {
            cout << "a[" << i << "] = ";
            cin >> data[i];
        }
    }

    void sortDesc() {
        for (int i = 0; i < size - 1; i++)
            for (int j = 0; j < size - 1 - i; j++)
                if (data[j] < data[j + 1]) {
                    T temp = data[j];
                    data[j] = data[j + 1];
                    data[j + 1] = temp;
                }
    }

    void print(const string& msg) const {
        cout << msg;
        for (int i = 0; i < size; i++)
            cout << data[i] << " ";
        cout << endl;
    }
};

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    setlocale(LC_ALL, "");

    try {
        cout << "===== 1. Шаблонна функція maxElement =====\n\n";

        const int N = 5;
        int arrInt[N] = { 3, 10, -5, 7, 4 };
        double arrDouble[N] = { 1.5, 2.7, 0.3, 9.9, 4.4 };

        cout << "Масив int: ";
        for (int i = 0; i < N; i++) cout << arrInt[i] << " ";
        cout << "\nМаксимальний елемент (int): "
            << maxElement(arrInt, N) << "\n\n";

        cout << "Масив double: ";
        for (int i = 0; i < N; i++) cout << arrDouble[i] << " ";
        cout << "\nМаксимальний елемент (double): "
            << maxElement(arrDouble, N) << "\n\n";

        cout << "===== 2. Шаблонний клас DescSorter (сортування по спаданню) =====\n\n";

        int size;
        cout << "Введіть розмір масиву для сортування: ";
        cin >> size;

        if (size <= 0) {
            cout << "Некоректний розмір масиву.\n";
            system("pause");
            return 0;
        }

        DescSorter<int> sorter(size);
        sorter.input();

        sorter.print("\nМасив до сортування: ");
        sorter.sortDesc();
        sorter.print("Масив після сортування по спаданню: ");

    }
    catch (const exception& ex) {
        cout << "\nПомилка: " << ex.what() << endl;
    }

    cout << "\nРоботу програми завершено.\n";
    system("pause");
    return 0;
}
