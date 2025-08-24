//Name : Yazan Khalid Qatamesh
//ID : 1241554
//SEC LECT : 6   SEC LAB : 3


#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#define MAXSIZE 100
#define MAXNAME 50

void addBook(char[][MAXNAME],int[],double[],int*);
void removeBook(char[][MAXNAME],int[],double[],int*);
void searchForBook(char[][MAXNAME],int[],double[],int);
void uploadDataFile(char[][MAXNAME],int[],double[],int*);
void updateDataFile(char[][MAXNAME],int[],double[],int);
void printBooks(char[][MAXNAME],int[],double[],int);


int main(){

displayMainMenu();

}

void displayMainMenu()
{
char names[MAXSIZE][MAXNAME];
int bins[MAXSIZE];
double prices[MAXSIZE];
int size = 0;
int n ;


printf("WELCOME TO MY BOOK STORE MANAGEMENT SYSTEM !\n");

printf("Uploading Data File ... \n");
   uploadDataFile(names,bins,prices,&size);
     printf("Data File Uploaded ! \n");


     printf("please select an Operation (1-5) : \n");
     printf(" 1-Add a Book \n 2-Remove a Book \n 3-Search for a Book \n 4-Print Book List \n 5-EXIT System \n");
     scanf("%d",&n);

//loop to let the user choise .
while(n!=5){

        switch(n){
   case 1 : addBook(names,bins,prices,&size);
       break;
   case 2 : removeBook(names,bins,prices,&size);
       break;
   case 3 : searchForBook(names,bins,prices,size);
       break;
   case 4 : printBooks(names,bins,prices,size);
       break;
       default : printf("Invalid choice. Please try again.\n");
   }

   printf("\nPlease Select an Operation (1-5): \n");
   printf(" 1-Add a Book \n 2-Remove a Book \n 3-Search for a Book \n 4-Print Book List \n 5-Exit System \n");
   scanf("%d",&n);

}

if (n==5){

    printf("Updating Data File ...\n ");
      updateDataFile(names,bins,prices,size);
        printf("Data File updated\n");
          printf("\nThank you for using My BookStore Management System. Goodbye.\n");

}



}

//This function to add new books in the system .
void addBook(char names[][MAXNAME],int bins[],double prices[],int *size){

    if (*size >= MAXSIZE ){

        printf(" Sorry , You can't add more Books .\n");
        return;
    }


int newBin ;
double newPrice ;
char newName[MAXNAME];

printf("Enter Bin Number for Book : ");
scanf("%d",&newBin);

if (newBin>9999 || newBin<1000){ //check if the bin is right or not (four digit).

        printf("you should enter the bin with 4 digits !");
        return;

    }

for (int i =0 ; i<*size ;i++){

    if(bins[i]== newBin){
        printf("Book with Bin %d already exist. \n",newBin);
        return;

    }
}
printf("Please enter the book name :");
scanf("%s",newName);

printf("Enter price of Book : ");
scanf("%lf",&newPrice);

int i= *size;
while(i>0 && bins[i-1]>newBin){

    bins[i] = bins[i-1];
    prices[i] = prices[i-1];
    strcpy(names[i],names[i-1]);

    i--;
}

bins[i] = newBin ;
prices[i] = newPrice ;
strcpy(names[i],newName) ;

(*size)++;

printf("Book with Bin %d has been added . \n",newBin);

}

//This function to remove books from the system .
void removeBook(char names[][MAXNAME],int bins[],double prices[],int *size){

    if( *size == 0 ){

        printf("No Books in the system ! \n");
        return;

    }


int BinRemoved ;
printf("Enter Bin Number To Remove : ");
scanf("%d",&BinRemoved);


int i=0 ;
while (i<*size){

    if (bins[i] == BinRemoved){

        for(int j=i ; j<*size-1 ; j++){

            bins[j]= bins[j+1];
            prices[j] = prices[j+1];
            strcpy(names[j],names[j+1]);
        }
        (*size)--;

        printf("Book with Bin %d has been removed .\n",BinRemoved);
        return;
    }

  i++;
}

printf("Book with Bin %d doesn't exist ! \n",BinRemoved);
}

//This function will search the book what you want then print the information about it .
void searchForBook(char names[][MAXNAME],int bins[],double prices[],int size){

if (size == 0){

    printf("No Books in the System ! \n");
    return;
}

int BinSearched ;
printf("Enter Bin Number To Search : ");
scanf("%d",&BinSearched);

int i=0 ;
while(i<=size){

    if(bins[i] == BinSearched){

        printf("Name = %-50s \t bin# = %d \t price = %.2f \n",names[i],bins[i],prices[i]);
        return;
    }

    i++;
}

printf("Book with Bin %d not found in the System ! \n",BinSearched);
}

//This function to upload all data from function to the arrays .
void uploadDataFile(char names[][MAXNAME],int bins[],double prices[],int *size){

FILE *in ;
in = fopen("books.txt","r");

if (in == 0){

    printf("The File Has Error ! \n");
return;
}

while(feof(in) == 0){

        if(fscanf(in,"%s %d %lf",names[*size],&bins[*size],&prices[*size])== 3){

               (*size)++ ;
        if(*size >= MAXSIZE){
            printf("The size is Max !\n");
            break;
        }
    }

}

fclose(in);
}

//This function to make update all data & transfers to the file
void updateDataFile(char names[][MAXNAME],int bins[],double prices[],int size){

FILE *in ;
in = fopen("books.txt","w");

int i=0 ;
while(i<size){

    fprintf(in,"%-50s \t %d \t %.2f \n",names[i],bins[i],prices[i]);
    i++;
}

fclose(in);
}

//This function to print all books in the system .
void printBooks(char names[][MAXNAME],int bins[],double prices[],int size){

if( size == 0){
    printf("No Books in the System ! \n");
    return;
}

int i=0 ;
while(i<size){

    printf("Name = %-50s \t bin# = %d \t price = %.2f\n",names[i],bins[i], prices[i]);
    i++;
}

}
