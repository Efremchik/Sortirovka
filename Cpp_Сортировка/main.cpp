#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

struct Object {
    int type;
    int colour;
    double square;
    double perimeter;
    vector<int> coordinates;
};

int main() {
    ifstream file("input_2500.bin", ios::binary);
    if (!file) {
        cout << "File error\n";
        return 1;
    }
    int count;
    file.read((char*)&count, sizeof(int));
    vector<Object> objects;
    for (int i = 0; i < count; i++) {
        Object obj;
        // type
        file.read((char*)&obj.type, sizeof(int));
        // colour
        file.read((char*)&obj.colour, sizeof(int));
        // square
        file.read((char*)&obj.square, sizeof(double));
        // perimeter
        file.read((char*)&obj.perimeter, sizeof(double));
        // количество координат
        int coordCount;
        file.read((char*)&coordCount, sizeof(int));
        // сами координаты
        obj.coordinates.resize(coordCount);
        file.read(
            (char*)obj.coordinates.data(),
            coordCount * sizeof(int)
        );
        objects.push_back(obj);
    }

    file.close();

    // проверка
    for (auto& obj : objects) {
        cout << "Type: " << obj.type << endl;
        cout << "Colour: " << obj.colour << endl;
        cout << "Square: " << obj.square << endl;
        cout << "Perimeter: " << obj.perimeter << endl;
        cout << "Coordinates: ";

        for (int x : obj.coordinates)
            cout << x << " ";
        cout << "\n\n";
    }
}