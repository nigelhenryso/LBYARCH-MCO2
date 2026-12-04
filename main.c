
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <windows.h>

#define RUNS 50

extern void imgCvtGrayFloatToInt(int height, int width, const float* input, uint8_t* output);

int main(int argc, char* argv[])
{
    FILE* file = NULL;

    int height, width;
    size_t total_pixels;

    float* input;
    uint8_t* output;

    LARGE_INTEGER frequency;
    LARGE_INTEGER start, end;

    double total_elapsed = 0.0;
    double average_time;

    int run;
    size_t i;

    /* Open input file */
    if (fopen_s(&file, argv[1], "r") != 0 || file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    /* Read image dimensions */
    if (fscanf_s(file, "%d %d", &height, &width) != 2) {
        printf("Error reading image dimensions.\n");
        fclose(file);
        return 1;
    }

    /* Validate dimensions */
    if (height <= 0 || width <= 0 ||
        (size_t)height > SIZE_MAX / (size_t)width) {
        printf("Invalid image dimensions.\n");
        fclose(file);
        return 1;
    }

    total_pixels = (size_t)height * (size_t)width;

    if (total_pixels > SIZE_MAX / sizeof(float) ||
        total_pixels > SIZE_MAX / sizeof(uint8_t)) {
        printf("Image is too large.\n");
        fclose(file);
        return 1;
    }

    /* Allocate memory */
    input = (float*)malloc(total_pixels * sizeof(float));
    output = (uint8_t*)malloc(total_pixels * sizeof(uint8_t));

    if (input == NULL || output == NULL) {
        printf("Memory allocation failed.\n");

        free(input);
        free(output);
        fclose(file);

        return 1;
    }

    /* Read input pixel values */
    for (i = 0; i < total_pixels; i++) {
        if (fscanf_s(file, "%f", &input[i]) != 1) {
            printf("Error reading pixel value at index %zu.\n", i);

            free(input);
            free(output);
            fclose(file);

            return 1;
        }

        if (input[i] < 0.0f || input[i] > 1.0f) {
            printf("Invalid pixel value at index %zu.\n", i);

            free(input);
            free(output);
            fclose(file);

            return 1;
        }
    }

    fclose(file);

    /* Call function from assembly to perform grayscale conversion */
    imgCvtGrayFloatToInt(height, width, input, output);

    /* Display converted image */
    printf("\nConverted Image (%d x %d):\n", height, width);

    if (height <= 10 && width <= 10) {
        for (i = 0; i < total_pixels; i++) {
            printf("%3u ", (unsigned int)output[i]);

            if ((i + 1) % width == 0) {
                printf("\n");
            }
        }
    }
    else {
        printf("Displaying first 10 rows and columns:\n");

        for (int row = 0; row < height && row < 10; row++) {
            for (int col = 0; col < width && col < 10; col++) {
                printf("%3u ", (unsigned int)output[row * width + col]);
            }
            printf("\n");
        }
    }

    /* Initialize high-resolution timer */
    if (!QueryPerformanceFrequency(&frequency)) {
        printf("High-resolution timer is unavailable.\n");

        free(input);
        free(output);

        return 1;
    }

    /* Benchmark assembly function */
    for (run = 0; run < RUNS; run++) {

        QueryPerformanceCounter(&start);

        imgCvtGrayFloatToInt(height, width, input, output);

        QueryPerformanceCounter(&end);

        total_elapsed +=
            (double)(end.QuadPart - start.QuadPart) /
            (double)frequency.QuadPart;
    }

    /* Calculate average execution time */
    average_time = total_elapsed / RUNS;

    /* Display performance results */
    printf("\nPerformance Results:\n");
    printf("Image Size: %d x %d\n", width, height);
    printf("Number of Runs: %d\n", RUNS);

    printf("Total Time: %.9f seconds\n", total_elapsed);
    printf("Average Execution Time: %.9f seconds\n", average_time);

    /* Free allocated memory */
    free(input);
    free(output);

    return 0;
}
