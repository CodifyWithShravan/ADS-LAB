#include <stdio.h>

// Function to solve Towers of Hanoi problem
void towersOfHanoi(int n, char source, char destination, char auxiliary) {
    // Base case: if only one disk, move it directly
    if (n == 1) {
        printf("Move disk 1 from %c to %c\n", source, destination);
        return;
    }
    
    // Move n-1 disks from source to auxiliary using destination
    towersOfHanoi(n - 1, source, auxiliary, destination);
    
    // Move the largest disk from source to destination
    printf("Move disk %d from %c to %c\n", n, source, destination);
    
    // Move n-1 disks from auxiliary to destination using source
    towersOfHanoi(n - 1, auxiliary, destination, source);
}

int main() {
    int n;
    
    printf("=== Towers of Hanoi Problem ===\n");
    printf("Enter the number of disks: ");
    scanf("%d", &n);
    
    if (n <= 0) {
        printf("Number of disks must be positive!\n");
        return 1;
    }
    
    printf("\nSolution for %d disks:\n", n);
    printf("A = Source, B = Auxiliary, C = Destination\n\n");
    
    towersOfHanoi(n, 'A', 'C', 'B');
    
    printf("\nTotal moves required: %d\n", (1 << n) - 1);
    
    return 0;
}