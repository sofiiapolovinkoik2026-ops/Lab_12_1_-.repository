// Програма формує бінарний файл із дійсних чисел засобами мови С, знаходить у ньому максимальну й мінімальну компоненти, записує їх у новий файл та виводить його вміст на екран.

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

// Функція створення бінарного файлу та запису в нього введених з клавіатури дійсних чисел
void CreateBIN_C(const char* fname)
{
    FILE* f = fopen(fname, "wb"); // відкриваємо файл у двійковому режимі для запису
    if (f == NULL)
    {
        printf("Error opening file for writing!\n");
        return;
    }

    int n; // кількість чисел, які будуть записані у файл
    printf("Enter the number of elements: ");
    if (scanf("%d", &n) != 1)
    {
        fclose(f);
        return;
    }

    double x; // поточне число для запису
    for (int i = 0; i < n; i++)
    {
        printf("Component [%d]: ", i + 1);
        if (scanf("%lf", &x) == 1)
        {
            fwrite(&x, sizeof(double), 1, f); // записуємо число у файл у двійковому вигляді
        }
    }

    fclose(f); // закриваємо файл і зберігаємо буфер на диск
}

// Функція покомпонентного зчитування та виведення вмісту бінарного файлу на екран
void PrintBIN_C(const char* fname)
{
    FILE* f = fopen(fname, "rb"); // відкриваємо файл у двійковому режимі для читання
    if (f == NULL)
    {
        printf("Error opening file for reading!\n");
        return;
    }

    printf("\nContent of file \"%s\":\n", fname);
    double x; // буферна змінна для прочитаного числа
    while (fread(&x, sizeof(double), 1, f) == 1) // зчитуємо числа, поки не досягнемо кінця файлу
    {
        printf("%g  ", x);
    }
    printf("\n");

    fclose(f); // закриваємо файл
}

// Функція пошуку мінімального та максимального елементів у бінарному файлі (повертає 1 при успіху, 0 при помилці)
int FindMinMax_C(const char* fname, double* minVal, double* maxVal)
{
    FILE* f = fopen(fname, "rb"); // відкриваємо файл для читання
    if (f == NULL)
        return 0;

    double x;
    // Зчитуємо перше число як початкові значення мінімуму та максимуму
    if (fread(&x, sizeof(double), 1, f) != 1)
    {
        fclose(f);
        return 0; // файл порожній
    }

    *minVal = x;
    *maxVal = x;

    // Послідовно переглядаємо решту чисел у файлі без завантаження їх у масив
    while (fread(&x, sizeof(double), 1, f) == 1)
    {
        if (x < *minVal)
            *minVal = x; // оновлюємо мінімум
        if (x > *maxVal)
            *maxVal = x; // оновлюємо максимум
    }

    fclose(f);
    return 1;
}

// Функція запису знайдених максимального та мінімального значень у результуючий бінарний файл
void ProcessBIN_C(const char* srcName, const char* dstName)
{
    double minVal = 0.0, maxVal = 0.0;
    if (!FindMinMax_C(srcName, &minVal, &maxVal)) // шукаємо мінімум і максимум у вхідному файлі
    {
        printf("File is empty or not found. Processing failed.\n");
        return;
    }

    FILE* f = fopen(dstName, "wb"); // створюємо результуючий файл для запису
    if (f == NULL)
    {
        printf("Error creating result file!\n");
        return;
    }

    // Записуємо у файл спочатку максимальну, потім мінімальну компоненту
    fwrite(&maxVal, sizeof(double), 1, f);
    fwrite(&minVal, sizeof(double), 1, f);

    fclose(f); // закриваємо результуючий файл
}

// Головна функція: організовує введення імен файлів та послідовний виклик підпрограм
int main()
{
    char srcName[100]; // ім'я вхідного файлу
    char dstName[100]; // ім'я результуючого файлу

    printf("Enter input file name (e.g., data_c.bin): ");
    if (scanf("%99s", srcName) != 1)
        return 1;

    CreateBIN_C(srcName); // формуємо початковий файл
    PrintBIN_C(srcName);  // виводимо його вміст для перевірки

    printf("\nEnter result file name (e.g., res_c.bin): ");
    if (scanf("%99s", dstName) != 1)
        return 1;

    ProcessBIN_C(srcName, dstName); // записуємо max і min у новий файл
    PrintBIN_C(dstName);            // виводимо вміст результуючого файлу

    return 0;
}

