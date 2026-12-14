#include <stdio.h>
#include <stdlib.h>

//* Прототипи користувацьких функцій *//
void fill_int_array(unsigned int *A, unsigned int Size);
void fill_float_array(float *B, unsigned int Size);

void print_int_array(const unsigned int *A, unsigned int Size);
void print_float_array(const float *B, unsigned int Size);

double mean_value(const unsigned int *A, unsigned int Size);
unsigned int find_min(const unsigned int *A, unsigned int Size);
float find_max(const float *B, unsigned int Size);

int main(void)
{
    unsigned int *A = NULL;  // Вказівник на динамічний масив цілих чисел без знаку
    float *B = NULL;         // Вказівник на динамічний масив дійсних чисел
    unsigned int Size;       // Кількість елементів у кожному масиві

    double average_value;    // Середнє арифметичне елементів масиву A
    unsigned int min_value;  // Мінімальний елемент масиву A
    float max_value;         // Максимальний елемент масиву B

    //* Запитуємо розмір масивів у користувача *//
    printf("Enter size of arrays: ");

    //* Перевіряємо коректність введеного значення (має бути додатним цілим числом) *//
    if (scanf("%u", &Size) != 1 || Size == 0) {
        printf("Input error!\n");
        return 1;  // Завершуємо програму з кодом помилки
    }

    //* Виділяємо динамічну пам'ять під масив A та обнулюємо елементи *//
    A = (unsigned int *)calloc(Size, sizeof(unsigned int));

    //* Виділяємо динамічну пам'ять під масив B *//
    B = (float *)malloc(Size * sizeof(float));

    //* Перевіряємо, чи успішно виділено пам'ять для обох масивів *//
    if (A == NULL || B == NULL) {
        printf("Memory has not been allocated!\n");
        free(A);  // Безпечно звільняємо пам'ять, якщо один із блоків уже виділено
        free(B);
        return 1;
    }

    //* Заповнюємо масиви значеннями *//
    fill_int_array(A, Size);
    fill_float_array(B, Size);

    //* Виводимо елементи обох масивів на екран *//
    print_int_array(A, Size);
    print_float_array(B, Size);

    //* Обчислюємо статистичні характеристики масивів *//
    average_value = mean_value(A, Size);  // Середнє значення елементів масиву A
    min_value = find_min(A, Size);        // Мінімум у масиві A
    max_value = find_max(B, Size);        // Максимум у масиві B

    //* Виводимо результати обчислень *//
    printf("\n\nAverage value = %.2lf", average_value);
    printf("\nMinimum value = %u", min_value);
    printf("\nMaximum value = %.2f\n", max_value);

    //* Звільняємо виділену в купі динамічну пам'ять *//
    free(A);
    free(B);

    return 0;  // Успішне завершення програми
}

//* Заповнює цілочисельний масив A розміру *//
void fill_int_array(unsigned int *A, unsigned int Size)
{
    unsigned int j;

    for (j = 0; j < Size; j++) {
        A[j] = 16u + (j % 10u);
    }
}

//* Заповнює дійсний масив В розміру *//
void fill_float_array(float *B, unsigned int Size)
{
    unsigned int j;

    for (j = 0; j < Size; j++) {
        B[j] = 16.0f + 2.5f * (float)j;
    }
}

//* Виводить елементи цілочисельного масиву A *//
void print_int_array(const unsigned int *A, unsigned int Size)
{
    unsigned int j;

    printf("\nArray A:\n");

    for (j = 0; j < Size; j++) {
        printf("%5u", A[j]);
    }
}

//* Виводить елементи дійсного масиву B *//
void print_float_array(const float *B, unsigned int Size)
{
    unsigned int j;

    printf("\nArray B:\n");

    for (j = 0; j < Size; j++) {
        printf("%7.2f", B[j]);
    }
}

//* Обчислює середнє арифметичне елементів масиву A *//
double mean_value(const unsigned int *A, unsigned int Size)
{
    unsigned int j;
    double sum = 0.0;  // Використовуємо double для збереження точності при діленні

    for (j = 0; j < Size; j++) {
        sum += A[j];
    }

    return sum / Size;
}

//* Знаходить і повертає мінімальний елемент масиву A *//
unsigned int find_min(const unsigned int *A, unsigned int Size)
{
    unsigned int j;
    unsigned int min = A[0];  // Приймаємо перший елемент за поточний мінімум

    for (j = 1; j < Size; j++) {
        if (A[j] < min) {
            min = A[j];  // Оновлюємо мінімум, якщо знайдено менше значення
        }
    }

    return min;
}

//* Знаходить і повертає максимальний елемент масиву B *//
float find_max(const float *B, unsigned int Size)
{
    unsigned int j;
    float max = B[0];  // Приймаємо перший елемент за поточний максимум

    for (j = 1; j < Size; j++) {
        if (B[j] > max) {
            max = B[j];  // Оновлюємо максимум, якщо знайдено більше значення
        }
    }

    return max;
}
