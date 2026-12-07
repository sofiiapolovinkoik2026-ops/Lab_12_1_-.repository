#define _CRT_SECURE_NO_WARNINGS
#include "pch.h"
#include "CppUnitTest.h"
#include <stdio.h>

// Тимчасово перейменовуємо main із основного файлу, щоб уникнути конфлікту при запуску тестів
#define main main_program
#include "../Lab_12_1_C/Lab_12_1_C.cpp" 
#undef main

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest121C
{
    TEST_CLASS(UnitTest121C)
    {
    public:
        // Тест 1: пошук мінімуму та максимуму у заповненому бінарному файлі
        TEST_METHOD(TestFindMinMax_ValidData)
        {
            const char* testFile = "test_valid.bin";

            // 1. Створюємо тестовий бінарний файл і записуємо туди числа
            FILE* f = fopen(testFile, "wb");
            Assert::IsNotNull(f);

            double data[] = { 14.5, -8.2, 3.0, 42.7, -19.4, 0.5 };
            fwrite(data, sizeof(double), 6, f);
            fclose(f);

            // 2. Викликаємо твою функцію FindMinMax_C
            double minVal = 0.0, maxVal = 0.0;
            int status = FindMinMax_C(testFile, &minVal, &maxVal);

            // 3. Перевіряємо, чи правильно знайшлися min і max
            Assert::AreEqual(1, status);
            Assert::AreEqual(-19.4, minVal, 1e-6);
            Assert::AreEqual(42.7, maxVal, 1e-6);

            // 4. Видаляємо тимчасовий файл
            remove(testFile);
        }

        // Тест 2: перевірка роботи функції з порожнім файлом
        TEST_METHOD(TestFindMinMax_EmptyFile)
        {
            const char* emptyFile = "test_empty.bin";

            // Створюємо порожній файл
            FILE* f = fopen(emptyFile, "wb");
            Assert::IsNotNull(f);
            fclose(f);

            double minVal = 0.0, maxVal = 0.0;
            int status = FindMinMax_C(emptyFile, &minVal, &maxVal);

            // Функція має повернути 0
            Assert::AreEqual(0, status);

            remove(emptyFile);
        }
    };
}