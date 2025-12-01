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
   char paymentstats[100]

};

struct semester {

    char semname[50];
    char paymentstat[50];
    int due;

};



void updatesem();
void updatesempayment();
void editdet();