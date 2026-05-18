#include <stdio.h> 
#define INF 999 
int main() { 
    int n, i, j, k; 
    int cost[10][10], dist[10][10], next[10][10]; 
    printf("Enter number of routers: "); 
    scanf("%d", &n); 
    printf("Enter cost matrix (999 for infinity):\n"); 
    for (i = 0; i < n; i++) 
    { 
        for (j = 0; j < n; j++) { 
 
           scanf("%d", &cost[i][j]); 
            dist[i][j] = cost[i][j]; 
            if (i == j) next[i][j] = i; 
            else if (cost[i][j] != INF) next[i][j] = j; 
            else next[i][j] = -1; 
        } 
    } 
    for (k = 0; k < n; k++) { 
 
        for (i = 0; i < n; i++) { 
 
            for (j = 0; j < n; j++) { 
 
                if (dist[i][k] + dist[k][j] < dist[i][j]) 
                { 
                    dist[i][j] = dist[i][k] + dist[k][j]; 
                    next[i][j] = next[i][k]; 
 
                } 
             } 
        } 
    } 
 
    for (i = 0; i < n; i++) { 
        printf("\nRouter %d\n", i); 
        printf("Destination Distance NextRouter\n"); 
        for (j = 0; j < n; j++) { 
            printf("%d ", j); 
            if (dist[i][j] >= INF) 
                printf("%d ", -1); 
            else 
                printf("%d ", dist[i][j]); 
            printf("%d\n", next[i][j]); 
        } 
    } 
    printf("Final Cost Matrix:\n "); 
    for (i = 0; i < n; i++) 
        printf("  %d", i); 
    printf("\n---------------------------------\n"); 
 
 
    for (i = 0; i < n; i++) { 
        printf("%d |", i); 
        for (j = 0; j < n; j++) 
            printf("%d  ", dist[i][j]); 
        printf("\n"); 
    } 
    return 0; 
} 
 
