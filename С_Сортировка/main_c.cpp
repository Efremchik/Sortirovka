#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int type;
    int colour;
    double square;
    double perimeter;
    int coordCount;
    int *coordinates;
} Object;

const char *colour_all[7] = {"красный", "оранжевый", "желтый", "зеленый", "голубой", "синий", "фиолетовый"};
const char *obj_count[3]  = {"circle", "rectangle", "triangle"};

int main(void) {
    FILE *file3 = fopen("/Users/konstantinefremov/Программирование/Архитектура вычислительных систем/Сортировка/С_Сортировка/time_c.txt", "w");
    if (file3) fclose(file3);

    int c[4] = {10, 100, 500, 2500};

    for (int i = 0; i < 4; i++) {
        char inPath[512];
        snprintf(inPath, sizeof(inPath),
                 "/Users/konstantinefremov/Программирование/Архитектура вычислительных систем/Сортировка/input_all/input_%d.bin",
                 c[i]);

        FILE *file = fopen(inPath, "rb");
        // if (!file) {
        //     fprintf(stderr, "Не удалось открыть файл: %s\n", inPath);
        //     continue;
        // }

        int count;
        fread(&count, sizeof(int), 1, file);

        Object *objects = (Object *)malloc(sizeof(Object) * count);

        for (int r = 0; r < count; r++) {
            Object obj;
            fread(&obj.type, sizeof(int), 1, file);
            fread(&obj.colour, sizeof(int), 1, file);
            fread(&obj.square, sizeof(double), 1, file);
            fread(&obj.perimeter, sizeof(double), 1, file);

            // количество координат
            int coordCount;
            fread(&coordCount, sizeof(int), 1, file);

            // сами координаты
            obj.coordCount = coordCount;
            obj.coordinates = (int *)malloc(sizeof(int) * coordCount);
            fread(obj.coordinates, sizeof(int), coordCount, file);

            objects[r] = obj;
        }
        fclose(file);

        char outPath[512];
        snprintf(outPath, sizeof(outPath),
                 "/Users/konstantinefremov/Программирование/Архитектура вычислительных систем/Сортировка/С_Сортировка/output_%d.txt",
                 c[i]);

        FILE *file1 = fopen(outPath, "w");
        fprintf(file1, "Не сортированный\n");
        for (int r = 0; r < count; r++) {
            Object *obj = &objects[r];
            fprintf(file1, "{'type': '%s, 'colour': '%s', 'square': '%f', 'perimeter': %f, 'coordinates': [",
                    obj_count[obj->type], colour_all[obj->colour], obj->square, obj->perimeter);
            for (int k = 0; k < obj->coordCount; k++) {
                fprintf(file1, "%d ", obj->coordinates[k]);
            }
            fprintf(file1, "]}\n");
        }
        fclose(file1);

        struct timespec start, end;
        clock_gettime(CLOCK_MONOTONIC, &start);

        int sizes = count;
        for (int w = 0; w < sizes - 1; w++) {
            for (int j = 0; j < sizes - 1 - w; j++) {
                if (objects[j].square < objects[j + 1].square) {
                    Object tmp = objects[j];
                    objects[j] = objects[j + 1];
                    objects[j + 1] = tmp;
                }
            }
        }

        clock_gettime(CLOCK_MONOTONIC, &end);
        double ms = (end.tv_sec - start.tv_sec) * 1000.0 +
                    (end.tv_nsec - start.tv_nsec) / 1000000.0;

        FILE *file2 = fopen(outPath, "a");
        fprintf(file2, "\nСортированный\n");
        for (int r = 0; r < count; r++) {
            Object *obj = &objects[r];
            fprintf(file2, "{'type': '%s, 'colour': '%s', 'square': '%f', 'perimeter': %f, 'coordinates': [",
                    obj_count[obj->type], colour_all[obj->colour], obj->square, obj->perimeter);
            for (int k = 0; k < obj->coordCount; k++) {
                fprintf(file2, "%d ", obj->coordinates[k]);
            }
            fprintf(file2, "]}\n");
        }
        fclose(file2);

        FILE *file3a = fopen("/Users/konstantinefremov/Программирование/Архитектура вычислительных систем/Сортировка/С_Сортировка/time_c.txt", "a");
        fprintf(file3a, "Файл input_%d отсортирован на c за %f мс. Количество фигур: %d.\n", c[i], ms, c[i]);
        fclose(file3a);

        // освобождение памяти
        for (int r = 0; r < count; r++) {
            free(objects[r].coordinates);
        }
        free(objects);
    }

    return 0;
}