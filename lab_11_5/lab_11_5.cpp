#include <iostream>
#include <fstream>
#include <cstring>
#include <string>
#include <iomanip>
#include <Windows.h>

using namespace std;



struct Manufacturer {
    char name[50];
    char address[100];
};

struct Product {
    char name[50];
    double price;
    int batchSize;
};

struct Warehouse {
    char deliveryDate[20];
    int storageDays;
};

struct Record {
    Manufacturer manufacturer;
    Product product;
    Warehouse warehouse;
};



int GetIntInput(const char* prompt);
double GetDoubleInput(const char* prompt);

void Create(const string& fileName);
void Print(const string& fileName);
void Update(const string& fileName, int index);
void Delete(const string& fileName, int index);

void FindManufacter(const string& fileName);
Record FindLongest(const string& fileName);
Record FindLargest(const string& fileName);

void PrintHeader();
void PrintTableRow(const Record& r, int id);



int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    string fileName;
    cout << "Введіть ім'я файлу бази даних: ";
    cin >> fileName;

    int choice;
    do {
        cout << "\n=========== МЕНЮ КЕРУВАННЯ ===========";
        cout << "\n1. Додати запис          2. Друкувати таблицю";
        cout << "\n3. Редагувати (ID)       4. Видалити (ID)";
        cout << "\n5. Пошук виробника       6. Макс. зберігання";
        cout << "\n7. Макс. партія          0. Вихід";
        cout << "\n======================================\n";

        choice = GetIntInput("Ваш вибір: ");

        switch (choice) {
        case 1: Create(fileName); break;
        case 2: Print(fileName); break;
        case 3: Update(fileName, GetIntInput("Введіть ID: ")); break;
        case 4: Delete(fileName, GetIntInput("Введіть ID: ")); break;
        case 5: FindManufacter(fileName); break;
        case 6: {
            Record r = FindLongest(fileName);
            if (r.warehouse.storageDays > 0) {
                PrintHeader();
                PrintTableRow(r, 0);
                cout << string(124, '-') << endl;
            }
            else cout << "Дані відсутні.\n";
            break;
        }
        case 7: {
            Record r = FindLargest(fileName);
            if (r.product.batchSize > 0) {
                PrintHeader();
                PrintTableRow(r, 0);
                cout << string(118, '-') << endl;
            }
            else cout << "Дані відсутні.\n";
            break;
        }
        }
    } while (choice != 0);

    return 0;
}



void PrintHeader() {
    cout << "\n" << string(124, '=') << endl;
    cout << "| " << setw(3) << "#"
        << " | " << setw(18) << "Товар"
        << " | " << setw(10) << "Ціна"
        << " | " << setw(10) << "Партія"
        << " | " << setw(18) << "Виробник"
        << " | " << setw(22) << "Адреса"
        << " | " << setw(12) << "Дата"
        << " | " << setw(6) << "Термін" << " |" << endl;
    cout << string(124, '-') << endl;
}

void PrintTableRow(const Record& r, int id) {
    string displayId = (id == -1) ? "?" : to_string(id);
    cout << "| " << setw(3) << displayId
        << " | " << setw(18) << r.product.name
        << " | " << setw(10) << fixed << setprecision(2) << r.product.price
        << " | " << setw(10) << r.product.batchSize
        << " | " << setw(18) << r.manufacturer.name
        << " | " << setw(22) << r.manufacturer.address
        << " | " << setw(12) << r.warehouse.deliveryDate
        << " | " << setw(6) << r.warehouse.storageDays << " |" << endl;
}

void Create(const string& fileName) {
    ofstream file(fileName.c_str(), ios::binary | ios::app);
    if (!file) return;

    Record r;
    cin.ignore();
    cout << "Назва виробника: "; cin.getline(r.manufacturer.name, 50);
    cout << "Адреса виробника: "; cin.getline(r.manufacturer.address, 100);
    cout << "Назва товару: "; cin.getline(r.product.name, 50);
    r.product.price = GetDoubleInput("Вартість: ");
    r.product.batchSize = GetIntInput("Об'єм партії: ");
    cin.ignore();
    cout << "Дата прийняття (РРРР-ММ-ДД): "; cin.getline(r.warehouse.deliveryDate, 20);
    r.warehouse.storageDays = GetIntInput("Термін зберігання (днів): ");

    file.write((char*)&r, sizeof(Record));
    file.close();
}

void Print(const string& fileName) {
    ifstream file(fileName.c_str(), ios::binary);
    if (!file) { cout << "Файл не знайдено.\n"; return; }

    Record r;
    int i = 0;
    PrintHeader();
    while (file.read((char*)&r, sizeof(Record))) {
        PrintTableRow(r, i++);
    }
    cout << string(124, '-') << endl;
    file.close();
}

void Update(const string& fileName, int index) {
    fstream file(fileName.c_str(), ios::binary | ios::in | ios::out);
    if (!file) return;

    file.seekg(0, ios::end);
    if (index < 0 || index >= (file.tellg() / sizeof(Record))) {
        cout << "ID не знайдено!\n";
        file.close();
        return;
    }

    Record r;
    cin.ignore();
    cout << "Новий виробник: "; cin.getline(r.manufacturer.name, 50);
    cout << "Нова адреса: "; cin.getline(r.manufacturer.address, 100);
    cout << "Новий товар: "; cin.getline(r.product.name, 50);
    r.product.price = GetDoubleInput("Нова вартість: ");
    r.product.batchSize = GetIntInput("Новий об'єм: ");
    cin.ignore();
    cout << "Нова дата: "; cin.getline(r.warehouse.deliveryDate, 20);
    r.warehouse.storageDays = GetIntInput("Новий термін: ");

    file.seekp(index * sizeof(Record));
    file.write((char*)&r, sizeof(Record));
    file.close();
}

void Delete(const string& fileName, int index) {
    ifstream inFile(fileName.c_str(), ios::binary);
    if (!inFile) return;

    ofstream tempFile("temp.dat", ios::binary);
    Record r;
    int i = 0;
    bool found = false;
    while (inFile.read((char*)&r, sizeof(Record))) {
        if (i != index) tempFile.write((char*)&r, sizeof(Record));
        else found = true;
        i++;
    }
    inFile.close();
    tempFile.close();
    remove(fileName.c_str());
    rename("temp.dat", fileName.c_str());
}

void FindManufacter(const string& fileName) {
    ifstream file(fileName.c_str(), ios::binary);
    char tProd[50], tDate[20];
    cin.ignore();
    cout << "Товар: "; cin.getline(tProd, 50);
    cout << "Дата (РРРР-ММ-ДД): "; cin.getline(tDate, 20);

    Record r;
    bool found = false;
    while (file.read((char*)&r, sizeof(Record))) {
        if (strcmp(r.product.name, tProd) == 0 && strcmp(r.warehouse.deliveryDate, tDate) == 0) {
            if (!found) PrintHeader();
            PrintTableRow(r, -1);
            found = true;
        }
    }
    if (!found) cout << "Не знайдено.\n";
    else cout << string(118, '-') << endl;
    file.close();
}

Record FindLongest(const string& fileName) {
    ifstream file(fileName.c_str(), ios::binary);
    Record r, best = {};
    int maxD = -1;
    if (file) {
        while (file.read((char*)&r, sizeof(Record))) {
            if (r.warehouse.storageDays > maxD) {
                maxD = r.warehouse.storageDays;
                best = r;
            }
        }
        file.close();
    }
    return best;
}

Record FindLargest(const string& fileName) {
    ifstream file(fileName.c_str(), ios::binary);
    Record r, best = {};
    int maxB = -1;
    if (file) {
        while (file.read((char*)&r, sizeof(Record))) {
            if (r.product.batchSize > maxB) {
                maxB = r.product.batchSize;
                best = r;
            }
        }
        file.close();
    }
    return best;
}

int GetIntInput(const char* prompt) {
    int v;
    while (true) {
        cout << prompt;
        if (cin >> v) return v;
        cout << "Помилка! ";
        cin.clear();
        while (cin.get() != '\n');
    }
}

double GetDoubleInput(const char* prompt) {
    double v;
    while (true) {
        cout << prompt;
        if (cin >> v) return v;
        cout << "Помилка! ";
        cin.clear();
        while (cin.get() != '\n');
    }
}