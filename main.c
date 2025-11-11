#include <stdio.h>
#include <windows.h>

void wrapper()
{
    const long iterations = 1000000000;
    LARGE_INTEGER start, end, freq;
    QueryPerformanceFrequency(&freq); 

    const int *numbers[100];
    int values[sizeof(numbers) / sizeof(numbers[0])];
    for (int i = 0; i < 100; i++)
    {
        values[i] = i;
        numbers[i] = &values[i];
    }

    LARGE_INTEGER times[sizeof(numbers) / sizeof(numbers[0])] = {0};

    for (long i = 0; i < iterations; i++)
    {
        int idx = i % (sizeof(numbers) / sizeof(numbers[0]));

        QueryPerformanceCounter(&start);
        for (int j = 0; j < (sizeof(numbers) / sizeof(numbers[0])); j++)
        {
            if (*numbers[j] == idx)
            {
                QueryPerformanceCounter(&end);

                times[j].QuadPart += end.QuadPart - start.QuadPart;
                break;
            }
        }
    }

    FILE *file = fopen("performance_results.txt", "w");
    for (int j = 0; j < 100; j++)
    {
        printf("Time for %d: %.6f\n", *numbers[j], (double)times[j].QuadPart / (iterations / (sizeof(numbers) / sizeof(numbers[0]))));
        fprintf(file, "%d,%0.6f\n", *numbers[j], (double)times[j].QuadPart / (iterations / (sizeof(numbers) / sizeof(numbers[0]))));
    }
    fclose(file);
}

int main()
{
    wrapper();
    system("python display_results.py");
    return 0;
}
