//встеча 9
﻿#include <iostream>
#include <stdexcept>
#include <string>
#include <sstream> // для преобразования в char*
#include <cstring> // для strcpy

using namespace std;

class Array {
private:
    int* data;
    int size;

public:
    // Конструкторы
    Array(int size) : size(size) {
        if (size <= 0) {
            throw invalid_argument("Size must be positive.");
        }
        data = new int[size](); 
    }

    Array(const Array& other) : size(other.size) {
        data = new int[size];
        for (int i = 0; i < size; ++i) {
            data[i] = other.data[i];
        }
    }

    // Деструктор
    ~Array() {
        delete[] data;
    }

    // Оператор присваивания
    Array& operator=(const Array& other) {
        if (this != &other) {
            if (size != other.size) { 
                delete[] data;
                size = other.size;
                data = new int[size];
            }
            for (int i = 0; i < size; ++i) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }


    // Геттер размера
    int getSize() const {
        return size;
    }

    // Перегрузка оператора [] 
    int& operator[](int index) {
        if (index < 0 || index >= size) {
            throw out_of_range("Index out of range.");
        }
        return data[index];
    }

    // Перегрузка оператора []
    const int& operator[](int index) const {
        if (index < 0 || index >= size) {
            throw out_of_range("Index out of range.");
        }
        return data[index];
    }

    // Перегрузка оператора ()
    void operator()(int increment) {
        for (int i = 0; i < size; ++i) {
            data[i] += increment;
        }
    }

    // Перегрузка оператора преобразования к int 
    operator int() const {
        int sum = 0;
        for (int i = 0; i < size; ++i) {
            sum += data[i];
        }
        return sum;
    }

    // Перегрузка оператора преобразования к char* 
    operator char* () const {
        stringstream ss;
        for (int i = 0; i < size; ++i) {
            ss << data[i] << " "; 
        }
        string str = ss.str();
        char* result = new char[str.length() + 1]; 
        strcpy(result, str.c_str()); 
        return result;
    }
};

int main() {
    try {
        Array arr(5);
        for (int i = 0; i < arr.getSize(); ++i) {
            arr[i] = i * 2;
        }

        cout << "Element at index 2: " << arr[2] << endl;

        arr(5);
        cout << "Sum of elements: " << static_cast<int>(arr) << endl; 

        char* str = static_cast<char*>(arr); 
        cout << "Array elements as string: " << str << endl;
        delete[] str; 

        const Array constArr(3);
        cout << "Const array element at 0: " << constArr[0] << endl; 

        Array arr2 = arr; 
        cout << "arr2[0] after copy: " << arr2[0] << endl;

        arr2[0] = 100;
        cout << "arr[0] after modifying arr2: " << arr[0] << endl;

        Array arr3(2);
        arr3 = arr; 
        cout << "arr3[0] after assignment: " << arr3[0] << endl;


    }
    catch (const exception& e) {
        cerr << "Exception: " << e.what() << endl;
    }

    return 0;
}

﻿#include <iostream>
#include <string>
#include <stdexcept>
#include <sstream>
#include <algorithm>
#include <set>
#include <cmath>

using namespace std;

class var {
private:
    enum class Type {
        INT,
        DOUBLE,
        STRING,
        EMPTY
    };

    Type type;
    union {
        int intValue;
        double doubleValue;
        string stringValue;
    };


    int toInt() const {
        if (type == Type::INT) return intValue;
        if (type == Type::DOUBLE) return static_cast<int>(doubleValue);
        if (type == Type::STRING) {
            try {
                return stoi(stringValue);
            }
            catch (const std::invalid_argument& e) {
                return 0;
            }
            catch (const std::out_of_range& e) {
                return (intValue >= 0) ? INT_MAX : INT_MIN;
            }
        }
        return 0;
    }

    double toDouble() const {
        if (type == Type::INT) return static_cast<double>(intValue);
        if (type == Type::DOUBLE) return doubleValue;
        if (type == Type::STRING) {
            try {
                return stod(stringValue);
            }
            catch (const std::invalid_argument& e) {
                return 0.0;
            }
            catch (const std::out_of_range& e) {
                return (double)(doubleValue >= 0.0) ? DBL_MAX : DBL_MIN;
            }
        }
        return 0.0;
    }

    string toString() const {
        if (type == Type::INT) return to_string(intValue);
        if (type == Type::DOUBLE) return to_string(doubleValue);
        if (type == Type::STRING) return stringValue;
        return "";
    }

    void cleanUp() {
        if (type == Type::STRING) {
            stringValue.~basic_string();
        }
    }

public:
    // Конструкторы
    var() : type(Type::EMPTY) {}
    var(int value) : type(Type::INT), intValue(value) {}
    var(double value) : type(Type::DOUBLE), doubleValue(value) {}
    var(const string& value) : type(Type::STRING), stringValue(value) {}

    // Деструктор
    ~var() {
        cleanUp();
    }

    // Оператор присваивания
    var& operator=(const var& other) {
        if (this != &other) {
            cleanUp();
            type = other.type;
            switch (type) {
            case Type::INT:
                intValue = other.intValue;
                break;
            case Type::DOUBLE:
                doubleValue = other.doubleValue;
                break;
            case Type::STRING:
                new (&stringValue) string(other.stringValue);
                break;
            case Type::EMPTY:
                break;
            }
        }
        return *this;
    }

    var& operator=(int value) {
        cleanUp();
        type = Type::INT;
        intValue = value;
        return *this;
    }

    var& operator=(double value) {
        cleanUp();
        type = Type::DOUBLE;
        doubleValue = value;
        return *this;
    }

    var& operator=(const string& value) {
        cleanUp();
        type = Type::STRING;
        new (&stringValue) string(value);
        return *this;
    }

    // Арифметические операторы 
    var operator+(const var& other) const {
        var result;
        if (type == Type::INT) {
            if (other.type == Type::INT) {
                result = intValue + other.intValue;
            }
            else if (other.type == Type::DOUBLE) {
                result = double(intValue) + other.doubleValue;
            }
            else if (other.type == Type::STRING) {
                result = toString() + other.toString();
            }
        }
        else if (type == Type::DOUBLE) {
            if (other.type == Type::INT) {
                result = doubleValue + double(other.intValue);
            }
            else if (other.type == Type::DOUBLE) {
                result = doubleValue + other.doubleValue;
            }
            else if (other.type == Type::STRING) {
                result = toString() + other.toString();
            }
        }
        else if (type == Type::STRING) {
            result = stringValue + other.toString();
        }
        return result;
    }

    var operator-(const var& other) const {
        var result;
        if (type == Type::INT) {
            if (other.type == Type::INT) {
                result = intValue - other.intValue;
            }
            else if (other.type == Type::DOUBLE) {
                result = double(intValue) - other.doubleValue;
            }
        }
        else if (type == Type::DOUBLE) {
            if (other.type == Type::INT) {
                result = doubleValue - double(other.intValue);
            }
            else if (other.type == Type::DOUBLE) {
                result = doubleValue - other.doubleValue;
            }
        }
        return result;
    }

    var operator*(const var& other) const {
        var result;
        if (type == Type::INT) {
            if (other.type == Type::INT) {
                result = intValue * other.intValue;
            }
            else if (other.type == Type::DOUBLE) {
                result = double(intValue) * other.doubleValue;
            }
            else if (other.type == Type::STRING) {
                string intersection = "";
                set<char> commonChars;
                for (char c1 : toString()) {
                    for (char c2 : other.toString()) {
                        if (c1 == c2 && commonChars.find(c1) == commonChars.end()) {
                            intersection += c1;
                            commonChars.insert(c1);
                            break;
                        }
                    }
                }
                result = intersection;
            }
        }
        else if (type == Type::DOUBLE) {
            if (other.type == Type::INT) {
                result = doubleValue * double(other.intValue);
            }
            else if (other.type == Type::DOUBLE) {
                result = doubleValue * other.doubleValue;
            }
        }
        else if (type == Type::STRING) {
            if (other.type == Type::STRING) {
                string intersection = "";
                set<char> commonChars;
                for (char c1 : toString()) {
                    for (char c2 : other.toString()) {
                        if (c1 == c2 && commonChars.find(c1) == commonChars.end()) {
                            intersection += c1;
                            commonChars.insert(c1);
                            break;
                        }
                    }
                }
                result = intersection;
            }
        }
        return result;
    }

    var operator/(const var& other) const {
        var result;
        if (type == Type::INT) {
            if (other.type == Type::INT) {
                if (other.intValue == 0) {
                    throw runtime_error("Division by zero");
                }
                result = intValue / other.intValue;
            }
            else if (other.type == Type::DOUBLE) {
                if (other.doubleValue == 0.0) {
                    throw runtime_error("Division by zero");
                }
                result = double(intValue) / other.doubleValue;
            }
        }
        else if (type == Type::DOUBLE) {
            if (other.type == Type::INT) {
                if (other.intValue == 0) {
                    throw runtime_error("Division by zero");
                }
                result = doubleValue / double(other.intValue);
            }
            else if (other.type == Type::DOUBLE) {
                if (other.doubleValue == 0.0) {
                    throw runtime_error("Division by zero");
                }
                result = doubleValue / other.doubleValue;
            }
        }
        else if (type == Type::STRING && other.type == Type::STRING) {
            string difference = "";
            for (char c1 : toString()) {
                bool found = false;
                for (char c2 : other.toString()) {
                    if (c1 == c2) {
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    difference += c1;
                }
            }
            result = difference;
        }
        return result;
    }

    var& operator+=(const var& other) {
        *this = *this + other;
        return *this;
    }

    var& operator-=(const var& other) {
        *this = *this - other;
        return *this;
    }

    var& operator*=(const var& other) {
        *this = *this * other;
        return *this;
    }

    var& operator/=(const var& other) {
        *this = *this / other;
        return *this;
    }


    // Операторы сравнения 
    bool operator<(const var& other) const {
        if (type == Type::INT) {
            return toDouble() < other.toDouble();
        }
        else if (type == Type::DOUBLE) {
            return doubleValue < other.toDouble();
        }
        else if (type == Type::STRING) {
            return toString() < other.toString();
        }
        return false;
    }

    bool operator>(const var& other) const {
        if (type == Type::INT) {
            return toDouble() > other.toDouble();
        }
        else if (type == Type::DOUBLE) {
            return doubleValue > other.toDouble();
        }
        else if (type == Type::STRING) {
            return toString() > other.toString();
        }
        return false;
    }

    bool operator<=(const var& other) const {
        return !(*this > other);
    }

    bool operator>=(const var& other) const {
        return !(*this < other);
    }

    bool operator==(const var& other) const {
        if (type == Type::INT) {
            return toDouble() == other.toDouble();
        }
        else if (type == Type::DOUBLE) {
            return doubleValue == other.toDouble();
        }
        else if (type == Type::STRING) {
            return toString() == other.toString();
        }
        return false;
    }

    bool operator!=(const var& other) const {
        return !(*this == other);
    }

    // Преобразования типов 
    operator int() const {
        return toInt();
    }

    operator double() const {
        return toDouble();
    }

    operator const char* () const {
        return toString().c_str();
    }

    // Методы для отладки и вывода
    void show() const {
        if (type == Type::INT) {
            cout << "Int: " << intValue << endl;
        }
        else if (type == Type::DOUBLE) {
            cout << "Double: " << doubleValue << endl;
        }
        else if (type == Type::STRING) {
            cout << "String: " << stringValue << endl;
        }
        else {
            cout << "Empty var" << endl;
        }
    }
};

int main() {
    var a = 15;
    var b = "Hello";
    var c = 7.8;
    var d = "50";

    b = a + d;  // String
    c = b + a;  // String

    cout << "a: "; a.show();
    cout << "b: "; b.show();
    cout << "c: "; c.show();

    if (a == b) cout << "Equal\n";
    else cout << "Not Equal\n";

    var e = "Microsoft";
    var f = "Windows";
    var g = e * f;
    cout << "g (intersection): "; g.show();

    var h = e / f;
    cout << "h (difference): "; h.show();

    var i = 10, j = "120", k;
    k = i + j;
    cout << "k (10 + \"120\"): "; k.show();

    k = j + i;
    cout << "k (\"120\" + 10): "; k.show();

    var l = 5.5;
    var m = 2;
    var n = l / m;
    cout << "n (5.5 / 2): "; n.show();

    var o = 10;
    var p = 0;
    try {
        var q = o / p;
        cout << "q: "; q.show();
    }
    catch (const std::runtime_error& error) {
        cerr << "Exception: " << error.what() << endl;
    }

    var r = 10;
    var s = "abc";

    var t = r + s;
    cout << "t (10 + \"abc\") : "; t.show();

    var u = 5.0;
    var v = 2;
    var w = u * v;

    cout << "w(5.0 * 2): "; w.show();

    return 0;
}
//встеча 10
﻿#include <iostream>
#include <cmath>  
#include <sstream>

using namespace std;

class Complex {
private:
    double real;
    double imaginary;

public:
    // Конструкторы
    Complex() : real(0.0), imaginary(0.0) {}
    Complex(double real) : real(real), imaginary(0.0) {}
    Complex(double real, double imaginary) : real(real), imaginary(imaginary) {}
    Complex(const Complex& other) : real(other.real), imaginary(other.imaginary) {} // Конструктор копирования

    // Геттеры
    double getReal() const { return real; }
    double getImaginary() const { return imaginary; }

    // Сеттеры
    void setReal(double real) { this->real = real; }
    void setImaginary(double imaginary) { this->imaginary = imaginary; }

    // Перегрузка оператора << 
    friend ostream& operator<<(ostream& os, const Complex& c) {
        os << "(" << c.real << (c.imaginary >= 0 ? "+" : "") << c.imaginary << "i)";
        return os;
    }

    // Перегрузка оператора >> 
    friend istream& operator>>(istream& is, Complex& c) {
        char dummy; 
        is >> dummy >> c.real >> dummy >> c.imaginary >> dummy; 
        return is;
    }

    // Перегрузка оператора + 
    Complex operator+(const Complex& other) const {
        return Complex(real + other.real, imaginary + other.imaginary);
    }

    // Перегрузка оператора - 
    Complex operator-(const Complex& other) const {
        return Complex(real - other.real, imaginary - other.imaginary);
    }

    // Перегрузка оператора == 
    bool operator==(const Complex& other) const {
        return (abs(real - other.real) < 1e-9) && (abs(imaginary - other.imaginary) < 1e-9);  
    }

    // Перегрузка оператора != 
    bool operator!=(const Complex& other) const {
        return !(*this == other);
    }

    // Перегрузка оператора () 
    double operator()() const {
        return sqrt(real * real + imaginary * imaginary);
    }
};


int main() {
    Complex c1(2.0, 3.0);
    Complex c2(1.0, -1.0);
    Complex c3;

    cout << "c1 = " << c1 << endl;
    cout << "c2 = " << c2 << endl;

    c3 = c1 + c2;
    cout << "c1 + c2 = " << c3 << endl;

    c3 = c1 - c2;
    cout << "c1 - c2 = " << c3 << endl;

    cout << "|c1| = " << c1() << endl;

    if (c1 == Complex(2.0, 3.0)) {
        cout << "c1 == (2+3i)" << endl;
    }

    if (c1 != c2) {
        cout << "c1 != c2" << endl;
    }

    cout << "Enter a complex number (real,imaginary): ";
    cin >> c3;
    cout << "You entered: " << c3 << endl;

    Complex c4(2.0, 0.0);
    Complex c5(2.0, 0.00000000001);
    if (c4 == c5) {
        cout << "c4 == c5 (с учетом погрешности)" << endl;
    }

    return 0;
}

﻿#include <iostream>
#include <stdexcept> // для исключений
#include <sstream> // для перегрузки >> и <<
#include <iomanip>  // для setfill, setw

using namespace std;

class Time {
private:
    int hours;
    int minutes;
    int seconds;

    // Нормализация времени (вспомогательная функция)
    void normalize() {
        if (seconds >= 60) {
            minutes += seconds / 60;
            seconds %= 60;
        }
        if (seconds < 0) {
            minutes -= abs(seconds) / 60 + 1;
            seconds = 60 - abs(seconds) % 60;
        }

        if (minutes >= 60) {
            hours += minutes / 60;
            minutes %= 60;
        }

        if (minutes < 0) {
            hours -= abs(minutes) / 60 + 1;
            minutes = 60 - abs(minutes) % 60;
        }

        if (hours >= 24) {
            hours %= 24;
        }

        if (hours < 0) {
            hours = 24 - abs(hours) % 24;
        }
    }

public:
    // Конструкторы
    Time() : hours(0), minutes(0), seconds(0) {}
    Time(int hours, int minutes, int seconds) : hours(hours), minutes(minutes), seconds(seconds) {
        normalize();
    }
    Time(const Time& other) : hours(other.hours), minutes(other.minutes), seconds(other.seconds) {}

    // Геттеры
    int getHours() const { return hours; }
    int getMinutes() const { return minutes; }
    int getSeconds() const { return seconds; }

    // Сеттеры
    void setHours(int hours) { this->hours = hours; normalize(); }
    void setMinutes(int minutes) { this->minutes = minutes; normalize(); }
    void setSeconds(int seconds) { this->seconds = seconds; normalize(); }


    // Функция приращения времени (добавление 1 секунды)
    void incrementSecond() {
        seconds++;
        normalize();
    }

    // Перегрузка оператора << (вывод в поток) - дружественная функция
    friend ostream& operator<<(ostream& os, const Time& t) {
        os << setw(2) << setfill('0') << t.hours << ":"
            << setw(2) << setfill('0') << t.minutes << ":"
            << setw(2) << setfill('0') << t.seconds;
        return os;
    }

    // Перегрузка оператора >> (ввод из потока) - дружественная функция
    friend istream& operator>>(istream& is, Time& t) {
        char dummy;  // Для обработки двоеточий
        is >> t.hours >> dummy >> t.minutes >> dummy >> t.seconds;  // Формат: hh:mm:ss
        t.normalize();
        return is;
    }


    // Перегрузка оператора ++ (префиксный) - обычная перегрузка
    Time& operator++() { // ++t
        incrementSecond();
        return *this;
    }

    // Перегрузка оператора ++ (постфиксный) - обычная перегрузка
    Time operator++(int) { // t++
        Time old = *this;
        incrementSecond();
        return old;
    }

    // Перегрузка оператора -- (префиксный) - обычная перегрузка
    Time& operator--() { // --t
        seconds--;
        normalize();
        return *this;
    }

    // Перегрузка оператора -- (постфиксный) - обычная перегрузка
    Time operator--(int) { // t--
        Time old = *this;
        seconds--;
        normalize();
        return old;
    }

    // Перегрузка оператора != (неравенство) - обычная перегрузка
    bool operator!=(const Time& other) const {
        return hours != other.hours || minutes != other.minutes || seconds != other.seconds;
    }

    // Перегрузка оператора == (равенство) - обычная перегрузка
    bool operator==(const Time& other) const {
        return hours == other.hours && minutes == other.minutes && seconds == other.seconds;
    }

    // Перегрузка оператора > (больше) - обычная перегрузка
    bool operator>(const Time& other) const {
        if (hours != other.hours) {
            return hours > other.hours;
        }
        if (minutes != other.minutes) {
            return minutes > other.minutes;
        }
        return seconds > other.seconds;
    }

    // Перегрузка оператора < (меньше) - обычная перегрузка
    bool operator<(const Time& other) const {
        return other > *this; // Используем перегрузку >
    }

    // Перегрузка оператора <= (меньше или равно) - обычная перегрузка
    bool operator<=(const Time& other) const {
        return !(*this > other); // Используем перегрузку >
    }

    // Перегрузка оператора >= (больше или равно) - обычная перегрузка
    bool operator>=(const Time& other) const {
        return !(*this < other); // Используем перегрузку <
    }

    // Перегрузка оператора = (присваивание) - обычная перегрузка
    Time& operator=(const Time& other) {
        if (this != &other) {
            hours = other.hours;
            minutes = other.minutes;
            seconds = other.seconds;
        }
        return *this;
    }

    // Перегрузка оператора += (прибавление времени) - обычная перегрузка
    Time& operator+=(const Time& other) {
        hours += other.hours;
        minutes += other.minutes;
        seconds += other.seconds;
        normalize();
        return *this;
    }

    // Перегрузка оператора -= (вычитание времени) - обычная перегрузка
    Time& operator-=(const Time& other) {
        hours -= other.hours;
        minutes -= other.minutes;
        seconds -= other.seconds;
        normalize();
        return *this;
    }

    // Перегрузка оператора () (возвращает общее количество секунд) - обычная перегрузка
    long long operator()() const {
        return hours * 3600LL + minutes * 60LL + seconds;  // long long для больших значений
    }
};

int main() {
    Time t1(10, 30, 45);
    Time t2(0, 15, 10);
    Time t3;

    cout << "t1: " << t1 << endl;
    cout << "t2: " << t2 << endl;

    t3 = t1 + t2; // Не будет работать, + не перегружен
    cout << "t1 + t2 (not defined): " << t3 << endl;

    t1++; // Постфиксный ++
    cout << "t1++: " << t1 << endl;

    ++t2; // Префиксный ++
    cout << "++t2: " << t2 << endl;

    --t1; // Префиксный --
    cout << "--t1: " << t1 << endl;

    t2--; // Постфиксный --
    cout << "t2--: " << t2 << endl;

    if (t1 == t2) {
        cout << "t1 == t2" << endl;
    }
    else {
        cout << "t1 != t2" << endl;
    }

    if (t1 > t2) {
        cout << "t1 > t2" << endl;
    }

    if (t2 < t1) {
        cout << "t2 < t1" << endl;
    }

    cout << "Enter time (hh:mm:ss): ";
    cin >> t3;
    cout << "You entered: " << t3 << endl;

    t3 = t1;
    cout << "t3 = t1: " << t3 << endl;

    t3 += Time(1, 1, 1);
    cout << "t3 += 01:01:01: " << t3 << endl;

    t3 -= Time(0, 30, 0);
    cout << "t3 -= 00:30:00: " << t3 << endl;

    cout << "Total seconds in t3: " << t3() << endl;

    return 0;
}
