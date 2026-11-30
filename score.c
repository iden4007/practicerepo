#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 30
#define NAME_LEN 50

int main(void)
{
    char names[MAX_STUDENTS][NAME_LEN];
    int scores[MAX_STUDENTS];
    char grades[MAX_STUDENTS];
    int n = 0;

    FILE *fp = fopen("score.txt", "r");
    if (fp == NULL) {
        perror("score.txt 열기 실패");
        return 1;
    }
    while (n < MAX_STUDENTS &&
           fscanf(fp, "%49s %d", names[n], &scores[n]) == 2) {
        n++;
    }
    fclose(fp);

    for (int i = 0; i < n - 1; i++) {
        int max = i;
        for (int j = i + 1; j < n; j++) {
            if (scores[j] > scores[max])
                max = j;
        }
        if (max != i) {
            int tmpScore = scores[i];
            scores[i] = scores[max];
            scores[max] = tmpScore;

            char tmpName[NAME_LEN];
            strcpy(tmpName, names[i]);
            strcpy(names[i], names[max]);
            strcpy(names[max], tmpName);
        }
    }

    int aLimit = (int)(n * 0.3);
    int bLimit = (int)(n * 0.7);
    for (int i = 0; i < n; i++) {
        if (i < aLimit)       grades[i] = 'A';
        else if (i < bLimit)  grades[i] = 'B';
        else                  grades[i] = 'C';
    }

    printf("%-10s %-6s %s\n", "이름", "학점", "점수");
    for (int i = 0; i < n; i++) {
        printf("%-10s %-6c %d\n", names[i], grades[i], scores[i]);
    }

    return 0;
}