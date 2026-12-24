/*
 * KITS Student Rank Calculator
 * First-year engineering C programming project.
 *
 * College: Kavikulaguru Institute of Technology and Science (KITS), Ramtek
 * Branch: CSE (AI/ML)
 *
 * This version is configured for MS1 or MS2: up to five subjects, each out of 20.
 * It calculates results, ranks students by percentage, and displays statistics.
 *
 * Student records are kept in memory for the current run only.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>

#define MAX_STUDENTS 72
#define SUBJECT_COUNT 5
#define NAME_LENGTH 60
#define MAX_MARKS_PER_SUBJECT 20
/* Example threshold only: 35% of 20 = 7. Confirm official exam rules. */
#define PASS_MARKS_PER_SUBJECT 7

typedef struct {
    const char *code;
    const char *name;
    const char *faculty;
} Subject;

static const Subject subjects[SUBJECT_COUNT] = {
    {"CS",  "Communication Skills",                    "Savita Jambhulkar Ma'am"},
    {"PSC", "Problem Solving Using C",                 "S. K. Bhele Sir"},
    {"AA",  "Applied Algebra",                          "Jyoti Badwaik Ma'am"},
    {"BE",  "Biology for Engineers",                    "Savyasachi Sir"},
    {"BEE", "Basics of Electronics Engineering",        "Viplov Dhoke Sir"}
};

typedef struct {
    int roll_number; /* Sequence number 1-72; displayed as CS26001-CS26072. */
    char name[NAME_LENGTH];
    int marks[SUBJECT_COUNT];
    int maximum;
    int total;
    float percentage;
    char grade[3];
    int passed;
} Student;

enum { NA = -1, ABSENT = -2 };
static int exam;

/* Each exam follows the CSV order: CS, PSC, AA, BE, BEE. */
static const struct {
    int roll;
    char name[NAME_LENGTH];
    int marks[2][SUBJECT_COUNT];
} records[] = {
    {1, "SURAKSHA RAHUL SHAMKUWAR", {{19, NA, 18, NA, 11}, {19, NA, 8, NA, 5}}},
    {2, "AGRAVI SANJAY KHOBRAGADE", {{17, NA, 17, NA, 7}, {18, NA, 8, NA, 8}}},
    {3, "MADHAVI RAVINDRA MAHAJAN", {{17, NA, 18, NA, 13}, {19, NA, 16, NA, 13}}},
    {4, "DEEPAK SUBHASH SAYWANKAR", {{7, NA, 1, NA, 5}, {6, NA, 5, NA, 3}}},
    {5, "DIKSHANT GRISMAKUMAR CHOURE", {{7, NA, 2, NA, 1}, {10, NA, 0, NA, 1}}},
    {6, "MAYURI UMESH VAIDYA", {{2, NA, 1, NA, 0}, {7, NA, 0, NA, 2}}},
    {7, "ALOK SURESH PATLE", {{18, NA, 20, NA, 14}, {19, NA, 20, NA, 11}}},
    {8, "SAMIKSHA RAJENDRA BURBANDE", {{ABSENT, NA, 9, NA, 1}, {12, NA, 3, NA, 5}}},
    {9, "RITAKSHI KISHOR KALE", {{16, NA, 14, NA, 10}, {18, NA, 4, NA, 8}}},
    {10, "SUJAL SHAILESH MENGHARE", {{10, NA, 17, NA, 10}, {15, NA, 14, NA, 7}}},
    {11, "GAURI SURESH NARNAWARE", {{8, NA, 4, NA, 3}, {15, NA, 2, NA, 1}}},
    {12, "MAHI PRABHAKAR KURVE", {{16, NA, 15, NA, 5}, {19, NA, 17, NA, 4}}},
    {13, "GITESH RAJESH CHOLE", {{14, NA, 9, NA, 4}, {13, NA, 2, NA, 5}}},
    {14, "BUSHRA KAYYUM SHEIKH", {{18, NA, 20, NA, 6}, {18, NA, 13, NA, 7}}},
    {15, "SHUBH SHRIRAM KULLARKAR", {{4, NA, 0, NA, 0}, {4, NA, 0, NA, 0}}},
    {16, "PRERNA NARAYAN CHAUDHARI", {{18, NA, 18, NA, 7}, {17, NA, 11, NA, 12}}},
    {17, "RUDRAKSH PRASAD KIMMATKAR", {{13, NA, 20, NA, 8}, {16, NA, 4, NA, 6}}},
    {18, "KIRAN HARIDAS WADANDRE", {{8, NA, 4, NA, 2}, {13, NA, 5, NA, 1}}},
    {19, "NITIN NANDKISHOR BHOSKAR", {{11, NA, 0, NA, 0}, {5, NA, 0, NA, 7}}},
    {20, "TRIFUL SHRIBHAGAWAN BAHE", {{6, NA, 0, NA, 1}, {4, NA, 3, NA, 0}}},
    {21, "PRANJAL RAJESH KAREMORE", {{19, NA, 16, NA, 12}, {19, NA, 18, NA, 10}}},
    {22, "KRUSHNA RAJU THAKARE", {{17, NA, 15, NA, 15}, {19, NA, 16, NA, 11}}},
    {23, "RUPALI BALKRUSHNA KOLHE", {{19, NA, 20, NA, 13}, {19, NA, 19, NA, 11}}},
    {24, "HIMANI DHANESHWAR PIPREWAR", {{18, NA, 19, NA, 8}, {19, NA, 19, NA, 10}}},
    {25, "FALGUNI KISHOR MEGHARE", {{11, NA, 8, NA, 6}, {16, NA, 6, NA, 4}}},
    {26, "LAVANYA ABHAY BARDE", {{13, NA, 20, NA, 7}, {19, NA, 11, NA, 8}}},
    {27, "DEVYANI CHANDRASHEKHAR WANJARI", {{11, NA, 7, NA, 4}, {18, NA, 9, NA, 7}}},
    {28, "RUSHIKESH RAVJI GOBADE", {{14, NA, 1, NA, 3}, {13, NA, 0, NA, 1}}},
    {29, "BHIMANSHU PRAMOD PATIL", {{9, NA, 10, NA, 2}, {19, NA, 8, NA, 3}}},
    {30, "SAMRUDDHI SANJAY BORADE", {{17, NA, 19, NA, 12}, {19, NA, 18, NA, 8}}},
    {31, "SHIMPLY PREMDAS MESHRAM", {{8, NA, 0, NA, 0}, {14, NA, 6, NA, 0}}},
    {32, "PURVA ARJUN BAWANKULE", {{14, NA, 17, NA, 11}, {15, NA, 16, NA, 3}}},
    {33, "NANDINI SUBHASH GHATOLE", {{12, NA, 14, NA, 9}, {19, NA, 18, NA, 9}}},
    {34, "MANSI MAHIPAL GAJBHIYE", {{19, NA, 20, NA, 8}, {19, NA, 20, NA, 14}}},
    {35, "NIDHI GANGADHAR MESHRAM", {{ABSENT, NA, ABSENT, NA, ABSENT}, {ABSENT, NA, ABSENT, NA, ABSENT}}},
    {36, "DEVDATT SURYAJI SHINDE", {{ABSENT, NA, 0, NA, ABSENT}, {8, NA, 0, NA, ABSENT}}},
    {37, "TANUSRI MANOJ TODASE", {{9, NA, 10, NA, 2}, {13, NA, 6, NA, 3}}},
    {38, "KARTIK KISAN SHENDE", {{16, NA, 16, NA, 6}, {16, NA, 17, NA, 8}}},
    {39, "VASHESH WASUDEO MADANKAR", {{11, NA, 7, NA, 5}, {13, NA, 6, NA, 3}}},
    {41, "VRUSHABH VASANT DOIFODE", {{15, NA, 17, NA, 10}, {18, NA, 15, NA, 3}}},
    {42, "AADITYA DEVENDRA LOKHANDE", {{15, NA, 20, NA, 7}, {18, NA, 15, NA, 4}}},
    {44, "YASH RATAN BAWANKULE", {{6, NA, 0, NA, 1}, {8, NA, 6, NA, 0}}},
    {45, "PRATIKSHA RAJENDRA SAKORE", {{16, NA, 4, NA, 4}, {17, NA, 2, NA, 2}}},
    {46, "PURVESH HARICHANDRA YELAME", {{7, NA, 7, NA, 1}, {10, NA, 4, NA, 1}}},
    {47, "VEDANT ARJUN BAHE", {{6, NA, 0, NA, 0}, {16, NA, 0, NA, 3}}},
    {48, "SAKSHI KAILASH FUNDE", {{11, NA, 3, NA, 1}, {15, NA, 2, NA, 1}}},
    {49, "SIDDHIK CHANDRASHEKHAR SANGODE", {{16, NA, 12, NA, 0}, {18, NA, 0, NA, 5}}},
    {50, "DEVANSH SANJAY VISHWAKARMA", {{13, NA, 5, NA, 0}, {13, NA, 6, NA, 5}}},
    {51, "OM VIKAS CHAUDHARI", {{14, NA, 14, NA, 0}, {10, NA, 6, NA, 2}}},
    {52, "VIRAG AMAR SHAMBHARKAR", {{16, 20, 14, 16, 7}, {13, 19, 9, NA, 5}}},
    {53, "AKSHAT VIVEK BANTE", {{12, NA, 5, NA, 3}, {17, NA, 5, NA, 4}}},
    {54, "SAMIKSHA DEVIDAS SONTAKKE", {{11, NA, 6, NA, 1}, {17, NA, 7, NA, 4}}},
    {55, "SHREYASH JAYANT KHOBRAGADE", {{8, NA, 4, NA, 0}, {16, NA, 11, NA, 2}}},
    {56, "SAHIL NEMICHAND DHEKWAR", {{7, NA, 11, NA, 1}, {15, NA, 9, NA, 1}}},
    {57, "ASHWIN SHEELKUMAR TIWARI", {{ABSENT, NA, 6, NA, 4}, {15, NA, 7, NA, 2}}},
    {58, "VEDANT BHUPENDRA RAHATE", {{9, NA, 0, NA, 0}, {8, NA, 0, NA, 0}}},
    {59, "AAYUSHI SHIVKUMAR GADRE", {{9, NA, 9, NA, 1}, {12, NA, 5, NA, 2}}},
    {61, "PRASHANT BALKRUSHNA TIWADE", {{16, 19, 20, 12, 17}, {16, 20, 20, NA, 11}}},
    {62, "SPANDAN SUNIL NAVHADE", {{14, NA, 18, NA, 13}, {19, NA, 19, NA, 9}}},
    {63, "VEDANT ASHOK DENDURKAR", {{15, NA, 15, NA, 2}, {19, NA, 10, NA, 5}}},
    {64, "ARYA VIJAY JAIN", {{14, NA, 17, NA, 0}, {19, NA, 18, NA, 9}}},
    {65, "SIDDHESH VAIBHAV MANEKAR", {{17, NA, 17, NA, 7}, {19, NA, 1, NA, 1}}},
    {66, "ZEESHAN AHMAD ABRAR AHMAD FAROOQUI", {{7, NA, 11, NA, 0}, {10, NA, 6, NA, 0}}},
    {67, "SRUSHTI NARSING BASATWAR", {{11, NA, 11, NA, 5}, {15, NA, 5, NA, 4}}},
    {68, "AYUSH RAJESH SHARMA", {{8, NA, 5, NA, 4}, {17, NA, 6, NA, 0}}},
    {70, "AHEIBAM NELSON SINGH", {{19, NA, 17, NA, 15}, {19, NA, 16, NA, 7}}},
    {71, "DHAMMADEEP ROSHAN WAWARE", {{12, NA, 6, NA, 6}, {15, NA, 5, NA, 6}}},
    {72, "ARYA MAHESH POKALE", {{9, NA, 0, NA, 0}, {14, NA, 8, NA, 1}}},
};

static Student students[MAX_STUDENTS];
static int student_count = 0;

static void read_line(const char *prompt, char *buffer, size_t size) {
    printf("%s", prompt);

    if (fgets(buffer, (int)size, stdin) == NULL) {
        printf("\nInput ended. Closing the program.\n");
        exit(EXIT_SUCCESS);
    }

    size_t length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    } else {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* Clear any extra characters from an overlong input line. */
        }
    }
}

static int read_int_range(const char *prompt, int minimum, int maximum) {
    char input[128];

    for (;;) {
        char *end_pointer;
        long value;

        read_line(prompt, input, sizeof(input));
        errno = 0;
        value = strtol(input, &end_pointer, 10);

        while (isspace((unsigned char)*end_pointer)) {
            end_pointer++;
        }

        if (input[0] == '\0' || end_pointer == input || *end_pointer != '\0' ||
            errno != 0 || value < minimum || value > maximum) {
            printf("Please enter a whole number from %d to %d.\n",
                   minimum, maximum);
            continue;
        }

        return (int)value;
    }
}

static int read_roll_number(const char *prompt) {
    char input[128];

    for (;;) {
        read_line(prompt, input, sizeof(input));

        /* Expected format: CS26001 through CS26072. */
        if (strlen(input) == 7 && strncmp(input, "CS26", 4) == 0 &&
            isdigit((unsigned char)input[4]) &&
            isdigit((unsigned char)input[5]) &&
            isdigit((unsigned char)input[6])) {
            int sequence = (input[4] - '0') * 100 +
                           (input[5] - '0') * 10 + (input[6] - '0');
            if (sequence >= 1 && sequence <= MAX_STUDENTS) {
                return sequence;
            }
        }

        printf("Invalid roll number. Enter a number from CS26001 to CS26072.\n");
    }
}

static void print_roll_number(int roll_number) {
    printf("CS26%03d", roll_number);
}

static void read_student_name(char *name, size_t size) {
    for (;;) {
        read_line("Student name: ", name, size);

        int has_text = 0;
        for (size_t i = 0; name[i] != '\0'; i++) {
            if (!isspace((unsigned char)name[i])) {
                has_text = 1;
                break;
            }
        }

        if (!has_text) {
            printf("Name cannot be blank. Please try again.\n");
            continue;
        }

        for (size_t i = 0; name[i] != '\0'; i++) {
            if (name[i] == '\t') {
                name[i] = ' ';
            }
        }
        return;
    }
}

static int find_student_index(int roll_number) {
    for (int i = 0; i < student_count; i++) {
        if (students[i].roll_number == roll_number) {
            return i;
        }
    }
    return -1;
}

static void calculate_result(Student *student) {
    student->maximum = 0;
    student->total = 0;
    student->passed = 1;

    for (int i = 0; i < SUBJECT_COUNT; i++) {
        if (student->marks[i] == NA) continue;
        student->maximum += MAX_MARKS_PER_SUBJECT;
        /* Absences earn zero and fall below the pass threshold. */
        if (student->marks[i] != ABSENT)
            student->total += student->marks[i];
        if (student->marks[i] < PASS_MARKS_PER_SUBJECT) {
            student->passed = 0;
        }
    }

    student->percentage =
        (float)student->total / student->maximum * 100.0f;

    if (!student->passed) {
        strcpy(student->grade, "F");
    } else if (student->percentage >= 90.0f) {
        strcpy(student->grade, "A+");
    } else if (student->percentage >= 80.0f) {
        strcpy(student->grade, "A");
    } else if (student->percentage >= 70.0f) {
        strcpy(student->grade, "B");
    } else if (student->percentage >= 60.0f) {
        strcpy(student->grade, "C");
    } else if (student->percentage >= 50.0f) {
        strcpy(student->grade, "D");
    } else {
        strcpy(student->grade, "E");
    }
}

/* Students with the same percentage receive the same rank. */
static int get_rank(const Student *student) {
    int rank = 1;

    for (int i = 0; i < student_count; i++) {
        if (students[i].percentage > student->percentage) {
            rank++;
        }
    }

    return rank;
}

static void print_student_details(const Student *student) {
    printf("\nStudent: %s\n", student->name);
    printf("Roll number: ");
    print_roll_number(student->roll_number);
    printf("\n");
    printf("---------------------------------------------\n");

    for (int i = 0; i < SUBJECT_COUNT; i++) {
        if (student->marks[i] < 0) {
            printf("%s (%s): %s\n", subjects[i].code, subjects[i].name,
                   student->marks[i] == NA ? "NA" : "ABSENT");
            continue;
        }
        printf("%s (%s): %d/%d\n",
               subjects[i].code, subjects[i].name, student->marks[i],
               MAX_MARKS_PER_SUBJECT);
    }

    printf("Total: %d/%d\n", student->total, student->maximum);
    printf("Percentage: %.2f%%\n", student->percentage);
    printf("Grade: %s\n", student->grade);
    printf("Result: %s\n", student->passed ? "PASS" : "FAIL");
    printf("Class rank: %d\n", get_rank(student));
}

static void add_student(void) {
    if (student_count >= MAX_STUDENTS) {
        printf("\nThe record limit of %d students has been reached.\n",
               MAX_STUDENTS);
        return;
    }

    Student new_student = {0};

    printf("\nAdd a student record\n");
    printf("--------------------\n");

    new_student.roll_number =
        read_roll_number("Roll number (CS26001-CS26072): ");

    if (find_student_index(new_student.roll_number) != -1) {
        printf("That roll number is already in the records.\n");
        return;
    }

    read_student_name(new_student.name, sizeof(new_student.name));

    printf("\nEnter marks out of %d for each assessed subject.\n",
           MAX_MARKS_PER_SUBJECT);
    for (int i = 0; i < SUBJECT_COUNT; i++) {
        char prompt[180];
        snprintf(prompt, sizeof(prompt), "%s - %s (-1 for NA, -2 for ABSENT): ",
                 subjects[i].code, subjects[i].name);
        new_student.marks[i] = read_int_range(prompt, ABSENT, MAX_MARKS_PER_SUBJECT);
    }

    int assessed = 0;
    for (int i = 0; i < SUBJECT_COUNT; i++)
        if (new_student.marks[i] != NA) assessed++;
    if (!assessed) {
        puts("At least one assessed subject is required.");
        return;
    }
    calculate_result(&new_student);
    students[student_count] = new_student;
    student_count++;

    printf("\nRecord added.\n");
    print_student_details(&students[student_count - 1]);
}

static void display_rank_list(void) {
    if (student_count == 0) {
        printf("\nNo records yet. Add a student first.\n");
        return;
    }

    /* Sort indices rather than moving the original student records. */
    int order[MAX_STUDENTS];
    for (int i = 0; i < student_count; i++) {
        order[i] = i;
    }

    for (int i = 0; i < student_count - 1; i++) {
        for (int j = i + 1; j < student_count; j++) {
            if (students[order[j]].percentage >
                students[order[i]].percentage) {
                int temporary = order[i];
                order[i] = order[j];
                order[j] = temporary;
            }
        }
    }

    printf("\nClass rank list\n");
    printf("--------------------------------------------------------------------------\n");
    printf("%-6s %-9s %-22s %-10s %-12s %-7s %-7s\n",
           "Rank", "Roll No.", "Student name", "Total", "Percentage",
           "Grade", "Result");
    printf("--------------------------------------------------------------------------\n");

    for (int i = 0; i < student_count; i++) {
        const Student *student = &students[order[i]];
        printf("%-6d CS26%03d %-22.22s %3d/%-5d %10.2f%% %-7s %-7s\n",
               get_rank(student), student->roll_number, student->name,
               student->total, student->maximum, student->percentage,
               student->grade, student->passed ? "PASS" : "FAIL");
    }
}

static void search_student(void) {
    if (student_count == 0) {
        printf("\nNo records available to search.\n");
        return;
    }

    int roll_number =
        read_roll_number("\nEnter roll number to search (CS26001-CS26072): ");
    int index = find_student_index(roll_number);

    if (index == -1) {
        printf("No student found with roll number CS26%03d.\n", roll_number);
        return;
    }

    print_student_details(&students[index]);
}

static void show_class_summary(void) {
    if (student_count == 0) {
        printf("\nNo records available for the class summary.\n");
        return;
    }

    float sum_percentages = 0;
    int passed_count = 0;
    int topper_index = 0;

    for (int i = 0; i < student_count; i++) {
        sum_percentages += students[i].percentage;

        if (students[i].passed) {
            passed_count++;
        }

        if (students[i].percentage > students[topper_index].percentage) {
            topper_index = i;
        }
    }

    float class_average =
        sum_percentages / student_count;
    float pass_percentage =
        (float)passed_count / student_count * 100.0f;

    printf("\nClass performance summary\n");
    printf("-------------------------\n");
    printf("Students recorded: %d\n", student_count);
    printf("Class average: %.2f%%\n", class_average);
    printf("Students passed: %d\n", passed_count);
    printf("Students failed: %d\n", student_count - passed_count);
    printf("Pass percentage: %.2f%%\n", pass_percentage);
    printf("Topper: %s (Roll No. CS26%03d, %.2f%%)\n",
           students[topper_index].name,
           students[topper_index].roll_number,
           students[topper_index].percentage);
}

static void show_project_info(void) {
    printf("\nKITS Student Rank Calculator\n");
    printf("Kavikulaguru Institute of Technology and Science, Ramtek\n");
    printf("Branch: CSE (AI/ML) | First-year C programming project\n\n");
    printf("Subjects and faculty\n");
    printf("--------------------\n");

    for (int i = 0; i < SUBJECT_COUNT; i++) {
        printf("%s - %s | %s\n",
               subjects[i].code, subjects[i].name, subjects[i].faculty);
    }

    printf("\nProject rules\n");
    printf("-------------\n");
    printf("MS1 or MS2: up to five subjects, each out of %d marks.\n",
           MAX_MARKS_PER_SUBJECT);
    puts("NA is excluded. ABSENT scores zero.");
    printf("Branch roll-number range: CS26001 to CS26072 (72 students).\n");
    printf("Example pass threshold: at least %d/%d in each subject.\n",
           PASS_MARKS_PER_SUBJECT, MAX_MARKS_PER_SUBJECT);
    printf("Grades: A+ (90+), A (80+), B (70+), C (60+), D (50+), E (35+), F (failed subject).\n");
    printf("Pass and grade rules are examples, not official KITS rules.\n");
    printf("Added records are cleared when the program exits.\n");
}

static void show_menu(void) {
    printf("\nKITS Student Rank Calculator\n");
    printf("MS%d | %d students\n", exam + 1, student_count);
    printf("1. Add student marks\n");
    printf("2. View class rank list\n");
    printf("3. Search by roll number\n");
    printf("4. View class summary\n");
    printf("5. About this project\n");
    printf("6. Exit\n");
}

int main(void) {
    printf("KITS Student Rank Calculator\n");
    printf("CSE (AI/ML) | KITS Ramtek\n");
    printf("Roll numbers supported: CS26001 to CS26072\n");

    exam = read_int_range("Select exam (1 = MS1, 2 = MS2): ", 1, 2) - 1;
    for (size_t i = 0; i < sizeof(records) / sizeof(records[0]); i++) {
        Student *student = &students[student_count++];
        student->roll_number = records[i].roll;
        strcpy(student->name, records[i].name);
        memcpy(student->marks, records[i].marks[exam], sizeof(student->marks));
        calculate_result(student);
    }

    for (;;) {
        show_menu();
        int choice = read_int_range("Choose an option (1-6): ", 1, 6);

        switch (choice) {
            case 1:
                add_student();
                break;
            case 2:
                display_rank_list();
                break;
            case 3:
                search_student();
                break;
            case 4:
                show_class_summary();
                break;
            case 5:
                show_project_info();
                break;
            case 6:
                printf("\nThanks for using the KITS Student Rank Calculator.\n");
                return 0;
        }
    }
}
