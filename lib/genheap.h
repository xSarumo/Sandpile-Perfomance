#pragma once

struct TArgs{
    char* input;
    char* output;
    int max_iter;
    int freq;

    int width;
    int height;
};

int** GenerateNewBiggerMatrix(int& width, int& height, int** matrix, bool& PushHead, bool& PushTail, bool& PushLeft, bool& PushRight);

void GetMatrixValues(TArgs* args, int& width, int& height, int* matrix_val);

void GetMatrixSize(TArgs* args, int& width, int& height);

void Generator_of_Heap(TArgs* args);