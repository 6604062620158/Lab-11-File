#include <stdio.h>
#include <stdlib.h>

#define NO_SCORE 5
#define NO_STUDENT 10

typedef struct {
    char name[16];
    char surname[20];
    int score[NO_SCORE];
    float total;
} Student;

// ฟังก์ชันตามโจทย์เดิม
void readStudentData(Student *);
void findTotalScore(Student *);
float findAverage(Student);
void findLessThanTen(Student);

int main() {
    Student stdList[NO_STUDENT];
    Student tempStd;
    int i;
    char path[] = ".\\lab11\\no2\\std10.dat";
    FILE *fp;

    // 1. รับข้อมูลนักเรียน 10 คน และเขียนลงไฟล์
    fp = fopen(path, "wb"); // wb = write binary
    if (fp == NULL) {
        printf("Error: Cannot create file. Please check if path exists.\n");
        return 1;
    }

    printf("--- Input 10 Students Data ---\n");
    for (i = 0; i < NO_STUDENT; i++) {
        printf("\nStudent #%d\n", i + 1);
        readStudentData(&stdList[i]);
        // เขียนลงไฟล์ทันทีที่รับเสร็จทีละคน
        fwrite(&stdList[i], sizeof(Student), 1, fp);
    }
    fclose(fp);

    // 2. อ่านข้อมูลจากไฟล์มาแสดงผลและคำนวณ
    fp = fopen(path, "rb"); // rb = read binary
    if (fp == NULL) {
        printf("Error: Cannot open file.\n");
        return 1;
    }

    printf("\n\n--- Reading and Processing Data from File ---");
    while (fread(&tempStd, sizeof(Student), 1, fp)) {
        // หาคะแนนรวม
        findTotalScore(&tempStd);
        
        // หาคะแนนเฉลี่ย
        float avg = findAverage(tempStd);
        printf("\n\tAverage score is %.2f", avg);
        
        // หาครั้งที่ได้น้อยกว่า 10
        findLessThanTen(tempStd);
        printf("\n-------------------------------------------");
    }

    fclose(fp);
    return 0;
}

void readStudentData(Student *pStd) {
    int i;
    printf("\tName : ");
    scanf("%s", pStd->name);
    printf("\tSurname : ");
    scanf("%s", pStd->surname);
    for (i = 0; i < NO_SCORE; i++) {
        printf("\tScore %d : ", i + 1);
        scanf("%d", &pStd->score[i]);
    }
}

void findTotalScore(Student *pStd) {
    int i;
    printf("\n\nStudent: %s %s", pStd->name, pStd->surname);
    printf("\n\tScores: ");
    pStd->total = 0.0;
    for (i = 0; i < NO_SCORE; i++) {
        printf("%4d", pStd->score[i]);
        pStd->total += pStd->score[i];
    }
    printf("\n\tTotal score is %.2f", pStd->total);
}

float findAverage(Student s) {
    return (s.total / NO_SCORE);
}

void findLessThanTen(Student s) {
    int i, count = 0;
    printf("\n\tScore less than 10:");
    for (i = 0; i < NO_SCORE; i++) {
        if (s.score[i] < 10) {
            printf(" [Test %d: %d]", i + 1, s.score[i]);
            count++;
        }
    }
    if (count == 0) printf(" None");
}