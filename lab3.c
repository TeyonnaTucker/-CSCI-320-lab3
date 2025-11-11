#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include "lab3.h"

extern int** sudoku_board;
int* worker_validation;

#define total_threads 27

int** read_board_from_file(char* filename){
    FILE *fp = NULL;
    int** board = NULL;
    fp = fopen(filename, "r");
    
    if (fp == NULL){
        printf("Could not open file");
        return NULL;
    }
    
    //memory for each row
    board = (int**)malloc(sizeof(int*)*ROW_SIZE);
    
    //columns
    for(int row = 0; row < ROW_SIZE; row++){
        board[row] = (int*)malloc(sizeof(int)*COL_SIZE);
    }
        
    //read file
    for(int row = 0; row < ROW_SIZE; row++){ 
        for(int col = 0; col < COL_SIZE; col++){
            int num;
            
            //fix comma issue h
            if (col < COL_SIZE - 1) {
                
                if (fscanf(fp, " %d,", &num) != 1) {
                    fclose(fp);
                    
                    //free memory
                    for (int r = 0; r <= row; r++) free(board[r]);
                    free(board);
                    return NULL;
                }
            } 
            else {
                
                //newline instead of comma
                if (fscanf(fp, " %d", &num) != 1) {
                    fclose(fp);
                    
                    for (int r = 0; r <= row; r++) free(board[r]);
                    free(board);
                    return NULL;
                }
            }
            board[row][col] = num;
        }
}

    
    fclose(fp);
    return board;



}

void* validate_rcb(void* arg){
    param_struct* params = (param_struct*) arg;
    int section_id = params->id;
    int is_valid = 1;
    int found[10] = {0};
    
    //check rows
    if(section_id < ROW_SIZE){
        int row = section_id;
        
        for(int column = 0; column < ROW_SIZE; column++){
            int num = sudoku_board[row][column];
            if(num < 1 || num > 9 || found[num] == 1){
                is_valid = 0;
                break;
            }
            
            found[num] = 1;
        }
    }
    
    //check columns
    else if(section_id < 18){
        int col = section_id - 9;
        
        for(int row = 0; row < ROW_SIZE; row++){
            int num = sudoku_board[row][col];
            if(num < 1 || num > 9 || found[num] == 1){
                is_valid = 0;
                break;
            }
            found[num] = 1;
        }
    }
    
    //check boxes
    else {
        int box_id = section_id - 18;
        int row_start_points[]= {0,0,0,3,3,3,6,6,6};
        int col_start_points[]= {0,3,6,0,3,6,0,3,6};
        int start_row = row_start_points[box_id];
        int start_col = col_start_points[box_id];
        
        for(int i = start_row; i < start_row + 3; i++){
            for(int j = start_col; j < start_col + 3; j++){
                int num = sudoku_board[i][j];
                if(num < 1 || num > 9 || found[num] == 1){
                    is_valid = 0;
                    break;
                }
                found[num] = 1;
            }
            
            if(!is_valid) break;
        }
    }
    
    worker_validation[section_id] = is_valid;
    //free(params);
    pthread_exit(NULL);
}

int is_board_valid(){
    pthread_t* tid;  /* the thread identifiers */
    pthread_attr_t attr;
    param_struct* parameter;
    
    //allocate memory for worker validation array
    worker_validation =(int*) malloc(sizeof(int)*total_threads);
    tid = (pthread_t*) malloc(sizeof(pthread_t)*total_threads);
    pthread_attr_init(&attr);
    
    //create 27 threads to for 9 rows and columns, and 9 boxes
    for(int i = 0; i < total_threads; i++){
        parameter = (param_struct*) malloc(sizeof(param_struct));
        parameter->id =i;
        pthread_create(&tid[i], &attr, validate_rcb, (void*) parameter);
    }
    
    //wait
    for(int i = 0; i < total_threads; i++){
        pthread_join(tid[i], NULL); }
    
    //check if everything is valid
    for(int i = 0; i <total_threads; i++){
        if(worker_validation[i] == 0){
            return 0; 
        }
    
}
return 1;
}

    
  
