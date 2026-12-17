#include <fstream>
#include <vector>
#include <chrono>

using namespace std;
using namespace chrono;

struct Object {
    int type;
    int colour;
    double square;
    double perimeter;
    vector<int> coordinates;
};

string colour_all[7] = {"красный", "оранжевый", "желтый", "зеленый", "голубой", "синий", "фиолетовый"};
string obj_count[3] = {"circle", "rectangle", "triangle"};

int main() {
    ofstream file3("/Users/konstantinefremov/Программирование/Архитектура вычислительных систем/Сортировка/Cpp_Сортировка/time_cpp.txt");
    file3.close();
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
            //количество координат
            int coordCount;
            file.read((char*)&coordCount, sizeof(int));
            //сами координаты
            obj.coordinates.resize(coordCount);
            file.read(
                (char*)obj.coordinates.data(),
                coordCount * sizeof(int)
            );
            objects.push_back(obj);
        }
        file.close();

        ofstream file1("/Users/konstantinefremov/Программирование/Архитектура вычислительных систем/Сортировка/Cpp_Сортировка/output_" + to_string(c[i]) + ".txt");
        file1 << "Не сортированный\n";
        for (auto& obj : objects) {
            file1 << "{'type': '" << obj_count[obj.type] << ", 'colour': '" << colour_all[obj.colour] << "', 'square': '" << obj.square << "', 'perimeter': " << obj.perimeter << ", 'coordinates': [";
            for (int x : obj.coordinates) {
                file1 << x << " ";
            }
            file1 << "]}\n";
        }
        file1.close();

        auto start = high_resolution_clock::now();

        int sizes;
        sizes=objects.size();
        for (int w=0; w < sizes - 1; w++) {
            for (int j=0; j < sizes - 1 - w; j++) {
                if (objects[j].square < objects[j + 1].square) {
                    swap(objects[j], objects[j + 1]);
                }
            }
        }

        auto end = high_resolution_clock::now();
        double ms = duration<double, milli>(end - start).count();

        ofstream file2("/Users/konstantinefremov/Программирование/Архитектура вычислительных систем/Сортировка/Cpp_Сортировка/output_" + to_string(c[i]) + ".txt", ios::app);
        file2 << "\nСортированный\n";
        for (auto& obj : objects) {
            file2 << "{'type': '" << obj_count[obj.type] << ", 'colour': '" << colour_all[obj.colour] << "', 'square': '" << obj.square << "', 'perimeter': " << obj.perimeter << ", 'coordinates': [";
            for (int x : obj.coordinates) {
                file2 << x << " ";
            }
            file2 << "]}\n";
        }
        file2.close();
        ofstream file3("/Users/konstantinefremov/Программирование/Архитектура вычислительных систем/Сортировка/Cpp_Сортировка/time_cpp.txt", ios::app);
            file3 << "Файл input_" << to_string(c[i]) << " отсортирован на cpp за " << to_string(ms) << " мс. Количество фигур: "<< to_string(c[i]) << ".\n";
        file3.close();
    }
}
