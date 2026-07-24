/* employee_records.c
 * A small file-processing utility built using Linux system calls
 * (open, read, write, lseek, close) instead of the standard library
 * functions like fopen/fprintf. It stores employee records of a fixed
 * size so that any record can be reached directly using lseek, without
 * needing to read the whole file.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

struct Employee {
    int id;
    char name[20];
    float salary;
};

int main() {
    int fd;
    struct Employee emp;

    /* Step 1: create the file (overwrite if it already exists) */
    fd = open("employees.dat", O_CREAT | O_RDWR | O_TRUNC, 0644);
    if (fd == -1) {
        perror("open failed");
        exit(1);
    }

    /* Step 2: write 3 employee records one after another */
    struct Employee employees[3] = {
        {1, "Aman", 25000.0},
        {2, "Riya", 30000.0},
        {3, "Karan", 28000.0}
    };

    for (int i = 0; i < 3; i++) {
        write(fd, &employees[i], sizeof(struct Employee));
    }
    printf("3 employee records written to employees.dat\n");

    /* Step 3: update the record for employee id 2 (index 1) directly,
       without rewriting the whole file. Since every record is the same
       fixed size, we can calculate its exact byte offset. */
    struct Employee updated = {2, "Riya", 35000.0};
    lseek(fd, 1 * sizeof(struct Employee), SEEK_SET);
    write(fd, &updated, sizeof(struct Employee));
    printf("Record with id 2 updated with new salary (35000.0)\n");

    /* Step 4: retrieve the record for employee id 3 (index 2) directly */
    lseek(fd, 2 * sizeof(struct Employee), SEEK_SET);
    read(fd, &emp, sizeof(struct Employee));
    printf("Retrieved record -> ID: %d, Name: %s, Salary: %.2f\n",
           emp.id, emp.name, emp.salary);

    close(fd);
    return 0;
}
