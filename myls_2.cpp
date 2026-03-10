#include <iostream>
#include <string>
#include <iomanip>
//#include <stdlib.h> // For free()
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <pwd.h>
#include <cstring>
#include <grp.h>
#include <ctime>

using namespace std;

// function to sort an array of string of some size.
void sort(string n[], int size) {
// added function here

    string temp;

    for(int i = 0; i < size - 1; i++){
        for(int j = i + 1; j < size; j++){
            if(n[i] > n[j]){
                temp = n[i];
                n[i] = n[j];
                n[j] = temp;
            }
        }
    }
}

// function to get permission from mode
string formatPermissions(mode_t mode) {
    string perms(10, '-');

	// part 3: extend the shell to act like ls -l
	if(S_ISDIR(mode)) perms[0]='d';
	else if(S_ISLNK(mode)) perms[0]='l';

	if(mode & S_IRUSR) perms[1]='r';
	if(mode & S_IWUSR) perms[2]='w';
	if(mode & S_IXUSR) perms[3]='x';

	if(mode & S_IRGRP) perms[4]='r';
	if(mode & S_IWGRP) perms[5]='w';
	if(mode & S_IXGRP) perms[6]='x';

	if(mode & S_IROTH) perms[7]='r';
	if(mode & S_IWOTH) perms[8]='w';
	if(mode & S_IXOTH) perms[9]='x';

    return perms;
}

// function to return "[DIR] ", ["SYMLNK]", "[FILE] ", "[OTHER] "
// based on the mode
string fileType(mode_t mode) {
    //return "";
    // part 3: extend the shell to act like ls -l
    if(S_ISDIR(mode)) return "DIR";
    if(S_ISREG(mode)) return "FILE";
    if(S_ISLNK(mode)) return "SYMLINK";
    return "OTHER";
}

// function to format time as [Month name] [day] [hour]:[min]
string formatTime(time_t t) {
    //return "";
    //part 3: extend the shell to act like ls -l
    char buf[80];
    strftime(buf, sizeof(buf), "%b %d %H:%M", localtime(&t));
    return string(buf);
}

int main() {

    char cwd[256];
    string names[256];
    string user_cmd;

    while (1) {

        getcwd(cwd, sizeof(cwd));
        cout << endl << cwd << "> ";

        getline(cin, user_cmd);

        if (user_cmd.substr(0, 2) == "ls") {

            DIR * dir = opendir(cwd);

            if (!dir) {
                cout << "Error openning directory " << cwd << endl;
                return 1;
            }

            struct dirent * dir_entry;
            int p = 0, i = 0;

            while ((dir_entry = readdir(dir)) != 0)
                names[i++] = dir_entry->d_name;

            // sort names alphabetically
            sort(names, i);

            // display directory content

            for (int j = 0; j < i; j++) {
		//part 3: use lsat to pull file information
                // skip files starting with period
		// part 4: modified to include the files starting with a period
                struct stat sb;
                if(lstat(names[j].c_str(), &sb) == -1) {
                    perror("lstat");
                    continue;
                }

                struct passwd *pw = getpwuid(sb.st_uid);
                string owner = (pw) ? pw->pw_name : to_string(sb.st_uid);

                // Display: inode, type, permissions, links, owner, size, last modified, name
                cout << setw(10) << sb.st_ino << " ";               // inode number
                cout << setw(8) << fileType(sb.st_mode) << " ";     // file type
                cout << setw(10) << formatPermissions(sb.st_mode) << " "; // permissions
                cout << setw(4) << sb.st_nlink << " ";              // link count
                cout << setw(10) << owner << " ";                   // owner
                cout << setw(10) << sb.st_size << " ";              // file size
                cout << setw(15) << formatTime(sb.st_mtime) << " "; // last modified
                cout << names[j] << endl;                            // filename
        }

        if (user_cmd == "exit") break;
    }

    return 0;
}
}	  
