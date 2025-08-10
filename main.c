//Amoy Marshalleck
//12-12-22
//Final Project
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "main.h"
#include "leak_detector_c.h" //immediately after including all the header files

char studentfile[31], coursefile[31], enrollmentfile[31];

int main(void) {

  atexit(report_mem_leak); //add this line to your code

  //char x;
  //while((x=getchar() != '\n') && x != EOF);
  scanf("%s %s %s", studentfile, coursefile, enrollmentfile);

  //printf("%s %s %s\n", studentfile, coursefile, enrollmentfile);

  printf("==================\n");

  Student *StuList;
  int total_students;
  StuList = loadStudents(&total_students);

  Course *CourList;
  int total_courses;
  CourList = loadCourses(&total_courses);

  Enrollment *EnrollList;
  int total_enrollments;
  EnrollList = loadEnrollment(&total_enrollments);

  menu(StuList, total_students, CourList, total_courses, EnrollList, total_enrollments);

  free_memory(StuList, total_students);
  free(CourList);
  free(EnrollList);
  
  return 0;
}

//numStudents will receive a reference from the caller and will update the referenced variable according to the total number of students in the file. The function will dynamically allocate an array of students based on the number of students available in the file, fill up the array and then return array. The fopen and fclose should be part of this function.
Student* loadStudents(int *numStudents){

  //char x[31];
  //strcpy(x, studentfile);
  
  Student* student_list = NULL;
  FILE *student_file = fopen(studentfile, "r");
  fscanf(student_file, "%d", numStudents);

  student_list = (Student*) malloc(sizeof(Student) * (*numStudents));
  
  for(int i = 0; i < *numStudents; i++){

    fscanf(student_file, "%d", &student_list[i].ID);
    
    char student_file_fname[51];
    fscanf(student_file, "%s", student_file_fname);
    student_list[i].f_name = (char*) malloc(sizeof(char) * (strlen(student_file_fname)+1));
    strcpy(student_list[i].f_name, student_file_fname);

    char student_file_lname[51];
    fscanf(student_file, "%s", student_file_lname);
    student_list[i].l_name = (char*) malloc(sizeof(char) * (strlen(student_file_lname)+1));
    strcpy(student_list[i].l_name, student_file_lname);

    fscanf(student_file, "%d", &student_list[i].b_day);

    fscanf(student_file, "%d", &student_list[i].b_month);

    fscanf(student_file, "%d", &student_list[i].b_year);
  }
  
  fclose(student_file);
  return student_list;
}

//Similarly, this function loads courses from the file into a dynamically allocated array of Couse and returns it. The fopen and fclose should be part of this function.
Course*  loadCourses(int *numCourses){

  Course* course_list = NULL;
  FILE *course_file = fopen(coursefile, "r");
  fscanf(course_file, "%d", numCourses);

  course_list = (Course*) malloc(sizeof(Course) * (*numCourses));
  
  for(int i = 0; i < *numCourses; i++){

    fscanf(course_file, "%s", course_list[i].ID);
    
    fscanf(course_file, "%s", course_list[i].course_name);

    fscanf(course_file, "%f", &course_list[i].total_credit);
  }
  
  fclose(course_file);
  return course_list;
}

//Similar to the loadStudents function, this function loads the enrollment records and returns a dynamically allocated array for the enrollment with all the data loaded in it and also updates the numEnrollments reference. The fopen and fclose should be part of this function.
Enrollment* loadEnrollment(int *numEnrollments){

  Enrollment* enrollment_list = NULL;
  FILE *enrollment_file = fopen(enrollmentfile, "r");
  fscanf(enrollment_file, "%d", numEnrollments);

  enrollment_list = (Enrollment*) malloc(sizeof(Enrollment) * (*numEnrollments));
  
  for(int i = 0; i < *numEnrollments; i++){

    fscanf(enrollment_file, "%d", &enrollment_list[i].student_ID);
    
    fscanf(enrollment_file, "%s", enrollment_list[i].course_ID);

    fscanf(enrollment_file, "%s", enrollment_list[i].semester);

    fscanf(enrollment_file, "%f", &enrollment_list[i].score);
  }
  
  fclose(enrollment_file);
  return enrollment_list;
}

//This function should be called from the main function after loading the array and all the commands should be handled in this function in addition to the other functions. It receives all the arrays and their counts.
void menu(Student *ArrayOfStudents, int amountStudents, Courses *ArrayOfCourses, int amountCourses, Enrollments *ArrayOfEnrollments, int amountEnrolls){

  //search_students: This command asks the user for another option. The options are:
    //lname: This option asks for a student's last name and displays all the information of the students with the given last name. The information includes Student ID, Full Name, Date of birth., list of courses, semester, score, and letter grade.

  char command_line[51];
  char x;
  
  //printf("------------------\n");

  while(strcmp(command_line, "exit") != 0){
    
    while((x=getchar() != '\n') && x != EOF);
    scanf("%[^\n]s", command_line);

    int found_count = 0;

    FILE *query;
    query = fopen("query.txt", "w+");
    fprintf(query, "%s", command_line);
    rewind(query);
    printf("------------------\n");

    char main_command[51];
    fscanf(query, "%s", main_command);
    //printf("%s\n", main_command);

    if(strcmp(main_command, "search_students") == 0){

      char sub_command[51];
      fscanf(query, "%s", sub_command);

      if(strcmp(sub_command, "lname") == 0){

        char lname[51];
        fscanf(query, "%s", lname);
        
        for(int i = 0; i < amountStudents; i++){
  
          if(strcmp(lname, ArrayOfStudents[i].l_name) == 0){
            found_count++;
  
            printf("%d %s %s %d/%d/%d\n", ArrayOfStudents[i].ID, ArrayOfStudents[i].f_name, ArrayOfStudents[i].l_name, ArrayOfStudents[i].b_month, ArrayOfStudents[i].b_day, ArrayOfStudents[i].b_year);
  
            for(int j = 0; j < amountEnrolls; j++){
  
              if(ArrayOfStudents[i].ID == ArrayOfEnrollments[j].student_ID){
  
                for(int k = 0; k < amountCourses; k++){
  
                  if(strcmp(ArrayOfEnrollments[j].course_ID, ArrayOfCourses[k].ID) == 0){
  
                    printf("%s %s %s %.0f %c\n", ArrayOfCourses[k].ID, ArrayOfCourses[k].course_name, ArrayOfEnrollments[j].semester, ArrayOfEnrollments[j].score, Letter_Grade(ArrayOfEnrollments[j].score));
                  }
                }
              }
            }
            
            printf("------------------\n");
          }
        }

        if(found_count == 0){

          printf("not found.\n");
          printf("------------------\n");
        }
      }

      if(strcmp(sub_command, "id") == 0){

        int id;
        fscanf(query, "%d", &id);

        for(int i = 0; i < amountStudents; i++){
  
          if(id == ArrayOfStudents[i].ID){
            found_count++;
  
            printf("%d %s %s %d/%d/%d\n", ArrayOfStudents[i].ID, ArrayOfStudents[i].f_name, ArrayOfStudents[i].l_name, ArrayOfStudents[i].b_month, ArrayOfStudents[i].b_day, ArrayOfStudents[i].b_year);
  
            for(int j = 0; j < amountEnrolls; j++){
  
              if(ArrayOfStudents[i].ID == ArrayOfEnrollments[j].student_ID){
  
                for(int k = 0; k < amountCourses; k++){
  
                  if(strcmp(ArrayOfEnrollments[j].course_ID, ArrayOfCourses[k].ID) == 0){
  
                    printf("%s %s %s %.0f %c\n", ArrayOfCourses[k].ID, ArrayOfCourses[k].course_name, ArrayOfEnrollments[j].semester, ArrayOfEnrollments[j].score, Letter_Grade(ArrayOfEnrollments[j].score));
                  }
                }
              }
            }
  
            printf("------------------\n");
          }
        }

        if(found_count == 0){

          printf("not found\n");
          printf("------------------\n");
        }
      }

      if(strcmp(sub_command, "byear") == 0){

        int byear = 0;
        fscanf(query, "%d", &byear);

        for(int i = 0; i < amountStudents; i++){
          
          if(byear == ArrayOfStudents[i].b_year){
            found_count++;
  
            printf("%d %s %s %d/%d/%d\n", ArrayOfStudents[i].ID, ArrayOfStudents[i].f_name, ArrayOfStudents[i].l_name, ArrayOfStudents[i].b_month, ArrayOfStudents[i].b_day, ArrayOfStudents[i].b_year);
  
            for(int j = 0; j < amountEnrolls; j++){
  
              if(ArrayOfStudents[i].ID == ArrayOfEnrollments[j].student_ID){
  
                for(int k = 0; k < amountCourses; k++){
  
                  if(strcmp(ArrayOfEnrollments[j].course_ID, ArrayOfCourses[k].ID) == 0){
  
                    printf("%s %s %s %.0f %c\n", ArrayOfCourses[k].ID, ArrayOfCourses[k].course_name, ArrayOfEnrollments[j].semester, ArrayOfEnrollments[j].score, Letter_Grade(ArrayOfEnrollments[j].score));
                  }
                }
              }
            }
  
            printf("------------------\n");
          }
        }

        if(found_count == 0){

          printf("not found\n");
          printf("------------------\n");
        }
      }
    }

    if(strcmp(main_command, "search_course") == 0){

      char sub_command[51];
      fscanf(query, "%s", sub_command);

      if(strcmp(sub_command, "cid") == 0){

        char specifier[51];
        fscanf(query, "%s", specifier);

        for(int i = 0; i < amountCourses; i++){
  
          if(strcmp(ArrayOfCourses[i].ID, specifier) == 0){
            found_count++;
  
            printf("%s %.0f\n", ArrayOfCourses[i].course_name, ArrayOfCourses[i].total_credit);
  
            for(int j = 0; j < amountEnrolls; j++){
  
              if(strcmp(ArrayOfCourses[i].ID, ArrayOfEnrollments[j].course_ID) == 0){
  
                for(int k = 0; k < amountStudents; k++){
  
                  if(ArrayOfEnrollments[j].student_ID == ArrayOfStudents[k].ID){
  
                    printf("%s %s %s %.0f %c\n", ArrayOfStudents[k].f_name,  ArrayOfStudents[k].l_name, ArrayOfEnrollments[j].semester, ArrayOfEnrollments[j].score, Letter_Grade(ArrayOfEnrollments[j].score));
                  }
                }
              }
            }
          }
        }

        if(found_count == 0){

          printf("not found\n");
        }

        printf("------------------\n");
      }

      if(strcmp(sub_command, "cid_semester") == 0){

        char specifier_course[51];
        char specifier_semester[51];
        fscanf(query, "%s", specifier_course);
        fscanf(query, "%s", specifier_semester);

        for(int i = 0; i < amountCourses; i++){
  
          if(strcmp(ArrayOfCourses[i].ID, specifier_course) == 0){
  
            printf("%s %.0f\n", ArrayOfCourses[i].course_name, ArrayOfCourses[i].total_credit);
  
            for(int j = 0; j < amountEnrolls; j++){
  
              if(strcmp(ArrayOfCourses[i].ID, ArrayOfEnrollments[j].course_ID) == 0 && strcmp(specifier_semester, ArrayOfEnrollments[j].semester) == 0){
                found_count++;
  
                for(int k = 0; k < amountStudents; k++){
  
                  if(ArrayOfEnrollments[j].student_ID == ArrayOfStudents[k].ID){
  
                    printf("%s %s %s %.0f %c\n", ArrayOfStudents[k].f_name,  ArrayOfStudents[k].l_name, ArrayOfEnrollments[j].semester, ArrayOfEnrollments[j].score, Letter_Grade(ArrayOfEnrollments[j].score));
                  }
                }
              }
            }
          }
        }

        if(found_count == 0){

          printf("not found\n");
        }
        
        printf("------------------\n");
      }
    }

    if(strcmp(main_command, "add_course") == 0){

      char specifier_course_ID[51];
      char specifier_course_name[51];
      int specifier_course_credits;
      fscanf(query, "%s", specifier_course_ID);
      fscanf(query, "%s", specifier_course_name);
      fscanf(query, "%d", &specifier_course_credits);
      
      for(int i = 0; i < amountCourses; i++){
  
        if(strcmp(specifier_course_ID, ArrayOfCourses[i].ID) == 0){
  
          printf("violation of course id uniqueness. Cannot add the record.\n");
          break;
          
        } else if(strcmp(specifier_course_ID, ArrayOfCourses[i].ID) != 0 && i == amountCourses-1){
  
          FILE *course_file = fopen(coursefile, "r+");
          fprintf(course_file, "%d", ++amountCourses);
          //rewind(coursefile);
          fseek(course_file, 0, SEEK_END);
  
          //to take out "add_course" from the array
          
  
          fprintf(course_file, "\n%s %s %d", specifier_course_ID, specifier_course_name, specifier_course_credits);
          
          fclose(course_file);
          
          ArrayOfCourses = loadCourses(&amountCourses);
  
          printf("record added\n");

          //to check entries
          /*
          for(int i = 0; i < amountCourses; i++ ){

            printf("%s\n", ArrayOfCourses[i].ID);
          }

          printf("%d", amountCourses);
          */
          
          break;
        }
      }

      printf("------------------\n");
      
  }

    if(strcmp(main_command, "count") == 0){

      char sub_command[51];
      fscanf(query, "%s", sub_command);

      if(strcmp(sub_command, "students_course") == 0){
        
        for(int i = 0; i < amountCourses; i++){
  
          printf("%s ", ArrayOfCourses[i].ID);
  
          int count_students_per_course = 0;
          for(int j = 0; j < amountEnrolls; j++){
  
            if(strcmp(ArrayOfCourses[i].ID, ArrayOfEnrollments[j].course_ID) == 0){
  
              count_students_per_course++;
            }
          }
  
          printf("%d\n", count_students_per_course);
        }
        printf("------------------\n");
      }

      if(strcmp(sub_command, "students") == 0){

        printf("total students %d\n", amountStudents);

        printf("------------------\n");
      }

      if(strcmp(sub_command, "students_semester") == 0){

        //start here
        //check if semester from array is unique, if so set
        // semesterlist[i] to the semester name
        //increment lsit amount
        char semesterList[amountEnrolls][51];
        int listAmount = 0;
  
        for(int i = 0; i < amountEnrolls-1; i++){
  
          if(i==0){
  
            strcpy(semesterList[listAmount++], ArrayOfEnrollments[i].semester);
          }
  
          if(strcmp(ArrayOfEnrollments[i].semester, ArrayOfEnrollments[i+1].semester) != 0){
  
            strcpy(semesterList[listAmount++], ArrayOfEnrollments[i+1].semester);
          }
        }
  
        //printf("%d\n", listAmount);
        
        int semesterCount[listAmount];
        for(int i = 0; i < listAmount; i++){
  
          semesterCount[i] = 0;
        }
        for(int i = 0; i < listAmount; i++){
          for(int j = 0; j < amountEnrolls; j++){
            //strcmp enrolls array with semesterList[j]
            // if strings are the same, we add it to the semester
            // count array at position j     
  
            if(strcmp(ArrayOfEnrollments[j].semester, semesterList[i]) == 0){
  
              semesterCount[i]++;
            }
          }
        }
  
        for(int i = 0; i < listAmount; i++){
  
          printf("%s %d\n", semesterList[i], semesterCount[i]);
        }

        printf("------------------\n");
      }
    }

    if(strcmp(main_command, "sort") == 0){

      for(int i = 0; i < amountStudents; i++){
        for(int j = i+1; j < amountStudents; j++){
          
          if(ArrayOfStudents[i].ID > ArrayOfStudents[j].ID){

            Swap(&ArrayOfStudents[i], &ArrayOfStudents[j]);
          }
        }
      }
  
      for(int i = 0; i < amountStudents; i++){
  
        printf("%d %s %s %d/%d/%d\n", ArrayOfStudents[i].ID, ArrayOfStudents[i].f_name, ArrayOfStudents[i].l_name, ArrayOfStudents[i].b_month, ArrayOfStudents[i].b_day, ArrayOfStudents[i].b_year);
      }
      
      printf("------------------\n");
    }

    
    if(strcmp(command_line, "exit") == 0){

      fclose(query);
      printf("Bye!");
      break;
    }
    
    printf("==================\n");
  }
  
}

//The grading scale is: A: >90 A, B: 80-89.99, C: 70 - 79.99, D: 60-69.99, F:<60
char Letter_Grade(float grade){

  if(grade >= 90){

    return 'A';
  }else if(grade <= 89.99 && grade >= 80){

    return 'B';
  }else if(grade <= 79.99 && grade >= 70){

    return 'C';
  }else if(grade <= 69.99 && grade >= 60){

    return 'D';
  }else{

    return 'F';
  }
}

void free_memory(Student *Student_List, int total_students){
    //as we have dynamically allocated strings inside each employee and department, we need to free them first
    //Also note that we have used one malloc to allcoate memory for the employee  list, so, we need to free the list of employee using one free. Same for dept
    for(int i=0; i<total_students; i++)
    {
        free(Student_List[i].f_name);
        free(Student_List[i].l_name);
    }
    //we have free all the strings insider each emp. Now, free the EmpList
    free(Student_List);
}

//Swapping integers
void Swap(Student *swap1, Student *swap2){

  Student temp = *swap1;
  *swap1 = *swap2;
  *swap2 = temp;
}

