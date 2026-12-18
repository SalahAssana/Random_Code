#include <stdio.h>

int main() {
    // Declare variables to store student scores and total score
    int scores[5];  // assuming 5 students
    int totalScore = 0;
    float averageGrade;

    // Ask user for each student's score
    printf("Enter the scores for 5 students:\n");
    for (int i = 0; i < 5; i++) {
        printf("Student %d: ", i + 1);
        scanf("%d", &scores[i]);
        totalScore += scores[i];
    }

    // Calculate average grade
    averageGrade = (float)totalScore / 5;

    // Print the calculated average grade
    printf("\nAverage Grade: %.2f\n", averageGrade);

    return 0;
}