#include <iostream>
#include <vector>
#include <fstream>
#include <string>
using namespace std;

struct Coord {
    int x;
    int y;
};

class Rectangle {
private:
    int width;
    int height;
    char symbol;
    Coord position;

public:
    Rectangle() {
        width = 5;
        height = 3;
        symbol = '#';
        position = { 0,0 };
    }


    Rectangle(int size) {
        if (size <= 0) size = 1;
        width = height = size;
        symbol = '#';
        position = { 0,0 };
    }


    Rectangle(int w, int h) {
        width = (w > 0) ? w : 1;
        height = (h > 0) ? h : 1;
        symbol = '#';
        position = { 0,0 };
    }


    void Print() {

        if (width <= 0 || height <= 0) {
            cout << "Некоректні розміри\n";
            return;
        }

        for (int i = 0; i < position.y; i++)
            cout << endl;

        for (int i = 0; i < height; i++) {

            for (int j = 0; j < position.x; j++)
                cout << " ";

            for (int j = 0; j < width; j++)
                cout << symbol;

            cout << endl;
        }
    }


    void Resize(int dh, int dw) {

        if (width + dw <= 0 || height + dh <= 0) {
            cout << "Помилка зміни розміру\n";
            return;
        }

        width += dw;
        height += dh;
    }


    void Move(int dx, int dy) {

        if (position.x + dx < 0 || position.y + dy < 0) {
            cout << "Некоректні координати\n";
            return;
        }

        position.x += dx;
        position.y += dy;
    }
};


class Student {
private:
    string name;
    int age;
    vector<int> marks;
    double average;

    void SetAverageMark() {
        if (marks.size() == 0) {
            average = 0;
            return;
        }

        int sum = 0;

        for (int m : marks)
            sum += m;

        average = (double)sum / marks.size();
    }

public:


    Student() {
        name = "Unknown";
        age = 0;
        average = 0;
    }


    Student(const char* name, int age) {
        this->name = name;
        this->age = age;
        average = 0;
    }


    ~Student() {
        marks.clear();
    }

    void AddMark(int mark) {

        if (mark < 0 || mark > 12) {
            cout << "Некоректна оцінка\n";
            return;
        }

        marks.push_back(mark);
        SetAverageMark();
    }

    void Print() {

        cout << "\nStudent: " << name << endl;
        cout << "Age: " << age << endl;

        cout << "Marks: ";
        for (int m : marks)
            cout << m << " ";

        cout << "\nAverage: " << average << endl;
    }

    void Save(string filename) {

        ofstream file(filename);

        if (!file.is_open())
            return;

        file << name << endl;
        file << age << endl;
        file << marks.size() << endl;

        for (int m : marks)
            file << m << " ";

        file.close();
    }

    void Load(string filename) {

        ifstream file(filename);

        if (!file.is_open())
            return;

        int count;

        getline(file, name);
        file >> age;
        file >> count;

        marks.clear();

        for (int i = 0; i < count; i++) {
            int m;
            file >> m;
            marks.push_back(m);
        }

        file.close();

        SetAverageMark();
    }


    string GetName() { return name; }
    int GetAge() { return age; }
    double GetAverage() { return average; }


    void SetName(string n) { name = n; }
    void SetAge(int a) { age = a; }
};


int main() {

    cout << "=== RECTANGLE TEST ===\n";

    Rectangle r(6, 4);
    r.Print();

    cout << "\nMove rectangle\n";
    r.Move(5, 2);
    r.Print();

    cout << "\nResize rectangle\n";
    r.Resize(2, 3);
    r.Print();


    cout << "\n=== STUDENT TEST ===\n";

    Student s("Roma", 17);

    s.AddMark(10);
    s.AddMark(12);
    s.AddMark(8);

    s.Print();

    s.Save("student.txt");

    Student s2;
    s2.Load("student.txt");

    cout << "\nLoaded student:\n";
    s2.Print();

}