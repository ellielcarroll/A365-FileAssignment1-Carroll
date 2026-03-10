
// creates a binary file students.db that stores 5 student records (id, name, age)
// using fwrite()

#include <iostream>
#include <stdio.h>
using namespace std;

struct Student {
    int id;
    char name[20];
    int age;
};

int main() {

    FILE *fp;
    Student s[5];

    // student records

	s[0].id = 1; strcpy(s[0].name, "Abby"); s[0].age = 20;
	s[1].id = 2; strcpy(s[1].name, "Gracie"); s[1].age = 21;
	s[2].id = 3; strcpy(s[2].name, "Katie"); s[2].age = 22;
	s[3].id = 4; strcpy(s[3].name, "Jaimie"); s[3].age = 23;
	s[4].id = 5; strcpy(s[4].name, "Finlay"); s[4].age = 24;

fp = fopen("students.db","wb");

    if(fp == NULL){
        cout << "File cannot be opened\n";
        return 1;
    }

    fwrite(s, sizeof(Student), 5, fp);

    fclose(fp);

    cout << "Students written to file\n";

    return 0;
}
