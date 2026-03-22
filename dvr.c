#include <stdio.h>

struct node {
    int dist[20];
    int from[20];
} route[20];

int main() {
    int dm[20][20];
    int n, i, j, k, count = 0;

    printf("Enter the number of nodes: ");
    scanf("%d", &n);

    printf("Enter the cost matrix (use 999 for infinity):\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            scanf("%d", &dm[i][j]);
            dm[i][i] = 0;
            route[i].dist[j] = dm[i][j];
            route[i].from[j] = j;
        }
    }


    do {
        count = 0;
        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                for (k = 0; k < n; k++) {
                    if (route[i].dist[j] > dm[i][k] + route[k].dist[j]) {
                        route[i].dist[j] = route[i].dist[k] + route[k].dist[j];
                        route[i].from[j] = k;
                        count++;
                    }
                }
            }
        }
    } while (count != 0);

    // Properly Aligned Display
    for (i = 0; i < n; i++) {
        printf("\n-------------------------------------\n");
        printf("       Routing Table for Router %d    \n", i + 1);
        printf("-------------------------------------\n");
        // Using fixed widths (12 spaces) for headers and data
        printf("%-12s %-12s %-12s\n", "Destination", "Next Hop", "Distance");
       
        for (j = 0; j < n; j++) {
            printf("%-12d %-12d %-12d\n", j + 1, route[i].from[j] + 1, route[i].dist[j]);
        }
    }
    printf("-------------------------------------\n");
   
    return 0;
}