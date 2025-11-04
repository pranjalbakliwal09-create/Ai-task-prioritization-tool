#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct Task {
    char name[50];
    int start;
    int end;
    int importance;
    int duration;
};

void activitySelection(struct Task tasks[], int n) {
    int i, j;
    struct Task temp;

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (tasks[i].end > tasks[j].end) {
                temp = tasks[i];
                tasks[i] = tasks[j];
                tasks[j] = temp;
            }
        }
    }

    printf("\nNon-overlapping Tasks (Activity Selection):\n");
    int last_end = -1;
    for (i = 0; i < n; i++) {
        if (tasks[i].start >= last_end) {
            printf("%s (%d - %d)\n", tasks[i].name, tasks[i].start, tasks[i].end);
            last_end = tasks[i].end;
        }
    }
}

void fractionalKnapsack(struct Task tasks[], int n, int totalTime) {
    int i, j;
    struct Task temp;

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            float ratio1 = (float)tasks[i].importance / tasks[i].duration;
            float ratio2 = (float)tasks[j].importance / tasks[j].duration;
            if (ratio1 < ratio2) {
                temp = tasks[i];
                tasks[i] = tasks[j];
                tasks[j] = temp;
            }
        }
    }

    float usedTime = 0, totalValue = 0;
    printf("\nOptimized Tasks within %d hours:\n", totalTime);

    for (i = 0; i < n; i++) {
        if (usedTime + tasks[i].duration <= totalTime) {
            printf("%s: 100%% done → Value = %d\n", tasks[i].name, tasks[i].importance);
            usedTime += tasks[i].duration;
            totalValue += tasks[i].importance;
        } else {
            float remain = totalTime - usedTime;
            if (remain > 0) {
                float fraction = remain / tasks[i].duration;
                printf("%s: %.0f%% done → Value = %.1f\n", tasks[i].name, fraction * 100, tasks[i].importance * fraction);
                totalValue += tasks[i].importance * fraction;
                usedTime = totalTime;
            }
            break;
        }
    }

    printf("Total Importance Value = %.1f\n", totalValue);
}

void maxSumSubarray(int scores[], int n) {
    int maxSum = scores[0];
    int currentSum = scores[0];
    int start = 0, end = 0, tempStart = 0;

    for (int i = 1; i < n; i++) {
        if (scores[i] > currentSum + scores[i]) {
            currentSum = scores[i];
            tempStart = i;
        } else {
            currentSum += scores[i];
        }

        if (currentSum > maxSum) {
            maxSum = currentSum;
            start = tempStart;
            end = i;
        }
    }

    printf("\nPeak Productivity Window: Hour %d to %d\n", start, end);
    printf("Maximum Productivity Score: %d\n", maxSum);
}

int main() {
    srand(time(0));
    int n;
    printf("AI TASK PRIORITIZATION TOOL (C Version)\n");
    printf("----------------------------------------\n");

    printf("How many tasks do you have? ");
    scanf("%d", &n);

    struct Task tasks[n];

    for (int i = 0; i < n; i++) {
        printf("\nEnter details for Task %d:\n", i + 1);
        printf("Name: ");
        scanf("%s", tasks[i].name);
        printf("Start time (e.g. 9): ");
        scanf("%d", &tasks[i].start);
        printf("End time (e.g. 11): ");
        scanf("%d", &tasks[i].end);
        printf("Importance (1-100): ");
        scanf("%d", &tasks[i].importance);
        tasks[i].duration = tasks[i].end - tasks[i].start;
    }

    printf("\nAll Tasks:\n");
    for (int i = 0; i < n; i++) {
        printf("%s | %d-%d | Importance=%d\n", tasks[i].name, tasks[i].start, tasks[i].end, tasks[i].importance);
    }

    activitySelection(tasks, n);

    int totalTime;
    printf("\nEnter total available time (hours): ");
    scanf("%d", &totalTime);
    fractionalKnapsack(tasks, n, totalTime);

    int hours;
    printf("\nHow many hours of productivity do you want to analyze? ");
    scanf("%d", &hours);

    int scores[hours];
    printf("\nGenerating random productivity scores between -5 and 10...\n");
    for (int i = 0; i < hours; i++) {
        scores[i] = (rand() % 16) - 5;
        printf("Hour %d → Score: %d\n", i, scores[i]);
    }

    maxSumSubarray(scores, hours);

    printf("\nTask Prioritization Completed Successfully!\n");
    return 0;
}
