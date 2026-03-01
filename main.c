#include "MyLib.h"

int accountCounter = 1;  // Global counter to assign unique account numbers

void DisplayMenu() {
    printf("\n********CLIENT SUBSCRIPTION MANAGMENT SYSTEM********\n");
    printf("1. Create new clients \n");
    printf("2. Display all clients \n");
    printf("3. Modify client information \n");
    printf("4. search for a client \n");
    printf("5. Add premium service to a client \n");
    printf("6. Use service (consume usages)\n");
    printf("7. check subscription status \n");
    printf("8. Exit \n");
    printf("*******************************************************");
    printf("Enter your choice : ");
    }

    void createClients(List* list) {  //fucntion to create multiple clients
        int numClients;   //number of clients to create
        printf("\n How many clients do you want to add? ");  
        scanf("%d", &numClients);  
        getchar(); //clear new line

        for (int i=0;i < numClients ; i++){  //loop until number of clients reached
            char name[100];
            printf("\n--- Client %d ----\n" , i+1);  //displaying the client number
            printf("Enter the client name: ");  //asking for the cleint name
            fgets(name , 100 ,stdin);    //reading the name
            name[strcspn(name,"\n")] = 0; //remove new line
             ClientRecord client = CreateClientRecord(name,accountCounter++);  //creating the client record and assigning an account number
            AddClient(list , client);  //adding the client to the list
            printf("Client added successfully! Account number : %d \n" , client.AccountNumber );  //confirmation message
        }
    }

     void searchClientMenu(List list){ //function to search for a client in the data base by his name or account number
        int choice;   //a variable to store the user's choice
        printf("\n-----Search Client -----\n");  //search menu to choose whether to search by the account number or name of the client
        printf("1. Search ny account number \n");  
        printf("2. Search by name \n");
        printf("Enter your choice :");
        scanf("%d" , &choice);  //reading the choice of the user
        getchar();  //clear new line

        Node* node = NULL;  //pointer to store the found node
          if(choice == 1) {   //if the user choice is to search by account number
             int accountNum; 
            
            printf(" Enter the Account Number :");
            scanf("%d", &accountNum);   //reading the client's account number
            node = SearchClientByAccount(list, accountNum);   //calling the function that searches for the client in the list by his account number
            
        }else if (choice == 2){ //if the user choice is to search by client's name
            char name[100];  
                printf("Enter the client's name : ");
                fgets(name, 100, stdin);  //reading the client's name
                name[strcspn(name, "\n")] = 0;  //remove new line 
                node = SearchClientByName(list, name);  //calling the function that searches for the client in the list by his name
            
            }else {  //if the user enters another digit that is not 1 or 2
            printf("Invalid choice!!\n");
            return;
        }

        if (node != NULL){
             printf("\n -------Client  found----- \n");  //displaying the client's informations if found
             printf("Account Number : %d\n", node->client.AccountNumber);
             printf("Name: %s \n", node->client.Name);
             printf("Subscription status : %s\n",node->client.SubscriptionStatus ? "Active" : "Inactive");
                 
        }else{  //message for the user that the client is not found
             printf("\n Client not found ! \n");

        }
    }
        

     void modifyClient(List list) {  //function to modify a client's information
        int accountNum;
        char newName[100];
        
        printf(" \n Enter account number : ");  //asking the account number of the client to modify
        scanf("%d", &accountNum);  //read the account number of the client
        getchar(); //clear new line

        printf("Enter new name : ");  
        fgets(newName , 100 ,stdin);  //reading the new name
        newName[strcspn(newName, "\n")] = 0;   //remove new line

        ModifyClientInfo(list , accountNum, newName);  //modifying the client information
     }


 void addPremiumServiceMenu(List list){   //function that adds premium service to a client
    int accountNum, numUsages;

    printf("\nEnter account number : ");  //asking the user to enter the client's account number
    scanf("%d", &accountNum);  //reading the client's account number

    Node* node = SearchClientByAccount(list , accountNum);  //searching for the client node using the client's account number
    if (node == NULL){ //if we reach the end of the list then we didn't find the user doesn't exist
        printf("\nClient not found !\n");  //display a message to the user
        return;
    }
    printf("Enter number of usages to add : "); //ask the user how many usages to add
    scanf("%d" , &numUsages);  //read the number of usages

    AddPremiumService(node , numUsages);  //adding the number of usages to the client's node
 }

 void useServiceMenu(List list){  
    int accountNum;

    printf("\n Enter account number: ");
    scanf("%d", &accountNum);

    Node* node = SearchClientByAccount(list , accountNum);   //search for the client in the list by his account number
    if (node == NULL){  //if we reach the end of the list then we didn't find the client in the database
        printf("\n Client not found !\n");   //mesage for the user
        return ;
    }
    if (!node->client.SubscriptionStatus){  //display if the client have an active subscription or not
        printf("\n Client does not have an active subscription ! \n");
        return;
    }

    UseService(node);  //call the function UseService
 }

 void checkSubscriptionMenu(List list) {  //function that checks the subscription of the client
    int accountNum;
    
    printf("\nEnter account number: ");  //ask the user to enter the account number of the client
    scanf("%d", &accountNum);  //read the account number

    bool status = CheckSubscription(list , accountNum);  //check if the subscription status are active or not for the user
    printf("\n Subscription Status : %s\n" , status ? "Active" : "Inactive");  //displaying the subscription status to the user
 }

 int main(){
    List clientList = NULL;  //initialize the list to null
    int choice;  //a variable that contains the user's choice for the menu
    printf("*************************************************************\n");
    printf("************Welcome to Subscriber Managament System *********\n");
    printf("*************************************************************\n");

    do{
        DisplayMenu(); //calling the function that displays the menu
        scanf("%d" ,&choice);  //reading the user's choice
        getchar();   //clear new line 

        switch(choice) {  //case loop to manipulate the menu depending on the user's choice
            case 1:  //creating new clients
            createClients(&clientList);   //calling the function that creates new clients
            break;

            case 2:  //displaying the list of the clients in the data base
            DisplayClients(clientList);   //calling the function that displays the list of the clients
            break;

            case 3:   //modifying the informations of a client
            modifyClient(clientList);  //calling the function that modifies the client's informations
            break;

            case 4:   //searcbing for a client in the data base
            searchClientMenu(clientList);    //calling the fucntion that searches for the client in the data base
            break;

            case 5 :  //adding premium service to a client
            addPremiumServiceMenu(clientList);   //calling the function that adds premium service to the client's account
            break;

            case 6 :  //using the services (consuming usages)
            useServiceMenu(clientList);  //calling the function that allows the client to consume his usages
            break;

            case 7 :   //checking the subscription status of the client
            checkSubscriptionMenu(clientList);   //calling the function that checks the client's subscription status
            break;

            case 8 :  //quitting the menu
            printf(" \n Thank you for using the subscriber Management System ! \n");  //a message of grattitude for the user 
            break;

            deafault:  //in case the user enters a number that's not int he menu's options
            printf("\n Invalid choice ! Please try again .\n");
        }

    }while (choice != 8);  //displaying the menu while the user didn't chose to quit it

    //free memory 
    while (clientList != NULL){ //while we didn't reach the end of the list
        Node* temp = clientList;  //temporary pointer to store the list of clients
        clientList = clientList->next;   //going through the elements of the list
        free(temp);   //freeing the memory space of the list used in the program

    }

    return 0;
 }


     

