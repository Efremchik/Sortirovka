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
    int c[4] = {10, 100, 500, 2500};
    for (int i=0; i<4; i++) {
        ifstream file("/Users/konstantinefremov/Программирование/Архитектура вычислительных систем/Сортировка/input_all/input_" + to_string(c[i]) + ".bin", ios::binary);
        int count;
        file.read((char*)&count, sizeof(int));
        vector<Object> objects;
        for (int r = 0; r < count; r++) {
            Object obj;
            file.read((char*)&obj.type, sizeof(int));
            file.read((char*)&obj.colour, sizeof(int));
            file.read((char*)&obj.square, sizeof(double));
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

        int sizes;
        sizes= objects.size();
        for (int w=0; w < sizes - 1; w++) {
            for (int j=0; j < sizes - 1 - w; j++) {
                if (objects[j].square < objects[j + 1].square) {
                    swap(objects[j], objects[j + 1]);
                }
            }
        }
        // проверка
        int d=0;
        ofstream file1("/Users/konstantinefremov/Программирование/Архитектура вычислительных систем/Сортировка/Cpp_Сортировка/output_" + to_string(c[i]) + ".txt");
            for (auto& obj : objects) {
                // cout << "Type: " << obj.type << endl;
                // cout << "Colour: " << obj.colour << endl;
                // cout << "Square: " << obj.square << endl;
                // cout << "Perimeter: " << obj.perimeter << endl;
                // cout << "Coordinates: ";
                // for (int x : obj.coordinates)
                //     cout << x << " ";
                // cout << "\n\n";
                d++;
                file1 << obj.type << " " << obj.colour << " " << obj.square << " " << "\n";
        }
        file1.close();

        cout << "---------------------------------------------------------------------";
        cout << d << endl;
    }
}