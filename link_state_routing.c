#include <stdio.h> 
#define INF 999 
 
 
void dijkstra(int adj[10][10], int n, int start) { 
    int dist[10], next[10],vis[10]; 
    int  i, k, min, u; 
 
    for (i = 0; i < n; i++) { 
        dist[i] = INF; 
        next[i] = -1; 
        vis[i]=0; 
    } 
 
    dist[start] = 0; 
 
    for (k = 0; k < n - 1; k++) { 
        min = INF; 
        u = -1; 
 
        for (i = 0; i < n; i++){ 
            if (!vis[i] && dist[i] <= min) { 
                min = dist[i]; 
                u = i; 
            } 
        } 
 
        if (u == -1) break;   // Disconnected graph check 
 
        vis[u] = 1; 
 
        for (i = 0; i < n; i++) 
        {   if (!vis[i] && adj[u][i] && dist[u] != INF && dist[u] + adj[u][i] < dist[i]) 
            { 
 
                dist[i] = dist[u] + adj[u][i]; 
                next[i] = (u == start) ? i : next[u]; 
            } 
        } 
    } 
 
    printf("\nRouter %d:\nDestination\tCost\tNext Hop\n", start); 
 
    for (i = 0; i < n; i++) 
        if (i != start) 
            printf("%d\t\t%d\t%d\n", 
                   i, 
                   dist[i], 
                   (dist[i] >= INF) ? -1 : next[i]); 
} 
 
int main() { 
    int n, i, j, adj[10][10]; 
 
    printf("Enter the number of routers: "); 
    scanf("%d", &n); 
 
    printf("Enter the Cost Matrix (0 for self, 999 for no link):\n"); 
 
    for (i = 0; i < n; i++) 
        for (j = 0; j < n; j++) { 
            scanf("%d", &adj[i][j]); 
        } 
 
    printf("\n--- Routing Tables ---\n"); 
 
    for (i = 0; i < n; i++) 
        dijkstra(adj, n, i); 
 
    return 0; 
} 