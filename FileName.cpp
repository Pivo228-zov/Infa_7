#include <iostream>
#include <string>
#include <locale>

using namespace std;


struct Product {
    string name;
    int quantity;
    double price;
    string date;
};

// Функция для проверки, хранится ли товар больше месяца
bool isStoredMoreThanMonth(string nD, string sD) {
    int sM = stoi(sD.substr(3, 2));
    int sY = stoi(sD.substr(6, 4));
    int nM = stoi(nD.substr(3, 2));
    int nY = stoi(nD.substr(6, 4));

    // Вычисляем разницу в месяцах
    int R = (nY - sY) * 12 + (nM - sM);

    return R > 0;
}

int main() {
    setlocale(LC_ALL, "rus");
    const int N = 2; // Количество товаров
    Product products[N];

    // Ввод данных о товарах
    cout << "Введите данные о " << N << " товарах:\n";
    for (int i = 0; i < N; i++) {
        cout << "\nТовар " << i + 1 << ":\n";
        cout << "Наименование: ";
        getline(cin, products[i].name);

        cout << "Количество: ";
        cin >> products[i].quantity;

        cout << "Цена за единицу: ";
        cin >> products[i].price;

        cin.ignore(); // Очистка буфера
        cout << "Дата поступления (ДД.ММ.ГГГГ): ";
        getline(cin, products[i].date);
    }

    string nD;
    cout << "\nВведите текущую дату (ДД.ММ.ГГГГ): ";
    getline(cin, nD);

    // Сортировка товаров по наименованию (алфавитный порядок)
    for (int i = 0; i < N - 1; i++) {
        for (int j = i + 1; j < N; j++) {
            if (products[i].name > products[j].name) {
                // Обмен товарами
                Product temp = products[i];
                products[i] = products[j];
                products[j] = temp;
            }
        }
    }

    // Вывод товаров, которые хранятся больше месяца и стоят больше 100000 руб.
    cout << "\n";
    cout << "Товары, хранящиеся больше месяца и стоимостью > 100000 руб\n";
    cout << "\n";

    bool found = false;
    for (int i = 0; i < N; i++) {
        double z = products[i].price;

        if (z > 100000 && isStoredMoreThanMonth(nD, products[i].date)) {
            cout << "\nНаименование: " << products[i].name << endl;
            cout << "Количество: " << products[i].quantity << " шт." << endl;
            cout << "Цена за единицу: " << products[i].price << " руб." << endl;
            cout << "Общая стоимость: " << z << " руб." << endl;
            cout << "Дата поступления: " << products[i].date << endl;
            cout << "\n";
            found = true;
        }
    }
    return 0;
}