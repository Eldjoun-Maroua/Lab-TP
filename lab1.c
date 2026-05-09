#include<stdio.h>
#include<string.h>
#include<stdlib.h>
struct client{
int Id;
char Name[30];
char First_Name[30];
char Date_of_Birth[15];
char address[50];
char Tel[15];
};
void savetoFile();
void readfromfile();
void add_cl();
void search_cl();
void modify_cl();
void Delete_cl();

struct client bankclient[100];
int clientcount=0;

int main(){
readfromfile();
int choice;
do{
printf("\n~~~~~~~~~ Welcome to Management of bank clients ~~~~~~~~~");
printf("\nEnter a number from 1 to 4 to chose one of the following services :\n 1-Add a client\n 2-Search about a client\n 3-Modify a client\n 4-Delete a client \n 0-Exit");
printf("\nyour choice is :");
if (scanf("%d",&choice)!=1){
printf("invalid input ! please enter a number \n");
while(getchar()!='\n'); 
choice=-1;
continue;
}

while(getchar()!='\n'); 
switch(choice){

case 1:
 add_cl();
 break;

case 2:
 search_cl();
 break;

case 3:
 modify_cl();
 break;

case 4:
 Delete_cl();
 break;
 
case 0:
 savetoFile();
 printf("\nThank you for using our system !");
 break;
  
default:
 printf("wrong choice !");
}
}
while (choice !=0);
return 0;
}


void savetoFile(){
FILE *fp=fopen("/home/eldjoun/Data.bin","wb");//(write binary =wb)to open file in binary) 
if(fp==NULL){
perror("reason for failure ");
return;
}
fwrite(bankclient,sizeof(struct client),clientcount,fp);
fclose(fp);
printf("file saved successfully !\n");
}
void readfromfile(){
FILE *fp=fopen("/home/eldjoun/Data.bin","rb");
if(fp==NULL){
clientcount=0;
return;
}
clientcount=fread(bankclient,sizeof(struct client),100,fp);
fclose(fp);   
}

void add_cl(){
if(clientcount>=100){
printf("Bank is full !\n");
return ;
}
struct client *c=&bankclient[clientcount];
c->Id=clientcount+1;
printf("your Id is :\n%d",c->Id);
while(getchar()!='\n');
printf("Enter your name please :");
fgets(c->Name,sizeof(c->Name),stdin);
printf("Enter your First name please :");
fgets(c->First_Name,sizeof(c->First_Name),stdin);
printf("Enter your date of Birth :");
fgets(c->Date_of_Birth,sizeof(c->Date_of_Birth),stdin);
printf("Enter your address :");
fgets(c->address,sizeof(c->address),stdin);
printf("Enter your phone number :");
fgets(c->Tel,sizeof(c->Tel),stdin);
clientcount++;
savetoFile();
printf("client added successfully\n");
}


void search_cl(){ 
int Idsearch;
int found =0;
printf("the number of clients is :%d\n",clientcount);
printf("enter Id :\n");
scanf("%d",&Idsearch);
 for(int i=0;i<clientcount;i++){
 printf("checking Id:%d against %d\n", bankclient[i].Id , Idsearch);
  if (bankclient[i].Id==Idsearch){
   printf("Client exist\n");
   printf("%s",bankclient[i].Name);
   printf("%s",bankclient[i].First_Name);
   printf("%s",bankclient[i].Date_of_Birth);
   printf("%s",bankclient[i].address);
   printf("%s",bankclient[i].Tel);
   found=1;
   break;
  }
 }
if(!found)
printf("\nClient does not exist ");
}

void modify_cl(){
int Idsearch;
int found =0;
printf("enter Id :");
scanf("%d",&Idsearch);
for(int i=0;i<clientcount;i++){
if (bankclient[i].Id==Idsearch){
printf("\nClient exists ");
found =1;
printf("The Name is :%s",bankclient[i].Name);
printf("\nEnter the new name :");
fgets(bankclient[i].Name,sizeof(bankclient[i].Name),stdin);

printf("The Family Name is :%s",bankclient[i].First_Name);
printf("\nEnter the new family name :");
fgets(bankclient[i].First_Name,sizeof(bankclient[i].First_Name),stdin);

printf("The Date of Birth is :%s",bankclient[i].Date_of_Birth);
printf("\nEnter the new Date of Birth :");
fgets(bankclient[i].Date_of_Birth,sizeof(bankclient[i].Date_of_Birth),stdin);

printf("The address  is :%s",bankclient[i].address );
printf("\nEnter the new address  :");
fgets(bankclient[i].address ,sizeof(bankclient[i].address),stdin);

printf("The Tel is :%s",bankclient[i].Tel);
printf("\nEnter the new Tel :");
fgets(bankclient[i].Tel ,sizeof(bankclient[i].Tel),stdin);

printf("\nclient details updated successfully ");
break;
}
}
if(found==0)
printf("\nclient does not exist !");
}

void Delete_cl(){ 
int idsearch=0,found= -1;
printf("enter Id :");
scanf("%d",&idsearch);
for(int i=0;i<clientcount;i++){
if (bankclient[i].Id==idsearch){
found=i;
break;
}
}
if (found!=-1){
for(int i=found;i<clientcount-1;i++){
bankclient[i]=bankclient[i+1];
}
clientcount--;
printf("\nClient deleted successfully !");
}
else
printf("\nThere is no such Id:%d",idsearch);
}

