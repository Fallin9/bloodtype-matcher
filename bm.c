#include <stdio.h>
#include <string.h>

struct pf{
   char name[40], gender;
   int age;
   int disease, tattoo;
};

#define MAX_PF 100
struct pf profiles[MAX_PF];
int pfcount = 0;

int profile(){
   if (pfcount >= MAX_PF){
       printf("Reached maximum person.");
       return -1;
   }

printf("Enter name: ");
scanf("%s", profiles[pfcount].name);

printf("Enter age: ");
scanf("%d", &profiles[pfcount].age);


while(1){
	printf("Enter gender (M/F): ");
	scanf(" %c", &profiles[pfcount].gender);
	if (profiles[pfcount].gender == 'M' || profiles[pfcount].gender == 'F'){
		break;
	}else{
		printf("Invalid output \n");
	}
}






while(1){
  printf("Do you have a transmitabble disease? (1 if yes, 0 if none.): ");
  scanf("%d", &profiles[pfcount].disease);
  if (profiles[pfcount].disease == 0 || profiles[pfcount].disease == 1){
      break;
  }else{
      printf("Invalid output");
  }
}




while(1){
   printf("Do you have a tattoo? (1 if still new, 0 if none or its 4 months+): ");
   scanf("%d", &profiles[pfcount].tattoo);
   if(profiles[pfcount].tattoo == 0 || profiles[pfcount].tattoo == 1){
       break;
   }else{
       printf("INvalid output");
   }
}




pfcount++;
return 0;
}




int Bloodtype(const char* donor, const char* recip){
   if(strcmp(donor, "O-") == 0 || strcmp(donor, "O+") == 0 || strcmp(donor, "A-") == 0 || strcmp(donor, "A+") == 0 || strcmp(donor, "B-") == 0 || strcmp(donor, "B+") == 0 || strcmp(donor, "AB-") == 0 || strcmp(donor, "AB+") == 0){
      
       if((strcmp(donor, "AB+") == 0 && (strcmp(recip, "AB+") == 0)) ||
           (strcmp(donor, "AB-") == 0 && (strcmp(recip, "AB-") == 0 || strcmp(recip, "AB+") == 0))||
           (strcmp(donor, "A+") == 0 && (strcmp(recip, "AB+") == 0 || strcmp(recip, "A+") == 0)) ||
           (strcmp(donor, "A-") == 0 && (strcmp(recip, "AB+") == 0 || strcmp(recip, "AB-") == 0 || strcmp(recip, "A+") == 0 || strcmp(recip, "A-") == 0)) ||
           (strcmp(donor, "B+") == 0 && (strcmp(recip, "AB+") == 0 || strcmp(recip, "B+") == 0)) ||
           (strcmp(donor, "B-") == 0 && (strcmp(recip, "AB+") == 0 || strcmp(recip, "AB-") == 0 || strcmp(recip, "B+") == 0 || strcmp(recip, "B-") == 0)) ||
           (strcmp(donor, "O+") == 0 && (strcmp(recip, "AB+") == 0 || strcmp(recip, "A+") == 0 || strcmp(recip, "B+") == 0 || strcmp(recip, "O+") == 0)) ||
           (strcmp(donor, "O-") == 0 && (strcmp(recip, "O-") == 0 || strcmp(recip, "O+") == 0 || strcmp(recip, "B-") == 0 || strcmp(recip, "B+") == 0 || strcmp(recip, "A-") == 0 || strcmp(recip, "A+") == 0 || strcmp(recip, "AB-") == 0 || strcmp(recip, "AB+") == 0))){
               return 1;
           }else{
               return 0;
           }
   }else{
       return 0;
   }
}




int valid(char type[]){
   char valid[8][5] = {"O-", "O+", "A-", "A+", "B-", "B+", "AB-", "AB+"};
   for (int i = 0; i < 8; i++){
       if (strcmp(type, valid[i]) == 0) {
           return 1;
       }
   }
   return 0;
}




int compatibility(int donorpf, int recippf){
   if (donorpf < 0 || donorpf >= pfcount || recippf < 0 || recippf >= pfcount){
       printf("Invalid profile. \n");
   }
  
   struct pf d = profiles[donorpf];
   struct pf r = profiles[recippf];
  
  printf("\nDonor's Profile: \n");
  printf("Name: %s \n", d.name);
  printf("Age: %d \n", d.age);
  printf("Gender: %c \n", d.gender);
  printf("Transmitable Disease: %s \n", d.disease ? "Yes" : "No");
  printf("Transmitable Tattoo: %s \n", d.tattoo ? "Yes" : "No");
  
  printf("\nRecipient's Profile: \n");
  printf("Name: %s \n", r.name);
  printf("Age: %d \n", r.age);
  printf("Gender: %c \n", d.gender);
  printf("Transmitable Disease: %s \n", r.disease ? "Yes" : "No");
  printf("Transmitable Tattoo: %s \n", r.tattoo ? "Yes" : "No");
  
   if(d.age < 18){
       printf("Invalid due to age. (Must be 18+ to donate.) \n");
       return 0;
   }
   if(d.disease){
       printf("Invalid due to a disease. \n");
       return 0;
   }
  
   if(d.tattoo){
       printf("Can't donate because of the fresh tatoo.\n");
       return 0;
   }
  
   char donor[5], recip[5];
   printf("\nEnter Donor's blood type: ");
   scanf("%s", donor);
   if(!valid(donor)){
   printf("Invalid blood type. Please enter a valid blood type. \n");
   return 0;
}
   printf("Enter Recipient Blood's blood type: ");
   scanf("%s", recip);
   if(!valid(donor)){
   printf("Invalid blood type. Please enter a valid blood type. \n");
   return 0;
   }
   return Bloodtype(donor, recip);
}




int main(){
   int choices;
  
   while(1){
       printf("1. Add Profile \n");
       printf("2. Check Compatibility \n");
       printf("3. Exit. \n");
       printf("Choose: ");
       scanf("%d", &choices);
      
       switch(choices){
           case 1:
           profile();
           break;
          
           case 2:
           if(pfcount < 2){
               printf("Need 2 person to check compatibility. \n");
               break;
           }
           int donorp, recipp;
          
           printf("Donor profile index (0 to %d): ", pfcount - 1);
           scanf("%d", &donorp);
          
           printf("Recipient profile index (0 to %d): ", pfcount - 1);
           scanf("%d", &recipp);
          
          
           if(compatibility(donorp, recipp)){
               printf("The Donor's and Recipient's blood type are compatible. \n");
               printf("\n");
           }else{
               printf("The Donor's and Recipient's blood type are not compatible. \n");
               printf("\n");
           }
           break;
          
           case 3:
           printf("Exit. \n");
           return 0;
           break;
          
           default:
           printf("Invalid!!");
           break;
       }
   }
}

