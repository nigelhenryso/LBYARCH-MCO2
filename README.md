# LBYARCH MCO2 – Grayscale Image Project

Author: Nigel Henry So  
Section: S30G

## 1. Project Overview and Demo Link

The program converts a grayscale image represented using single-precision floating-point values into an 8-bit unsigned integer representation.

The C program handles file input, memory allocation, function calls, output display, and performance measurement. The Assembly function performs the pixel conversion using scalar SIMD floating-point instructions.

Demo Link: https://drive.google.com/file/d/1OBXK3SvNnZwhddASlExTtXs2xqYoMOQh/view?usp=sharing


## 2. Project Structure

The project contains the following files:

| File | Description |
|---|---|
| `main.c` | Handles input file processing, memory allocation, Assembly function calls, output display, and performance measurement. |
| `imgconv.asm` | Contains the Assembly implementation of the grayscale conversion function. |
| `input10.txt` | Input image containing 10 × 10 pixels. |
| `input100.txt` | Input image containing 100 × 100 pixels. |
| `input1000.txt` | Input image containing 1000 × 1000 pixels. |


## 3. Building the Project

The project uses Visual Studio with NASM configured as a custom build tool for the Assembly source file.

To build the project:

1. Open the `LBYARCH_MCO2.vcxproj` project in Visual Studio.
2. Ensure that NASM is configured to assemble `imgconv.asm` into a 64-bit Windows object file.
3. Ensure that the generated Assembly object file is included in the project linking process.
4. Select the appropriate build configuration.
5. Build the project using Build Solution.

The resulting executable is generated in the project's build output directory.

## 4. Running the Program

The program accepts an input filename as a command-line argument.

Example:

```cmd
LBYARCH_MCO2.exe input10.txt
```

Other available input files can be used:

```cmd
LBYARCH_MCO2.exe input100.txt
```

```cmd
LBYARCH_MCO2.exe input1000.txt
```

In Visual Studio, the input filename can be specified under:

**Project Properties → Configuration Properties → Debugging → Command Arguments**

The working directory should point to the project folder containing the input files.

## 5. Performance Measurement

The performance of the Assembly function is measured using the Windows high-resolution performance counter.

The program uses:

- `QueryPerformanceFrequency()` to retrieve the timer frequency.
- `QueryPerformanceCounter()` to record the start and end timestamps.

The benchmarking procedure is as follows:

1. Execute the Assembly function 50 times for each image size.
2. Measure the execution time of each function call.
3. Accumulate the execution times.
4. Calculate the average execution time.

The average execution time is calculated using:

Average Time = Total Execution Time/Number of Runs

The benchmark measures only the Assembly conversion function. File reading, memory allocation, and image display are excluded.

### Performance Results

The following table contains the performance results for the three image sizes.

| Image Size | Number of Runs | Average Execution Time |
|---|---:|---:|
| 10 × 10 | 50 | 0.000000112 seconds |
| 100 × 100 | 50 | 0.000007550 seconds |
| 1000 × 1000 | 50 | 0.000507066 seconds |

## 6. Expected Program Output

Upon execution, the program displays:

- The converted integer grayscale image.
- The image dimensions.
- The number of benchmark runs.
- The total execution time.
- The average execution time in seconds and milliseconds.

For larger images, only the first 10 rows and 10 columns of the converted image are displayed.

## 7. Correctness Check

To verify the correctness of the Assembly implementation, the program output is compared against the expected grayscale conversion results.

The correctness check uses a sample input image containing floating-point grayscale values. Each pixel is multiplied by 255 and rounded using the round-to-nearest-even method.

The resulting 8-bit integer values are then compared with the expected output.

### Sample Input

```text
10 10
0.00 0.01 0.02 0.03 0.04 0.05 0.06 0.07 0.08 0.09
0.10 0.11 0.12 0.13 0.14 0.15 0.16 0.17 0.18 0.19
0.20 0.21 0.22 0.23 0.24 0.25 0.26 0.27 0.28 0.29
0.30 0.31 0.32 0.33 0.34 0.35 0.36 0.37 0.38 0.39
0.40 0.41 0.42 0.43 0.44 0.45 0.46 0.47 0.48 0.49
0.50 0.51 0.52 0.53 0.54 0.55 0.56 0.57 0.58 0.59
0.60 0.61 0.62 0.63 0.64 0.65 0.66 0.67 0.68 0.69
0.70 0.71 0.72 0.73 0.74 0.75 0.76 0.77 0.78 0.79
0.80 0.81 0.82 0.83 0.84 0.85 0.86 0.87 0.88 0.89
0.90 0.91 0.92 0.93 0.94 0.95 0.96 0.97 0.98 0.99
```

### Expected Output

```text
0 3 5 8 10 13 15 18 20 23
26 28 31 33 36 38 41 43 46 48
51 54 56 59 61 64 66 69 71 74
77 79 82 84 87 89 92 94 97 99
102 105 107 110 112 115 117 120 122 125
128 130 133 135 138 140 143 145 148 150
153 156 158 161 163 166 168 171 173 176
178 181 184 186 189 191 194 196 199 201
204 207 209 212 214 217 219 222 224 227
230 232 235 237 240 242 245 247 250 252
```

### Program Output

The following screenshot shows the program execution and the converted grayscale image.
![Program Output](screenshots/output.png)

## Correctness Check

The output is checked against the expected values to verify that the conversion function processes the input pixels correctly.

## 8. Authors

Nigel Henry So
Section: S30G
