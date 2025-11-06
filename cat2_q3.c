/*Name  kelvin kiplimo 
registration no.ct101/g/2663625
date.06/10/2025
*/
#include <stdio.h>
#include <stdlib.h>

// Function to write 10 integers to input.txt
void writeIntegersToFile() {
    FILE *file = fopen("input.txt", "w");
    if (file == NULL) {
        printf("Error: Could not create input.txt file.\n");
        return;
    }
    
    printf("Enter 10 integers:\n");
    int num;
    
    for (int i = 0; i < 10; i++) {
        printf("Enter integer %d: ", i + 1);
        if (scanf("%d", &num) == 1) {
            fprintf(file, "%d\n", num);
        } else {
            printf("Invalid input. Please enter integers only.\n");
            // Clear input buffer
            while (getchar() != '\n');
            i--; // Retry this input
        }
    }
    
    fclose(file);
    printf("10 integers successfully written to input.txt\n\n");
}

// Function to read integers, calculate sum and average, and write to output.txt
void processAndWriteResults() {
    FILE *inputFile = fopen("input.txt", "r");
    FILE *outputFile = fopen("output.txt", "w");
    
    if (inputFile == NULL) {
        printf("Error: Could not open input.txt for reading.\n");
        return;
    }
    
    if (outputFile == NULL) {
        printf("Error: Could not create output.txt file.\n");
        fclose(inputFile);
        return;
    }
    
    int numbers[10];
    int sum = 0;
    int count = 0;
    
    // Read integers from input file
    printf("Reading integers from input.txt...\n");
    while (count < 10 && fscanf(inputFile, "%d", &numbers[count]) == 1) {
        sum += numbers[count];
        count++;
    }
    
    if (count == 0) {
        printf("Error: No valid integers found in input.txt\n");
        fclose(inputFile);
        fclose(outputFile);
        return;
    }
    
    // Calculate average
    float average = (float)sum / count;
    
    // Write results to output file
    fprintf(outputFile, "Sum: %d\n", sum);
    fprintf(outputFile, "Average: %.2f\n", average);
    
    fclose(inputFile);
    fclose(outputFile);
    
    printf("Results successfully written to output.txt\n\n");
}

// Function to display contents of both files
void displayFileContents() {
    FILE *inputFile = fopen("input.txt", "r");
    FILE *outputFile = fopen("output.txt", "r");
    
    if (inputFile == NULL) {
        printf("Error: Could not open input.txt for reading.\n");
        return;
    }
    
    if (outputFile == NULL) {
        printf("Error: Could not open output.txt for reading.\n");
        fclose(inputFile);
        return;
    }
    
    // Display input.txt contents
    printf("=== Contents of input.txt ===\n");
    int num;
    int count = 0;
    
    while (fscanf(inputFile, "%d", &num) == 1) {
        printf("Number %d: %d\n", ++count, num);
    }
    
    if (count == 0) {
        printf("File is empty or contains no valid integers.\n");
    }
    printf("\n");
    
    // Display output.txt contents
    printf("=== Contents of output.txt ===\n");
    char line[100];
    
    while (fgets(line, sizeof(line), outputFile) != NULL) {
        printf("%s", line);
    }
    
    fclose(inputFile);
    fclose(outputFile);
}

int main() {
    int choice;
    
    do {
        printf("=== Integer File Processing Program ===\n");
        printf("1. Input 10 integers and save to input.txt\n");
        printf("2. Process integers and save results to output.txt\n");
        printf("3. Display contents of both files\n");
        printf("4. Exit\n");
        printf("Enter your choice (1-4): ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n'); // Clear input buffer
            continue;
        }
        
        switch (choice) {
            case 1:
                writeIntegersToFile();
                break;
            case 2:
                processAndWriteResults();
                break;
            case 3:
                displayFileContents();
                break;
            case 4:
                printf("Exiting program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please enter 1-4.\n");
        }
        
        printf("\n");
        
    } while (choice != 4);
    
    return 0;
}