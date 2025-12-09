#include<stdio.h>
#include <stdlib.h>
#include<string.h>
#include<windows.h>

struct StudentData {

   int ID;
   char FullName[100];
   float CGPA;
   char session[100];
   char courses[6][30];
   int coursecount;
   char paymentstats[100];
   char username[100];
   char pass[100];

};

struct semester {

    char semname[50];
    char paymentstat[50];
    int due;

};

//main menu segment
void adminmenu() {

    printf("\n====== ADMIN MENU ======\n");
    printf("1. OPTION\n");
    printf("2. OPTION\n");
    printf("3. OPTION\n");
    printf("4. OPTION\n");
}

void studentmenu() {

    printf("\n====== STUDENT MENU ======\n");
    printf("1. OPTION\n");
    printf("2. OPTION\n");
    printf("3. OPTION\n");
    printf("4. OPTION\n");
}

int login(char *filename, int *inputuser, char *inputpass) { //inputuser set as int as we are taking only integervalues for ID

    int fileuser[50]; 
    char filepass[50]; //user credential strings


    FILE *fp = fopen(filename, "creds"); //opening the creds.txt

    if (fp == NULL) { //condition if the file is missing

        printf("Error: file "creds.txt" not found!");
        return 0;
    }

    fscanf(fp, "%d %s", fileuser, filepass); //scanning the creds.txt 
    fclose(fp);

    //login success conditions under this-
    

}


void updatesem()
void updatesempayment()
void editdet()




int main() {

    int choice, ID;
    char passowrd[50];

    printf("======WELCOME TO THE STUDENT LMS SYSTEM ======\n");
    printf("Select Your Access Level:\n");
    printf("1. Admin\n");
    printf("2. Student\n");
    printf("Enter choice: ");
    scanf("%d", &choice);


    printf("\nEnter Your ID: ");
    scanf("%d", &ID);

    printf("Enter Password: ");
    scanf("%s", password);
    






}
