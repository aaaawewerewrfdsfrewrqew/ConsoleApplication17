#include <iostream>
#include <cstdlib>
#include <ctime>
#include <limits>
using namespace std;

class Array {
private:
    long* arr;
    int size;

public:
    Array() {
        arr = nullptr;
        size = 0;
    }

    Array(int s) {
        if (s < 0) {
            cout << "Помилка: Розмір масиву не може бути від'ємним. Встановлюю 0.\n";
            s = 0;
        }
        size = s;
        arr = new long[size];
        for (int i = 0; i < size; i++)
            arr[i] = 0;
    }

    Array(const Array& other) {
        size = other.size;
        if (size > 0) {
            arr = new long[size];
            for (int i = 0; i < size; i++)
                arr[i] = other.arr[i];
        }
        else {
            arr = nullptr;
        }
    }

    ~Array() {
        delete[] arr;
    }

    void fillRandom(int minVal = 0, int maxVal = 100) {
        if (size == 0) return;
        srand(time(0));
        for (int i = 0; i < size; i++) {
            arr[i] = minVal + rand() % (maxVal - minVal + 1);
        }
    }

    void fillKeyboard() {
        if (size == 0) return;
        cout << "Введіть " << size << " елементів масиву:\n";
        for (int i = 0; i < size; i++)
            cin >> arr[i];
    }

    void display() const {
        if (size == 0) {
            cout << "Масив порожній.\n";
            return;
        }
        cout << "Масив: ";
        for (int i = 0; i < size; i++)
            cout << arr[i] << " ";
        cout << endl;
    }

    void addElement(long value) {
        long* temp = new long[size + 1];
        for (int i = 0; i < size; i++)
            temp[i] = arr[i];
        temp[size] = value;
        delete[] arr;
        arr = temp;
        size++;
    }

    void removeByValue(long value) {
        int index = -1;
        for (int i = 0; i < size; i++) {
            if (arr[i] == value) {
                index = i;
                break;
            }
        }
        if (index == -1) {
            cout << "Елемент " << value << " не знайдено.\n";
            return;
        }

        long* temp = new long[size - 1];
        for (int i = 0, j = 0; i < size; i++) {
            if (i != index) temp[j++] = arr[i];
        }
        delete[] arr;
        arr = temp;
        size--;
        cout << "Елемент " << value << " видалено.\n";
    }

    void removeByIndex(int index) {
        if (index < 0 || index >= size) {
            cout << "Неправильний індекс.\n";
            return;
        }
        long* temp = new long[size - 1];
        for (int i = 0, j = 0; i < size; i++) {
            if (i != index) temp[j++] = arr[i];
        }
        delete[] arr;
        arr = temp;
        size--;
        cout << "Елемент за індексом " << index << " видалено.\n";
    }

    void sort(bool ascending = true) {
        if (size <= 1) return;
        for (int i = 0; i < size - 1; i++) {
            for (int j = 0; j < size - i - 1; j++) {
                if ((ascending && arr[j] > arr[j + 1]) || (!ascending && arr[j] < arr[j + 1])) {
                    swap(arr[j], arr[j + 1]);
                }
            }
        }
    }

    long min() const {
        if (size == 0) {
            cout << "Масив порожній.\n";
            return 0;
        }
        long minVal = arr[0];
        for (int i = 1; i < size; i++)
            if (arr[i] < minVal) minVal = arr[i];
        return minVal;
    }

    long max() const {
        if (size == 0) {
            cout << "Масив порожній.\n";
            return 0;
        }
        long maxVal = arr[0];
        for (int i = 1; i < size; i++)
            if (arr[i] > maxVal) maxVal = arr[i];
        return maxVal;
    }

    double average() const {
        if (size == 0) return 0.0;
        long sum = 0;
        for (int i = 0; i < size; i++)
            sum += arr[i];
        return static_cast<double>(sum) / size;
    }

    int getSize() const {
        return size;
    }
};

int main() {
    Array a(5);
    a.display();

    a.fillRandom(1, 50);
    a.display();

    a.addElement(99);
    a.display();

    a.removeByValue(99);
    a.display();

    a.sort(true);
    a.display();

    cout << "Мінімум: " << a.min() << endl;
    cout << "Максимум: " << a.max() << endl;
    cout << "Середнє: " << a.average() << endl;

    Array b = a;
    b.display();

    return 0;
}
