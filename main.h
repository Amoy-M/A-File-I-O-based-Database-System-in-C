//Amoy Marshalleck
//12-12-22
//Final Project
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "leak_detector_c.h"

typedef struct Student{

  int ID;
  char *f_name;//we must need malloc to store any here
  //char *f_name = (char*) malloc(50 * sizeof(char)); 
  char *l_name;//we must need malloc to store any here
  //char *l_name = (char*) malloc(50 * sizeof (char)); 
  int b_year;
  int b_month;
  int b_day;
} Student;

//it contains course id (single word string), course name (single word string with a maximum of 50 characters), and total credit (float).
//As the total number of courses in this file is not known before reading the file, you need to use dynamic memory allocation based on the number of courses in the file.
typedef struct Course{

  char ID[50];
  //char *ID;
  char course_name[50];
  //char *c_name;
  float total_credit;

} Course, Courses;

//This file contains the students' enrollment. It contains student id, course id, semester (single word string), and score (float).  
//As the total number of enrollment records in this file is not known before reading the file, you need to use dynamic memory allocation based on the number of enrollment records in the file. You can assume there cannot be more than 100 distinct semesters in this file (this number will be very useful during the count student_semester command shown below).
typedef struct Enrollment{

  int student_ID;
  char course_ID[50];
  char semester[50];
  float score;
} Enrollment, Enrollments;


Student* loadStudents(int *numStudents);

Enrollment* loadEnrollment(int *numEnrollments);

Course*  loadCourses(int *numCourses);

void menu(Student *ArrayOfStudents, int amountStudents, Courses *ArrayOfCourses, int amountCourses, Enrollments *ArrayOfEnrollments, int amountEnrolls);

char Letter_Grade(float grade);

void free_memory(Student *Student_List, int total_students);

void Swap(Student *swap1, Student *swap2);

//char getLastSpecifier(char str[], char end_str[]);