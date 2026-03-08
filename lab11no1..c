#include <stdio.h>
#include <stdlib.h>

void addRecord(char *addName, int addAge);

int main() {
    char name[64]; 
    int age;
    printf("Enter name: "); 
    scanf("%s", name);
    printf("Enter age: "); 
    scanf("%d", &age);
    
    addRecord(name, age);
    
    return 0;
}

void addRecord(char *addName, int addAge) {
    // ระบุ Path ตามที่โจทย์กำหนด (ใช้ \\ เพื่อแทนเครื่องหมาย \ ใน string)
    char path[] = ".\\lab11\\no1\\first.txt";
    FILE *fp;

    // เปิดไฟล์ด้วยโหมด "a" (Append) 
    // - ถ้าไม่มีไฟล์จะสร้างใหม่
    // - ถ้ามีไฟล์จะเขียนต่อท้าย
    fp = fopen(path, "a");

    // ตรวจสอบว่าเปิดไฟล์สำเร็จหรือไม่ (กรณีโฟลเดอร์ไม่มีอยู่จริงจะ Error)
    if (fp == NULL) {
        printf("Error: Could not open or create file at %s\n", path);
        printf("Please make sure the folder path exists.\n");
        return;
    }

    // เขียนข้อมูลชื่อและอายุลงในไฟล์
    fprintf(fp, "%s %d\n", addName, addAge);

    // ปิดไฟล์ทุกครั้งหลังจากใช้งานเสร็จ
    fclose(fp);

    printf("Record added successfully to %s\n", path);
}