#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"

int  validate_name(char *temp_name)
{
	int flag;
	for(int i=0;temp_name[i];i++)
	{
		if(isalpha(temp_name[i]) || temp_name[i] == ' ')
		{
			flag=1;
		}
		else
		{
			flag=0;
			printf("Entered Invaild Name Try again\n");
			break;
		}
	}
	return flag;
}

int validate_phone(char *temp_phone)
{
	int flag=0,i=0;
	if(temp_phone[0]!='0')
	{
		for(i=0;temp_phone[i];i++)
		{
			if(isdigit(temp_phone[i]) && flag<=10)
			{
				flag++;
			}
			else
			{
				flag=0;
				break;
			}
		}
	}
		if(flag!=10)
		{
			flag=0;
			printf("Invalid Mobile number Try again!\n");
		}
		
			return flag;
		
}


int validate_email(char *temp_email)
{
	int flag=0;
	if(strchr(temp_email,'@')!=NULL && strstr(temp_email,".com")!=NULL)
	{
		for(int i=0;temp_email[i];i++)
		{
			flag=0;
			if(isalpha(temp_email[i]))
			{
				if(islower(temp_email[i]))
				{
					flag=1;
				}
				else
				{
					flag=0;
					printf("Invalid email ID \n");
					break;
				}
			}
			else
				{
					flag=1;
				}
		}
	}
	
	else
	{
		printf("Invalid email ID\n");

	}
	return flag;
}
			


int check_mobile(char *temp_phone,AddressBook *addressBook)
{
	int flag=1;
	for(int i=0;i<addressBook->contactCount;i++)
	{
		
		if(strcmp(temp_phone,addressBook -> contacts[i].phone) == 0)

		{
			printf("Contact already Exist\n");
			flag=0;
			break;
		}
	
	}
//	printf("%d",flag);
	return flag;
}

int check_email(char *temp_email,AddressBook  *addressBook)
{
	int flag=1;
	for(int i=0;i<addressBook->contactCount;i++)
	{
		if(strcmp(temp_email,addressBook -> contacts[i].email) == 0 )
		{
			printf("Email already Exist\n");
			flag=0;
			break;
		}
	}
	return flag;
}	





void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    // Sort contacts based on the chosen criteria
    int count=addressBook->contactCount,cmp;
    if(sortCriteria <1 || sortCriteria >3)
    {
	    printf("Invalid Option\n");
	    exit(1);
    }
    for(int i=0;i<count-1;i++)
    {
	    for(int j=0;j<count-1;j++)
	    {
		    if(sortCriteria==1)
		    {
			    cmp=strcmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name);
		    }
		    else if(sortCriteria==2)
		    {
			    cmp=strcmp(addressBook->contacts[j].phone,addressBook->contacts[j+1].phone);
		    }
		    else if(sortCriteria==3)
		    {
			    cmp=strcmp(addressBook->contacts[j].email,addressBook->contacts[j+1].email);
		    }
	    
	    if(cmp>0)
	    {
		    Contact temp;
		    temp=addressBook->contacts[j];
		    addressBook->contacts[j]=addressBook->contacts[j+1];
		    addressBook->contacts[j+1]=temp;
	    }
    }
}
for(int i=0;i<count;i++)
{
	printf("***************************Contact of person %d****************\n Name: %s\nMobile: %s\nEmail: %s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
}

}

void createContact(AddressBook *addressBook)
{
	/* Define the logic for createContact */
	/*STEP 1:Read name
	STEP 2:
		Validate name
		if valid store the name in structure, go to STEP3
		else go to step 1
	STEP 3:Read number
	STEP 4:
		validnate number
		if valid store in structure ,go to STEP 5
		else go to step 3
	STEP 5:Read email
		validate email
		if valid store in structure,go to STEP 6
		else go to step 5
	STEP 6:increment the addressCount and print contact created successfully*/


	if(addressBook -> contactCount == 100)
	{
		printf("************Structure is Full you cannot create the contact********************");
	}
	else
	{
		char temp_name[50],temp_phone[11],temp_email[50];
		while(1)
		{
			printf("Enter Name : \n");
			scanf(" %[^\n]",temp_name);
			if(validate_name(temp_name))
			{
				strcpy(addressBook -> contacts[addressBook -> contactCount].name,temp_name);
				break;
			}
		}

		while(1)
		{
			printf("Enter Mobile Number : \n");
			scanf(" %[^\n]",temp_phone);
			if(validate_phone(temp_phone) && check_mobile(temp_phone,addressBook))
			{
				strcpy(addressBook->contacts[addressBook->contactCount].phone,temp_phone);
				break;
			}
		}


	while(1)
	{
		printf("Enter Email id : \n");
		scanf(" %[^\n]",temp_email);
		if(validate_email(temp_email) && check_email(temp_email,addressBook))
		{
			strcpy(addressBook->contacts[addressBook->contactCount].email,temp_email);
			break;
		}
	}

	(addressBook->contactCount)++;
	printf("%d\n",addressBook->contactCount);
	printf("***************Contact Created Sucessfully ********\n");	
	}
		
}

int searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
	

    if(addressBook->contactCount==0)
	    
    {
	    printf("AddressBook is Empty");
    }
    else
    {
	    int opt;
	    char temp[100],choice;
	    printf(" 1.Search By Name.\n 2.Search By Number.\n 3.Search By Email.\n Enter your Choice : ");
	    scanf("%d",&opt);
	    switch(opt)
	    {
		    case 1: 
			    do
			    {
				    printf("Enter the Name : ");
				    scanf(" %[^\n]",temp);
				    if(validate_name(temp))
				    {
					    for(int i=0;i<addressBook->contactCount;i++)
					    {
						    if(strstr(addressBook->contacts[i].name,temp)!=NULL)
						    {
							    printf("***********Details*************\n 1.Name:%s\n 2.MobileNumber:%s\n 3.Email:%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
							    return i;
						    }
						   
						    
					    }
					    printf("Sorry!Name not found\n");
				    }
				    else
				    {
					    printf("Do you want to repeat or Exit(y/n)");
					    scanf(" %c",&choice);
				    }
			    }while(choice == 'y');
			    break;
		    case 2 :
			     do
			    {
				    printf("Enter the number : ");
				    scanf(" %[^\n]",temp);
				    if(validate_phone(temp))
				    {
					    for(int i=0;i<addressBook->contactCount;i++)
					    {
						    if(strstr(addressBook->contacts[i].phone,temp)!=NULL)
						    {
							    printf("***********Details*************\n 1.Name:%s\n 2.MobileNumber:%s\n 3.Email:%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
							    return i;
						    }
						   
						    
					    } printf("Sorry ! Number not found\n");
				    }
						   
				    else
				    {
					    printf("Do you want to repeat or Exit(y/n)");
					    scanf(" %c",&choice);
				    }
			    }while(choice == 'y');
			    break;
		    case 3 :
				 do
			    	{
				    printf("Enter the email : ");
				    scanf(" %[^\n]",temp);
				    if(validate_email(temp))
				    {
					    for(int i=0;i<addressBook->contactCount;i++)
					    {
						    if(strstr(addressBook->contacts[i].email,temp)!=NULL)
						    {
							    printf("***********Details*************\n 1.Name:%s\n 2.MobileNumber:%s\n 3.Email:%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
							    return i;
						    }
					    }
					    printf("Sorry! Email Not found\n");
				    }
				    else
				    {
					    printf("Do you want to repeat or Exit(y/n)");
					    scanf(" %c",&choice);
				    }
			    }while(choice == 'y');
			    break;
		    default :
				 printf("Invalid option");
				 
	    }
    }
    return -1;
}
			    
void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
	int opt;
	char temp[100],choice;
	int ret=searchContact(addressBook);
	if(ret!=-1)
	{
		printf(" 1.Edit Name \n 2.Edit Number\n 3.Edit Email \n Enter the Choice : \n");
		scanf("%d",&opt);
		switch(opt)
		{
			case 1:
				do
				{
			       		printf("Enter New Name : \n");
				       	scanf(" %[^\n]",temp);
					if(validate_name(temp))
					{
						printf("*********** Name edited sucessfully *************\n");
						strcpy(addressBook->contacts[ret].name,temp);
					}
					else
					{
						printf("Do You want repeat or Exit(y/n)");
						scanf(" %c",&choice);
					}
				}while(choice =='y');
				break;
			case 2:
				do
				{
			       		printf("Enter New Mobile Number : \n");
				       	scanf(" %[^\n]",temp);
					if(validate_phone(temp))
					{
						printf("*********** Mobile Number edited sucessfully *************\n");
						strcpy(addressBook->contacts[ret].phone,temp);
					}
					else
					{
						printf("Do You want repeat or Exit(y/n)");
						scanf(" %c",&choice);
					}
				}while(choice =='y');
				break;
			case 3:
				do
				{
			       		printf("Enter New Email : \n");
				       	scanf(" %[^\n]",temp);
					if(validate_email(temp))
					{
						printf("*********** Email edited sucessfully *************\n");
						strcpy(addressBook->contacts[ret].email,temp);
					}
					else
					{
						printf("Do You want repeat or Exit(y/n)");
						scanf(" %c",&choice);
					}
				}while(choice =='y');
				break;
			default :
				printf("Invalid Choice\n");

		}
		
	}
}

 

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */

	int ret=searchContact(addressBook);

	if(ret!=-1)
	{
		for(int i=ret;i<addressBook ->contactCount;i++)
		{
			addressBook->contacts[i]=addressBook->contacts[i+1];
		}
		printf("*****************Contact Deleted Successfully**************************");
		addressBook->contactCount--;
	}
   
}


void save_contacts_to_file(AddressBook *addressBook)
{
	int count=addressBook->contactCount;
	FILE *fptr=fopen("database.csv","w");
	for(int i=0;i<count;i++)
	{
	fprintf(fptr,"%s %s %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
	}
	fclose(fptr);
}


void load_contacts_from_file(AddressBook *addressBook)
{
	FILE *fptr=fopen("database.csv","r");

	while(fscanf(fptr,"%[^,],%[^,],%[^\n]\n",addressBook->contacts[addressBook->contactCount].name,addressBook->contacts[addressBook->contactCount].phone,addressBook->contacts[addressBook->contactCount].email) != EOF)
	{
		addressBook->contactCount++;
	}

	fclose(fptr);
}

