#include "genheap.h"

#include <iostream>
#include <string>
#include <cstring>
#include <fstream>
#include <sstream>

void DoBMPSave(TArgs* args, std::string& output_filename, const int& image_width, const int& image_height, int** matrix) {
   
    unsigned char* pixel_data = new unsigned char[image_width * image_height * 3];

    for (int y = 0; y < image_height; y++) {
        for (int x = 0; x < image_width; x++) {
            int value = matrix[y][x];
            int pixel_index = (y * image_width + x) * 3;
            if (value <= 0) {
                pixel_data[pixel_index] = 255;       
                pixel_data[pixel_index + 1] = 255;
                pixel_data[pixel_index + 2] = 255;
            } else if (value == 1) {
                pixel_data[pixel_index] = 0;         
                pixel_data[pixel_index + 1] = 255;
                pixel_data[pixel_index + 2] = 0;
            } else if (value == 2) {
                pixel_data[pixel_index] = 204;       
                pixel_data[pixel_index + 1] = 50;
                pixel_data[pixel_index + 2] = 153;
            } else if (value == 3) {
                pixel_data[pixel_index] = 0;       
                pixel_data[pixel_index + 1] = 215;
                pixel_data[pixel_index + 2] = 255;
            } else {
                pixel_data[pixel_index] = 0;         
                pixel_data[pixel_index + 1] = 0;
                pixel_data[pixel_index + 2] = 0;
            }
        }
    }
    if (args->output[strlen(args->output)-1] == '/'){
        output_filename = (args->output + output_filename);
    }
    else{
        output_filename = (args->output + ("/" + output_filename));
    }
    std::ofstream bmp_file(output_filename, std::ios::binary);

    unsigned char bmp_file_header[14] = {
        'B', 'M',                     
        0, 0, 0, 0,                   
        0, 0, 0, 0,                   
        54, 0, 0, 0                   
    };

    
    unsigned char bmp_info_header[40] = {
        40, 0, 0, 0,                  
        0, 0, 0, 0,                   
        0, 0, 0, 0,                   
        1, 0,                         
        24, 0,                        
        0, 0, 0, 0,                   
        0, 0, 0, 0,                   
        0, 0, 0, 0,                   
        0, 0, 0, 0,                   
        0, 0, 0, 0,                   
        0, 0, 0, 0                   
    };

    int file_size = 54 + 3 * image_width * image_height;
    bmp_file_header[2] = (unsigned char)(file_size);
    bmp_file_header[3] = (unsigned char)(file_size >> 8);
    bmp_file_header[4] = (unsigned char)(file_size >> 16);
    bmp_file_header[5] = (unsigned char)(file_size >> 24);

    bmp_info_header[4] = (unsigned char)(image_width);
    bmp_info_header[5] = (unsigned char)(image_width >> 8);
    bmp_info_header[6] = (unsigned char)(image_width >> 16);
    bmp_info_header[7] = (unsigned char)(image_width >> 24);
    bmp_info_header[8] = (unsigned char)(image_height);
    bmp_info_header[9] = (unsigned char)(image_height >> 8);
    bmp_info_header[10] = (unsigned char)(image_height >> 16);
    bmp_info_header[11] = (unsigned char)(image_height >> 24);

    bmp_file.write(reinterpret_cast<const char*>(bmp_file_header), sizeof(bmp_file_header));
    bmp_file.write(reinterpret_cast<const char*>(bmp_info_header), sizeof(bmp_info_header));

    int row_padding = (4 - (image_width * 3) % 4) % 4;
    for (int y = 0; y < image_height; y++) {
        bmp_file.write(reinterpret_cast<const char*>(pixel_data + (image_width * (image_height - y - 1) * 3)), image_width * 3);
        bmp_file.write("\0\0\0", row_padding);
    }
    bmp_file.close();
}

int** GenerateNewBiggerMatrix(int& width, int& height, int** matrix, bool& PushHead, bool& PushTail, bool& PushLeft, bool& PushRight){
    int new_width = width + PushLeft + PushRight;
    int new_height = height + PushHead + PushTail;

    int** new_matrix = new int*[new_height];

    for(int i = 0; i < new_height; i++){
        new_matrix[i] = new int[new_width]{0};
    }

    for(int i = 0; i < height; i++){
        for(int j = 0; j < width; j++){
            new_matrix[i+PushHead][j+PushLeft] = matrix[i][j];
        }
        delete[] matrix[i];
    }
    delete[] matrix;

    
    width = new_width;
    height = new_height;

    return new_matrix;
}

void GetMatrixSize(TArgs* args, int& width, int& height){
    std::string temp_for_parsing_string;
    std::ifstream input_file;
    input_file.open(args->input);

    std::getline(input_file, temp_for_parsing_string);
    std::istringstream stream(temp_for_parsing_string);
    std::string word;
    height++;

    while (stream >> word){
        width++;
    }

    while(std::getline(input_file, temp_for_parsing_string)){   
        height++;
    }
    input_file.close();
}

void GetMatrixValues(TArgs* args, int& width, int& height, int matrix_val[]){
    std::string temp_for_parsing_string;
    std::ifstream input_file;
    input_file.open(args->input);

    for(int i = 0; i < height; i++){
        std::getline(input_file, temp_for_parsing_string);
        std::istringstream stream(temp_for_parsing_string);
        std::string word;
        for(int j = 0; j < width; j++){
            stream >> word;
            matrix_val[i*width+j] = std::stoi(word);
        }
    }
    input_file.close();
}

void Generator_of_Heap(TArgs* args){
    int width = 0;
    int height = 0;
    GetMatrixSize(args, width, height);

    int matrix_val[width*height];

    GetMatrixValues(args, width, height, matrix_val);

    int** matrix = new int*[height];

    int d = 0;
    for(int i = 0; i < height; i++){
        int tmp[width];
        matrix[i] = new int[width];
        for(int j = 0; j < width; j++){
            tmp[j] = matrix_val[d];
            d++;
        }

        for(int j = 0; j < width; j++){
            matrix[i][j] = tmp[j];
        }
    }

    

    bool non_stable = 1;
    bool kcount = 0;
    int count_of_stable = 0;

    int k, iter_count_for_screen = 0;
    if((args->max_iter) == 0){
        k = 1;
    }
    else{
        k = args->max_iter;
        kcount = 1;
    }

    while(k>0){
        count_of_stable = 0;
        if(args->freq != 0){
            if(iter_count_for_screen % args->freq == 0 and iter_count_for_screen != 0){
                std::string filename = std::to_string(iter_count_for_screen);
                filename += ".bmp";

                DoBMPSave(args, filename, width, height, matrix);
            }        
        }

        bool need_to_nw_mtrx = 0;
        bool PushHead = 0;
        bool PushTail = 0;
        bool PushLeft = 0;
        bool PushRight = 0;
                          

        for (int j = 0; j < width; ++j){
            if (matrix[0][j] >= 4){
                PushHead = 1;
            }
        }
        for (int j = 0; j < width; ++j){
            if (matrix[height-1][j] >= 4){
                PushTail = 1;
            }
        }
        for (int j = 0; j < height; ++j){
            if (matrix[j][0] >= 4){
                PushLeft = 1;
            }
        }
        for (int j = 0; j < height; ++j){
            if (matrix[j][width-1] >= 4){
                PushRight = 1;
            }
        }

        need_to_nw_mtrx = PushHead || PushTail || PushLeft || PushRight;
        if(need_to_nw_mtrx){
            matrix = GenerateNewBiggerMatrix(width, height, matrix, PushHead, PushTail, PushLeft, PushRight);
        }
        for(int i = 0; i < height; i++){
            for(int j = 0; j < width; j++){
                if(matrix[i][j] >= 4){
                    if((i-1 >= 0) && (i+1 < height) && ((j-1) >= 0) && (j+1 < width)){
                        matrix[i-1][j] += 1;
                        matrix[i+1][j] += 1;
                        matrix[i][j-1] += 1;
                        matrix[i][j+1] += 1;
                        matrix[i][j] -= 4;
                    }
                }
                else{
                    count_of_stable++;
                }
            }
        } 
        if(count_of_stable == height*width){
            break;
        }   
        
        if(kcount){
            k--;
        } 

        iter_count_for_screen++;
    }
    
    std::string res = "result.bmp";
    args->width = width;
    args->height = height;
    DoBMPSave(args, res, width, height, matrix);
}