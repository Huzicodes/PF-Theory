/* name:mubarak
26k-0017
fast fourier transformer an efficent algorithm for dfts by cooley tukey 
reducing time complexity to O(nlogn) from O(n^2)*/
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#define PI 3.14159265358979323846f

void fft1D(float *real, float *imag, int N) {
    // bit traversal to sort even/odd indices for ram manipulation ease and due to cooley-tukey fft akgorithm , better then recursion
    for (int i = 1, j = 0; i < N; i++) {
        int bit = N >> 1; // Start at the leftmost bit (e.g., 100 for N=8)
        for (; j & bit; bit >>= 1) { // While current left bit is 1, flip it to 0 (carry)
            j ^= bit;
        }
        j ^= bit; // Flip the first 0 bit to 1

        if (i < j) {
            float temp_r = real[i];
            real[i] = real[j];
            real[j] = temp_r;

            float temp_i = imag[i];
            imag[i] = imag[j];
            imag[j] = temp_i;
        }
    }

    // cooley tukey butterfly merge 
    for (int len = 2; len <= N; len <<= 1) {
        float angle = -2.0f * PI / len; /* using eulers formula to calculate agle at every frequency for 
        block size len n */
        float wlen_r = cosf(angle); // real
        float wlen_i = sinf(angle); // imaginary

        for (int i = 0; i < N; i += len) { /* reseeting w=1+0i */
            float w_r = 1.0f;
            float w_i = 0.0f;

            for (int j = 0; j < len / 2; j++) {
                int even = i + j; // dft of even elements
                int odd = i + j + len / 2; // dft of odd elements

                float v_r = real[odd] * w_r - imag[odd] * w_i;
                float v_i = real[odd] * w_i + imag[odd] * w_r;

                float u_r = real[even];
                float u_i = imag[even];

                real[even] = u_r + v_r;
                imag[even] = u_i + v_i;
                real[odd]  = u_r - v_r;
                imag[odd]  = u_i - v_i;

                float next_w_r = w_r * wlen_r - w_i * wlen_i;
                float next_w_i = w_r * wlen_i + w_i * wlen_r;
                w_r = next_w_r; /* Multiplying w by wlen rotates w clockwise around the unit circle by angle radians */
                w_i = next_w_i;
            }
        }
    }
}

void fft2D(float **real_sheet, float **imag_sheet, int N) {
    for (int i = 0; i < N; i++) {
        fft1D(real_sheet[i], imag_sheet[i], N); // 1d fft along all contiguos rows
    }

    // applying 1dfft along all coloumns using contiguos buffer as previously not possible
    float *temp_r = (float *)malloc(N * sizeof(float));
    float *temp_i = (float *)malloc(N * sizeof(float));

    for (int j = 0; j < N; j++) {
        // extracting j into 1d buffers
        for (int i = 0; i < N; i++) {
            temp_r[i] = real_sheet[i][j];
            temp_i[i] = imag_sheet[i][j];
        }

        // transforming the coloumn by calling 1dfft
        fft1D(temp_r, temp_i, N);

        // transformed values back into column j
        for (int i = 0; i < N; i++) {
            real_sheet[i][j] = temp_r[i];
            imag_sheet[i][j] = temp_i[i];
        }
    }
    free(temp_r);
    free(temp_i);
}

float ***allocate3D(int N, float **flat_block) {
    // allocating N^3 float for 1d contiguos memory
    *flat_block = (float *)calloc(N * N * N, sizeof(float));
    // array of N-sheet pointers
    float ***grid = (float ***)malloc(N * sizeof(float **));

    for (int z = 0; z < N; z++) {
        // allocating N row pointers for sheet z
        grid[z] = (float **)malloc(N * sizeof(float *));
        for (int y = 0; y < N; y++) {
            // Maping row pointer directly to its offset in the flat 1D array
            grid[z][y] = &(*flat_block)[(z * N * N) + (y * N)];
        }
    }

    return grid;
}

void free3D(float ***grid, float *flat_block, int N) {
    for (int z = 0; z < N; z++) {
        free(grid[z]); // each sheet's row pointer array
    }
    free(grid);        // sheet pointer array
    free(flat_block);  // underlying 1D data block
}

int main() {
    FILE *fp = fopen("grid3d.txt", "r");
    if (fp == NULL) {
        printf("error couldnt open the file");
        return 1;
    }

    int N;
    fscanf(fp, "%d", &N);

    // Original & Transposed 3D Volumes (Real + Imaginary)
    float *orig_real_data, *orig_imag_data;
    float *trans_real_data, *trans_imag_data;

    float ***orig_real  = allocate3D(N, &orig_real_data);
    float ***orig_imag  = allocate3D(N, &orig_imag_data);
    float ***trans_real = allocate3D(N, &trans_real_data);
    float ***trans_imag = allocate3D(N, &trans_imag_data);

    // Reading N^3 spatial values into orig_real (orig_imag is already 0.0f via calloc)
    for (int z = 0; z < N; z++) {
        for (int y = 0; y < N; y++) {
            for (int x = 0; x < N; x++) {
                fscanf(fp, "%f", &orig_real[z][y][x]);
            }
        }
    }
    fclose(fp);

    // Sheet-by-Sheet 2D-FFT (XY Planes along Z-axis)
    for (int z = 0; z < N; z++) {
        fft2D(orig_real[z], orig_imag[z], N);
    }

    // 3D Volume Transposition Aligns Z-axis with X-rows for cache locality
    for (int z = 0; z < N; z++) {
        for (int y = 0; y < N; y++) {
            for (int x = 0; x < N; x++) {
                trans_real[z][y][x] = orig_real[x][y][z];
                trans_imag[z][y][x] = orig_imag[x][y][z];
            }
        }
    }

    // final transpose 
    for (int z = 0; z < N; z++) {
        for (int y = 0; y < N; y++) {
            fft1D(trans_real[z][y], trans_imag[z][y], N);
        }
    }

    // output 
    printf("3D-FFT Magnitude Spectrum Slice (z = 0):\n");
    for (int y = 0; y < N; y++) {
        for (int x = 0; x < N; x++) {
            float re = trans_real[0][y][x];
            float im = trans_imag[0][y][x];
            float mag = sqrtf(re * re + im * im);
            printf("%8.3f ", mag);
        }
        printf("\n");
    }

    free3D(orig_real, orig_real_data, N);
    free3D(orig_imag, orig_imag_data, N);
    free3D(trans_real, trans_real_data, N);
    free3D(trans_imag, trans_imag_data, N);

    return 0;
}