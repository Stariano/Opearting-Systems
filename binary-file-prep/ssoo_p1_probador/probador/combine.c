#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define MAX_STUDENTS 100

// Structure representing a student.
struct alumno{
	char nombre[50];
	int nota;
	int convocatoria;
};

// Comparison function for qsort: sorts by 'nota' in ascending order.
// idea of using qsort was taken from stackoverflow
int compare_alumno(const void *a, const void *b) {
    const struct alumno *al1 = (const struct alumno *)a;
    const struct alumno *al2 = (const struct alumno *)b;
    return (al1->nota - al2->nota);
}


int main(int argc, char *argv[]){
  if (argc != 4) {
        fprintf(stderr, "Usage: %s <course file 1> <course file 2> <output file>\n", argv[0]);
        return -1;
    }

    char *file1 = argv[1];
    char *file2 = argv[2];
    char *outfile = argv[3];

    // Open the first input file.
    int fd1 = open(file1, O_RDONLY);
    if (fd1 < 0) {
        perror("Error opening first input file");
        return -1;
    }

    // Open the second input file.
    int fd2 = open(file2, O_RDONLY);
    if (fd2 < 0) {
        perror("Error opening second input file");
        close(fd1);
        return -1;
    }

    // Array to store student records.
    struct alumno students[MAX_STUDENTS];
    int count = 0;
    ssize_t bytes_read;
    struct alumno temp;

    // Read records from the first file.
    while ((bytes_read = read(fd1, &temp, sizeof(struct alumno))) > 0) {
        if (bytes_read != sizeof(struct alumno)) {
            fprintf(stderr, "Error: Incomplete record in %s\n", file1);
            close(fd1);
            close(fd2);
            return -1;
        }
        if (count >= MAX_STUDENTS) {
            fprintf(stderr, "Error: More than %d students detected\n", MAX_STUDENTS);
            close(fd1);
            close(fd2);
            return -1;
        }
        students[count++] = temp;
    }
    if (bytes_read < 0) {
        perror("Error reading first input file");
        close(fd1);
        close(fd2);
        return -1;
    }

    // Read records from the second file.
    while ((bytes_read = read(fd2, &temp, sizeof(struct alumno))) > 0) {
        if (bytes_read != sizeof(struct alumno)) {
            fprintf(stderr, "Error: Incomplete record in %s\n", file2);
            close(fd1);
            close(fd2);
            return -1;
        }
        if (count >= MAX_STUDENTS) {
            fprintf(stderr, "Error: More than %d students detected\n", MAX_STUDENTS);
            close(fd1);
            close(fd2);
            return -1;
        }
        students[count++] = temp;
    }
    if (bytes_read < 0) {
        perror("Error reading second input file");
        close(fd1);
        close(fd2);
        return -1;
    }

    // Close the input files.
    if (close(fd1) < 0 || close(fd2) < 0) {
        perror("Error closing input files");
        return -1;
    }

    // Sort the array of students by 'nota' (grade) in ascending order.
    qsort(students, count, sizeof(struct alumno), compare_alumno);

    // Open the output file for writing the sorted student list.
    int fd_out = open(outfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd_out < 0) {
        perror("Error opening output file");
        return -1;
    }

    // Write the sorted records to the output binary file.
    for (int i = 0; i < count; i++) {
        ssize_t bytes_written = write(fd_out, &students[i], sizeof(struct alumno));
        if (bytes_written != sizeof(struct alumno)) {
            perror("Error writing to output file");
            close(fd_out);
            return -1;
        }
    }
    if (close(fd_out) < 0) {
        perror("Error closing output file");
        return -1;
    }

    // Calculate statistics for each grade category.
    int count_M = 0, count_S = 0, count_N = 0, count_A = 0, count_F = 0;
    for (int i = 0; i < count; i++) {
        int grade = students[i].nota;
        if (grade == 10)
            count_M++;
        else if (grade == 9)
            count_S++;
        else if (grade == 8 || grade == 7)
            count_N++;
        else if (grade == 6 || grade == 5)
            count_A++;
        else if (grade < 5)
            count_F++;
    }

    // Create the estadisticas.csv file.
    // Not readable like an IF condition but useful operators
    int fd_csv = open("estadisticas.csv", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd_csv < 0) {
        perror("Error opening estadisticas.csv file");
        return -1;
    }

    char buffer[256];
    int len;
    double percent;
    
    // Write statistics for each category:
    percent = (count > 0) ? (count_M * 100.0 / count) : 0;
    len = snprintf(buffer, sizeof(buffer), "M;%d;%.2f%%\n", count_M, percent);
    if (write(fd_csv, buffer, len) != len) {
        perror("Error writing estadisticas.csv");
        close(fd_csv);
        return -1;
    }
    
    percent = (count > 0) ? (count_S * 100.0 / count) : 0;
    len = snprintf(buffer, sizeof(buffer), "S;%d;%.2f%%\n", count_S, percent);
    if (write(fd_csv, buffer, len) != len) {
        perror("Error writing estadisticas.csv");
        close(fd_csv);
        return -1;
    }
    
    percent = (count > 0) ? (count_N * 100.0 / count) : 0;
    len = snprintf(buffer, sizeof(buffer), "N;%d;%.2f%%\n", count_N, percent);
    if (write(fd_csv, buffer, len) != len) {
        perror("Error writing estadisticas.csv");
        close(fd_csv);
        return -1;
    }
    
    percent = (count > 0) ? (count_A * 100.0 / count) : 0;
    len = snprintf(buffer, sizeof(buffer), "A;%d;%.2f%%\n", count_A, percent);
    if (write(fd_csv, buffer, len) != len) {
        perror("Error writing estadisticas.csv");
        close(fd_csv);
        return -1;
    }
    
    percent = (count > 0) ? (count_F * 100.0 / count) : 0;
    len = snprintf(buffer, sizeof(buffer), "F;%d;%.2f%%\n", count_F, percent);
    if (write(fd_csv, buffer, len) != len) {
        perror("Error writing estadisticas.csv");
        close(fd_csv);
        return -1;
    }
    
    if (close(fd_csv) < 0) {
        perror("Error closing estadisticas.csv file");
        return -1;
    }

    return 0;
}
