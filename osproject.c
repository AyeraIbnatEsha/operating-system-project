#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
int main() {
FILE *filePointer;
char data[100] = "I am currently pursuing BSc. in CSE";
char filename[100];
int choice;
printf("Choose an option:\n"
"1 - Create a new file\n"
"2 - Open an existing file\n"
"3 - Rename a file\n"
"4 - Search for a file\n"
"5 - Delete a file\n");
scanf("%d", &choice);
switch (choice) {
case 1: {
printf("Enter the filename to create:\n");
scanf("%s", filename);filePointer = fopen(filename, "w");
if (filePointer == NULL) {
perror("Error in creating file!");
exit(EXIT_FAILURE);
}
if (strlen(data) > 0) {
fputs(data, filePointer);
fputs("\n", filePointer);
}
fclose(filePointer);
printf("File created successfully!\n");
break;
}
case 2: {
printf("Enter the filename to open:\n");
scanf("%s", filename);
filePointer = fopen(filename, "r");
if (filePointer == NULL) {
perror("Error in opening file!");
exit(EXIT_FAILURE);
}
char c;
while ((c = fgetc(filePointer)) != EOF) {
putchar(c);
}
fclose(filePointer);
break;
}
case 3: {
char newFilename[100];
printf("Enter the old filename:\n");
scanf("%s", filename);

printf("Enter the new filename:\n");
scanf("%s", newFilename);
if (rename(filename, newFilename) != 0) {
perror("Error in renaming file!");
exit(EXIT_FAILURE);
}
printf("File renamed successfully!\n");
break;
}
case 4: {
DIR *dir;
struct dirent *entry;
char *dirPath = ".";
int fileFound = 0;
dir = opendir(dirPath);
if (dir == NULL) {
perror("Error in opening directory!");
exit(EXIT_FAILURE);
}
printf("Enter the filename to search for:\n");
scanf("%s", filename);
while ((entry = readdir(dir)) != NULL) {
if (strcmp(entry->d_name, filename) == 0) {
printf("File found!\n");
fileFound = 1;
break;
}
}
if (fileFound == 0) {
printf("File not found!\n");
}
closedir(dir);break;
}
case 5: {
printf("Enter the filename to delete:\n");
scanf("%s", filename);
if (remove(filename) != 0) {
perror("Error in deleting file!");
exit(EXIT_FAILURE);
}
printf("File deleted successfully!\n");
break;
}
default:
printf("Invalid option!\n");
break;
}
     return 0;
}