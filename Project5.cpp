#include <iostream>
#include <cstdlib>
#include <fstream>
#include <ctime>
#include <string>
#include <sstream>
#include <iomanip>

using namespace std;

class IntArray {
private:
    int* elements;
    int length;

public:
    // Конструктор, получающий размер массива
    IntArray(int arrayDimension) {
        if (arrayDimension <= 0) {
            length = 1; // Минимальный размер
        }
        else {
            length = arrayDimension;
        }

        elements = new int[length];
        // Инициализация нулями
        for (int i = 0; i < length; i++) {
            elements[i] = 0;
        }
        cout << "Создан массив размера " << length << endl;
    }

    // Конструктор копирования
    IntArray(const IntArray& other) {
        length = other.length;
        elements = new int[length];

        for (int i = 0; i < length; i++) {
            elements[i] = other.elements[i];
        }
        cout << "Создана копия массива размера " << length << endl;
    }

    // Деструктор mod
    virtual ~IntArray() {
        delete[] elements;
        cout << "Массив размера " << length << " удален" << endl;
    }

    void display() const {
        cout << "Массив [размер: " << length << "]: ";
        for (int i = 0; i < length; i++) {
            cout << elements[i];
            if (i < length - 1) {
                cout << ", ";
            }
        }
        cout << endl;
    }

    // установка значения по индексу
    bool assignValue(int index, int value) {
        if (index < 0 || index >= length) {
            cout << "Ошибка: индекс " << index << " выходит за границы массива [0, " << length - 1 << "]!" << endl;
            return false;
        }

        // Проверка значения на принадлежность промежутку 
        if (value < -100 || value > 100) {
            cout << "Ошибка: значение " << value << " должно быть в диапазоне [-100, 100]!" << endl;
            return false;
        }

        elements[index] = value;
        cout << "Установлено значение " << value << " по индексу " << index << endl;
        return true;
    }

    // получение значения по индексу
    bool retrieveValue(int index, int& result) const {
        if (index < 0 || index >= length) {
            cout << "Ошибка: индекс " << index << " выходит за границы массива [0, " << length - 1 << "]!" << endl;
            return false;
        }

        result = elements[index];
        return true;
    }

    // Добавление значения в конец массива
    void appendValue(int value) {
        // Проверка значения на принадлежность промежутку
        if (value < -100 || value > 100) {
            cout << "Ошибка: значение " << value << " должно быть в диапазоне [-100, 100]!" << endl;
            return;
        }

        int newLength = length + 1;
        int* newElements = new int[newLength];

        for (int i = 0; i < length; i++) {
            newElements[i] = elements[i];
        }

        newElements[length] = value;

        delete[] elements;
        elements = newElements;
        length = newLength;

        cout << "Значение " << value << " добавлено в конец массива. Новый размер: " << length << endl;
    }

    // Операция сложения массивов
    IntArray addArrays(const IntArray& other) const {
        int maxLength = (length > other.length) ? length : other.length;
        IntArray resultArray(maxLength);

        for (int i = 0; i < maxLength; i++) {
            int total = 0;

            if (i < length) {
                total += elements[i];
            }

            if (i < other.length) {
                total += other.elements[i];
            }

            // Ограничиваем сумму диапазоном 
            if (total < -100) total = -100;
            if (total > 100) total = 100;

            resultArray.elements[i] = total;
        }

        cout << "Выполнено сложение массивов" << endl;
        return resultArray;
    }

    // Операция вычитания массивов
    IntArray subtractArrays(const IntArray& other) const {
        int maxLength = (length > other.length) ? length : other.length;
        IntArray resultArray(maxLength);

        for (int i = 0; i < maxLength; i++) {
            int difference = 0;

            // Берем элемент из первого массива, если индекс в пределах
            if (i < length) {
                difference += elements[i];
            }

            // Вычитаем элемент из второго массива, если индекс в пределах
            if (i < other.length) {
                difference -= other.elements[i];
            }

            // Ограничиваем разность диапазоном
            if (difference < -100) difference = -100;
            if (difference > 100) difference = 100;

            resultArray.elements[i] = difference;
        }

        cout << "Выполнено вычитание массивов" << endl;
        return resultArray;
    }

    // Получение размера массива
    int getDimension() const { return length; }

    // Получение значения для наследников mod
    int getItem(int index) const {
        if (index >= 0 && index < length) {
            return elements[index];
        }
        return 0;
    }

    // Виртуальный метод для сохранения mod
    virtual void saveToFile() {
        cout << "Базовый метод saveToFile()" << endl;
    }

    //  метод для получения даты-времени mod
protected:
    string getCurrentTimestamp() const {
        time_t currentTime = time(0);
        struct tm timeDetails;
        localtime_s(&timeDetails, &currentTime);

        char buffer[80];
        strftime(buffer, sizeof(buffer), "%Y-%m-%d_%H-%M-%S", &timeDetails);
        return string(buffer);
    }
};

// наследник для txt
class ArrTxt : public IntArray {
public:
    ArrTxt(int dimension) : IntArray(dimension) {}

    void saveToFile() override {
        string filename = getCurrentTimestamp() + ".txt";
        ofstream outputFile(filename);

        if (outputFile.is_open()) {
            outputFile << "Массив в текстовом формате\n";
            outputFile << "Размер: " << getDimension() << "\n";
            outputFile << "Элементы:\n";

            for (int i = 0; i < getDimension(); i++) {
                outputFile << "[" << i << "] = " << getItem(i) << "\n";
            }

            outputFile.close();
            cout << "Сохранено в: " << filename << endl;
        }
        else {
            cout << "Ошибка создания файла!" << endl;
        }
    }
};

// наследник для csv
class ArrCSV : public IntArray {
public:
    ArrCSV(int dimension) : IntArray(dimension) {}


    void saveToFile() override {
        string filename = getCurrentTimestamp() + ".csv";
        ofstream outputFile(filename);

        if (outputFile.is_open()) {
            outputFile << "Index;Value\n";  // CSV с разделителем ;

            for (int i = 0; i < getDimension(); i++) {
                outputFile << i << ";" << getItem(i) << "\n";
            }

            outputFile.close();
            cout << "Сохранено в: " << filename << endl;
        }
        else {
            cout << "Ошибка создания файла!" << endl;
        }
    }
};


int main() {
    setlocale(LC_ALL, "RU");
    cout << "ПЗ 5" << endl << endl;

    cout << "1.Тестирование исходного класса IntArray:" << endl;
    IntArray originalArray(3);
    originalArray.assignValue(0, 10);
    originalArray.assignValue(1, 50);
    originalArray.assignValue(2, -30);
    originalArray.display();
    cout << endl;

    // Новые классы
    cout << "2.Создание ArrTxt:" << endl;
    ArrTxt textArray(4);
    textArray.assignValue(0, 5);
    textArray.assignValue(1, 15);
    textArray.assignValue(2, -25);
    textArray.assignValue(3, 35);
    textArray.display();
    textArray.saveToFile();
    cout << endl;

    cout << "3.Создание ArrCSV:" << endl;
    ArrCSV csvData(5);
    for (int i = 0; i < 5; i++) {
        csvData.assignValue(i, (i + 1) * 10);
    }
    csvData.display();
    csvData.saveToFile();
    cout << endl;


    cout << "4.Демонстрация полиморфизма:" << endl;
    IntArray* arrayCollection[3];
    arrayCollection[0] = new ArrTxt(3);
    arrayCollection[1] = new ArrCSV(3);
    arrayCollection[2] = new ArrTxt(2);

    for (int i = 0; i < 3; i++) {
        // Используем методы базового класса
        for (int j = 0; j < arrayCollection[i]->getDimension(); j++) {
            arrayCollection[i]->assignValue(j, (j + 1) * 20);
        }

        cout << "Массив " << i + 1 << ": ";
        arrayCollection[i]->display();


        arrayCollection[i]->saveToFile();

        delete arrayCollection[i];
        cout << endl;
    }

    // Операции с массивами (из ПЗ2)
    cout << "Операции сложения и вычитания" << endl;
    ArrTxt arrayA(3);
    ArrTxt arrayB(3);

    arrayA.assignValue(0, 10);
    arrayA.assignValue(1, 20);
    arrayA.assignValue(2, 30);

    arrayB.assignValue(0, 5);
    arrayB.assignValue(1, 15);
    arrayB.assignValue(2, 25);

    cout << "Массив A: ";
    arrayA.display();
    cout << "Массив B: ";
    arrayB.display();

    IntArray sumResult = arrayA.addArrays(arrayB);
    cout << "A + B: ";
    sumResult.display();

    IntArray diffResult = arrayA.subtractArrays(arrayB);
    cout << "A - B: ";
    diffResult.display();

    return 0;
}