#ifndef MYLIB_H  //our functions and structures library
#define MYLIB_H  
 //****** structures and functions declarations*******

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
 typedef struct StackElement{  //structure for stack elements
     char info[100];
     struct StackElement* next;
 } StackElement;

typedef struct{  //structure for the stack cointaining remaining usages
    StackElement* Summit;
}Usage_Restants;

typedef struct QueueElement{    //structure for queue elements
    char info[100];
    struct QueueElement* next;
} QueueElement;

 typedef struct{   //structure for the queue containing pending purchases
    QueueElement* head;
    QueueElement* tail;
}Achats_En_Attente;

typedef struct {   //client record structure
    char Name[100];  //client name
    int AccountNumber;   //client account number
    bool SubscriptionStatus;  //subscription status
    Usage_Restants usages_restants;   //stack of remaining usages
    Achats_En_Attente achats_en_attente;  //queue of pending purchases
}ClientRecord;

typedef struct Node{  //node structure for a linked list representing the subscriber database
    ClientRecord client ;
    struct Node* next;
}Node;

typedef Node* List;  //defining the list as a pointer to a node

void InitStack(Usage_Restants* stack);  //function to initialize the stack
bool StackEmpty(Usage_Restants stack);  // function to check if the stack is empty
void Push(Usage_Restants*stack, char* info);  //function to insert an element in the stack  
char* Pop(Usage_Restants* stack);  //function to remove an element from the stack

void InitQueue(Achats_En_Attente* achats_en_attente);    // function to intialize the queue
bool QueueEmpty(Achats_En_Attente achats_en_attente);     // function to check if the queue is empty
void Enqueue(Achats_En_Attente* achats_en_attente, char* info);   //function to add an element to the queue
char* DeQueue(Achats_En_Attente* achats_en_attente);   //function to remove an element from the queue

ClientRecord CreateClientRecord(char* name, int accountNum);   //function to create a client record
Node* CreateNode(ClientRecord client);   //function to create a new node for a client
 void AddClient(List* list, ClientRecord client);  //function to add a new client to the database
void ModifyClientInfo(List list, int accountNumber, char* newName);   //function to modify a client's information
Node* SearchClientByName(List list , char* name);  //function that searches for the client by his name
Node* SearchClientByAccount(List list, int accountNumber);    //a function to search for a client in the list by his account number
bool CheckSubscription(List list, int accountNumber);   //function to check if  a client has an active subscription
void DisplayClients(List list);   //function to display all clients in the database
void UseService(Node* clientNode);   //function to use a service for a client
void AddPremiumService(Node* ClientNode, int n);   //function to add premium service to a client
void ClearInputBuffer(); //function to cleear the input buffer
#endif


 

