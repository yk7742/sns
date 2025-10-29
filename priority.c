#include <stdio.h>  

int main() {      
    int i, sum = 0, n, bt[20], tat[20], wt[20], p[20], priority[20], temp;  
    int gt[20], time[20], l = 0, k = 1; 
    float wt_avg = 0, tat_avg = 0;                

    printf("\nEnter the number of Processes (Max 20): ");      
    scanf("%d", &n);  

    printf("\nEnter the Burst Time and Priority of Each Process:\n");  
    for (int j = 0; j < n; j++) {          
        p[j] = j + 1;          
        printf("P%d : ", j + 1);            
        scanf("%d %d", &bt[j], &priority[j]);  
    }  

    
    for (i = 0; i < n - 1; i++) {          
        for (int j = 0; j < n - i - 1; j++) {              
            if (priority[j] > priority[j + 1]) {                 
                temp = priority[j];                 
                priority[j] = priority[j + 1];                 
                priority[j + 1] = temp;  

                temp = bt[j];                 
                bt[j] = bt[j + 1];                 
                bt[j + 1] = temp;    

                temp = p[j];                  
                p[j] = p[j + 1];                 
                p[j + 1] = temp;  
            }  
        }  
    }  

    
    sum = 0;
    for (i = 0; i < n; i++) {        
        sum += bt[i];          
        tat[i] = sum;          
        wt[i] = tat[i] - bt[i];         
        wt_avg += wt[i];            
        tat_avg += tat[i];  

        gt[l++] = p[i];    
        time[k++] = sum;   
    }  

    wt_avg /= n;      
    tat_avg /= n;  

    printf("\nProcess\tBurst Time\tPriority\tWaiting Time\tTurnaround Time\n");  
    for (i = 0; i < n; i++)  
        printf("P%d\t\t%d\t\t%d\t\t%d\t\t%d\n", p[i], bt[i], priority[i], wt[i], tat[i]);    

    printf("\nAverage Waiting Time: %.2f ms", wt_avg);  
    printf("\nAverage Turnaround Time: %.2f ms\n", tat_avg);  

    
    printf("\n\n\t\t\tGantt Chart\n\n");  
    printf("-------------------------------------------------\n");     
    for (i = 0; i < l; i++)          
        printf("|\tP%d\t", gt[i]);      
    printf("|\n");  
    printf("-------------------------------------------------\n");     
    for (i = 0; i < k; i++)          
        printf("%d\t\t", time[i]);      
    printf("\n-------------------------------------------------\n");  

    return 0;  
}
