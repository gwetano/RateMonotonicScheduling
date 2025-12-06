#include<stdio.h>
#include<math.h>
#include<string.h>
#include<stdlib.h>

#define LEN 100 // I know, I had to make a malloc >:(

int isSchedulable(int n, int T[], int C[]);
int readFromFile(char *task, int *T, int *C);
void sort(int n, char *task, int *T, int *C);

int main(void){
    char task[LEN];
    int T[LEN];
    int C[LEN];
    int n = readFromFile(task, T, C);
    
    // Ordering the tasks according to their priorities
    // less period => higher priority
    sort(n, task, T, C);

    printf(" ______________________\n");
    printf("| Task | T[ms] | C[ms] |\n");
    for(int i = 0; i < n; i++)
        printf("|  %c   |   %d   |   %d   |\n", task[i], T[i], C[i]);
    printf(" ----------------------\n");
    
    
    if(isSchedulable(n, T, C))
        printf("\nSCHEDULABLE\n");
    else
        printf("\nNOT SCHEDULABLE\n");

}

// Necessary Condition
int isSchedulable(int n, int T[], int C[]) {
    int R, I;

    for(int i = n-1; i >= 0; i--){
        I = 0;
        do {
            R = I + C[i];
            if(R > T[i]) return 0;
            I = 0;
            for(int j = 0; j < i; j++){
                I = I + (int)ceil((double)R / T[j]) * C[j];
            }

        } while (I + C[i] > R);
    }
    return 1;
}


void sort(int n, char *task, int *T, int *C){
    int nSwap = 1;
    while (nSwap > 0) {
        nSwap = 0;
        for (int i = 0; i < n-1; i++) {
            if(T[i] > T[i+1]){
                nSwap++;
                
                // swap of the period
                int tmp = T[i];
                T[i] = T[i+1];
                T[i+1] = tmp;
                
                // swap of the execution time
                tmp = C[i];
                C[i] = C[i+1];
                C[i+1] = tmp;
                
                // swap of the task
                char tmpc = task[i];
                task[i] = task[i+1];
                task[i+1] = tmpc;
            }
        }
    }
}


int readFromFile(char *task, int *T, int *C){
    FILE *file = fopen("task.txt","r");
    
    if(file == NULL){
        printf("Open file error\n");
        return 0;
    }
    
    char rdata[LEN];
    int i = 0;
    
    while (fgets(rdata, LEN, file)){
        char *token = strtok(rdata, ",");
        int j = 0;
        
        while(token != NULL){
            // TASK ; PERIOD ; EXECUTION TIME
            switch (j){
                case 0: task[i] = token[0]; break;
                case 1: T[i] = atoi(token); break;
                case 2: C[i] = atoi(token); break;
            }
            j++;
            token = strtok(NULL, ",");
        }
        i++;
    }
    fclose(file);
    return i;
}
