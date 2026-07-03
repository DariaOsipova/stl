#include <iostream>
#include <vector>
#include <list>
#include <chrono>
#include <algorithm>
#include <numeric>

using namespace std;
using namespace chrono;

// Шаблон функции для вывода элементов вектора
// любого типа на консоль
template<typename T>
void printVector(const vector<T>& v) {
    for (const auto& element : v) {
        cout << element << " ";
    }
    cout << endl;
}

// Структура ФИО
struct  FIO
{
    string last_name, name, midle_name;
};

// Переопределим оператор "<<" для вывода на консоль
// объектов структуры FIO 
ostream& operator<<(ostream& os, const FIO& fio)
{
    os << "\r" + fio.last_name + " " + fio.name + " " + fio.midle_name + "\n";
    return os;
}

int main() {
    setlocale(0, "");
    // 1. Объявление вектора целых чисел
    //  и инициализация его несколькими элементами.
    vector<int> myVector = { 5, 2, 8, 1, 9 };

    // 2. Вывод элементов вектора целых чисел.
    cout << "Элементы вектора целых чисел: ";
    printVector(myVector);

    // 3. Удаление последнего элемента вектора.
    myVector.pop_back(); // Удаляем последний элемент
    cout << "Вектор, после удаления последнего элемента: ";
    printVector(myVector);

    // 4. Удаление первого элемента вектора.
    if (!myVector.empty()) {
        myVector.erase(myVector.begin());           // Удаляем первый элемент
        cout << "Вектор, после удаления последнего элемента: ";
        printVector(myVector);
    }
    else {
        cout << "Удалять нечего!" << endl;
    }

    // 5. Определение времени, которое расходуется на разные операции
    // на примере создания вектора и добавления к нему новых элементов.
    // Определение размера size и вместимости capacity вектора

    // самостоятельно попробуйте поизмерять продолжительность разных
    // операций над разными контейнерами!

    // Перед созданием вектора определим текущее время
    auto start = high_resolution_clock::now();  // Замеряем время начала операции
    vector<int> vec1;
    auto stop = high_resolution_clock::now();   // Замеряем время окончания операции
    // Определим время, за которое выполнилось создание вектора
    auto duration = duration_cast<nanoseconds>(stop - start); // Можно и microseconds
    cout << "Продолжительность операции по созданию вектора: " << duration.count() << " наносекунд" << endl;
    cout << "Размер вектора: " << vec1.size() << endl;
    cout << "Вместимость вектора: " << vec1.capacity() << "\n\n";

    // Добавим в этот вектор еще много элементов и будем отслеживать
    // время, которое уходит на 1 операцию, размер и вместимость
    // Определим моменты, на которых время добавления возрастает

    for (int a = 1; a < 50; a++)
    {
        start = high_resolution_clock::now();  // Замеряем время начала операции
        vec1.push_back(a);
        stop = high_resolution_clock::now();   // Замеряем время окончания операции
        // Определим время, за которое выполнилось добавление элемента в конец вектора
        duration = duration_cast<nanoseconds>(stop - start); // Можно и microseconds
        cout << "Продолжительность операции по добавлению элемента: " << duration.count() << " наносекунд" << endl;
        cout << "Размер вектора: " << vec1.size() << endl;
        cout << "Вместимость вектора: " << vec1.capacity() << "\n\n";
    }

    // 6. Создадим вектор строк
    vector<string> vec2 = { "яблоко", "банан", "апельсин", "киви", "груша", "виноград" };

    // Вывод элементов вектора строк
    // да, да - используем туже функцию
    printVector(vec2);

    // Проход по вектору с использованием итератора
    cout << "Элементы вектора: ";
    for (auto it = vec2.begin(); it != vec2.end(); ++it) {
        cout << *it << " "; //тут мы разыменовываем итератор
    }
    cout << endl;

    // 7. Попробуем простейшие алгоритмы

    // Определение суммы элементов вектора
    cout << "Сумма элементов вектора: " << accumulate(myVector.begin(), myVector.end(), 0) << endl;

    // Сортировка векторов
    sort(vec1.begin(), vec1.end());
    printVector(vec1);

    sort(vec2.begin(), vec2.end());
    printVector(vec2);

    // 8. Создадим вектор структур ФИО
    vector<FIO> vec3{ {"Иванов","Иван","Андреевич"},
    {"Рымкина","Юлия","Степановна"},
    {"Ложкин","Борис","Сергеевич"},
    {"Кудрин","Тимофей","Аркадьевич"},
    {"Завьялова","Ольга","Васильевна"},
    {"Иванов","Аркадий","Захарович"},
    {"Яшин","Евгений","Михайлович"},
    {"Ложкин","Макар","Юрьевич"},
    {"Иванов","Иван","Борисович"},
    {"Матвеев","Алексей","Денисович"}, };

    // Отсортируем этот вектор по фамилии, используя
    // лямбда-функцию
    sort(vec3.begin(), vec3.end(), [](const FIO& a, const FIO& b) {return a.last_name < b.last_name; });
    printVector(vec3);

    return 0;
}