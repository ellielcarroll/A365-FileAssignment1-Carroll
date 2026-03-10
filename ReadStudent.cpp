// uses fseek() to jump directly to record #3 and reads only that one record
// example of the difference between sequential and random access

#include <iostream>
#include <stdio.h>
using namespace std;

struct Student {
    int id;
    char name[20];
    int age;
};

int main(){

    FILE *fp = fopen("students.db","rb");

    if(!fp){
        cout << "Cannot open file\n";
        return 1;
    }
	Student s;

// read only record #3
fseek(fp, 2 * sizeof(Student), SEEK_SET);

    fread(&s, sizeof(Student), 1, fp);
	
	cout << "Record #3: " << endl;
	cout << "ID: " << s.id << endl;
	cout << "Name: " << s.name << endl;
	cout << "Age: " << s.age << endl;

    fclose(fp);

    return 0;
}
