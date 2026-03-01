#include "MyLib.h"

static int accountCounter = 1;  //automatic account number generator starting from 1000

//**********STACK FUNCTIONS**********

void InitStack(Usage_Restants* stack){       //initialize the stack
    stack->Summit = NULL;      //set the summit to null
}

bool StackEmpty(Usage_Restants stack){        //check if the stack is empty
    return stack.Summit == NULL;       //if the summit is null then there are no elements in the stack
}

void Push(Usage_Restants* stack, char* info){         //insert a new element in the stack
    StackElement* newElement = (StackElement*)malloc(sizeof(StackElement));     //allocate memory for the new element
    if(newElement == NULL){    //check for memory allocation error
        printf("Memory allocation error!\n");
            return;
    }
    strcpy(newElement->info , info);   //copy the info to the new element
    newElement->next =stack->Summit;    //make the new element next pointer point to the current summit
    stack->Summit = newElement;     //make the new element the new summit of the stack
}

char* Pop(Usage_Restants* stack){    //remove an element from the stack
    if (StackEmpty(*stack)){       //if the stack is empty there's nothing to remove
        return NULL;
    }
    StackElement* temp= stack->Summit;    //temporary pointer to store the summit of the stack
    char* info = (char*)malloc(100 * sizeof(char));      //allocate memory to return the info of the popped element
    strcpy(info, temp->info);      //copy the info of the summit to return it later
    stack->Summit = stack->Summit->next;     //set the summit of the stack to the next element
    free(temp);       //free the memory allocated for the old summit
    return info;       //returning the info of the element popped
}


//*********QUEUES FUNCTIONS*********

void InitQueue(Achats_En_Attente* queue){      //initialize the queue
    queue->head = NULL;    //setting both the head and the tail to null
    queue->tail = NULL;
}

bool QueueEmpty(Achats_En_Attente queue){   //chekc if the queue is empty
    return queue.head == NULL;       //if the head is null then the queue is empty
}

void EnQueue(Achats_En_Attente*  queue, char* info){     //add an element to the queue
    QueueElement* newElement = (QueueElement*)malloc(sizeof(QueueElement));    //allocate memory for the new element
    if(newElement == NULL){       //check for memory allocation error
        printf("Memory allocation error!\n");
        return;
    }
    strcpy(newElement->info, info);   //copy the info to the new element
    newElement->next = NULL;        //set the new element's next pointer to null

    if(QueueEmpty(* queue)){    //if the queue is empty the new element is both the head and the tail in the queue
         queue->head = newElement;
         queue->tail = newElement;
    }else{
        queue->tail->next = newElement;      //set the current tail's next pointer to the new element because we inserted it at the end of the queue
        queue->tail = newElement;
    }
}

char* DeQueue(Achats_En_Attente* queue){      //remove an element from the queue
    if(QueueEmpty(*queue)){
        return NULL;     //return null because there is nothing to dequeue
    }
    QueueElement* temp = queue->head;      //temporary pointer to store the head of the queue
    char* info =(char*)malloc(100 * sizeof(char));
    strcpy(info, temp->info);        //copy the info in the head to return it later
   queue->head = queue->head->next;        //make the next element of the queue the new head of the queue

    if(queue->head == NULL){
        queue->tail = NULL;      //if the queue is empty after dequeeuing, make the tail null
    }
    free(temp);        //free the memory allocated for the old head
    return info;      //return the info of the dequeued element
}


//********CLIENT AND LISTS FUNCTIONS*********** 


int GenerateAccountNumber() {
    return accountCounter++;
}

ClientRecord CreateClientRecord(char* name, int accountNum) {  //creating a client record
    ClientRecord client;
    
    strcpy(client.Name, name);  //assigning the name of the client
    client.AccountNumber = GenerateAccountNumber();  
    client.SubscriptionStatus = false;  //initialize to false since a new client logically has no subscriptions yet
    InitStack(&client.usages_restants);// initialize the stack and queue to null for a new client
    InitQueue(&client.achats_en_attente);//passing by address to modify the original stack and queue
    
    return client;
}

Node* CreateNode(ClientRecord client){      //creating w new node for the new client
    Node* newNode = (Node*)malloc(sizeof(Node));      //check memory allocation error
    if (newNode == NULL){
        printf("Memory allocation error!\n");
        return NULL;
    }
    newNode->client = client;     //assigning the client record to the new node
    newNode->next = NULL;      //initializing the node's next pointer to null
    return newNode;     //returning the created node
}

void AddClient(List* list, ClientRecord client){     //adding a new client to the clients data base
    Node* newNode = CreateNode(client);    //create a new node for the new client
    if (newNode == NULL) return;     //check for memory allocation error

    if(*list == NULL){    //check if there are no clients yet
        *list = newNode;    //make the new node the first node in the list
    } else {
        Node* temp = *list;    //temporary pointer to traverse the list to find its end
        while (temp->next != NULL){
            temp = temp->next;
        }    //end of the list found
        temp->next = newNode;    //adding the new node to the end of the list
    }
}

Node* SearchClientByAccount(List list , int accountNumber){  //searchinf for a client in the list by his account number
    Node* temp = list;    //temporary pointer to traverse the list
    while(temp != NULL){    //looping while the list is not empty
        if(temp->client.AccountNumber == accountNumber){
            return temp;    //returning the node found
        }
        temp = temp->next;     //moving to the next node
    }
    return NULL;     //if no node if found return null
}

Node* SearchClientByName(List list , char* name){  //function to search for a client by his name
    Node* temp = list;   //temporary pointer to traverse the list

    while(temp != NULL) {   //looping while the list is not empty
        if(strcmp(temp->client.Name, name) == 0){  //comparaison between the name of the current node and the name of the client
           return temp;   //returning the name of the client if found
        }
        temp = temp->next;   // moving through the nodes of the list
    }
    return NULL;   //returning null if the name of the client is not found
}

void ModifyClientInfo(List list, int accountNumber, char* newName){   //modifying the information of a client in the list
    Node* node = SearchClientByAccount(list, accountNumber);    //finding hte node of the client to modify
    if(node != NULL){    //if the node found is not empty
        strcpy(node->client.Name, newName);  //updating the name
        printf("Client information updated successfully !\n");   //confirmation message
    } else {    //if the node is empty then the client doesn't exist in the list
        printf("client not found!\n");
    }
}


bool CheckSubscription(List list, int accountNumber){  //chacking if a client has an active subscription
    Node* node = SearchClientByAccount(list, accountNumber);    //searchinf for the client node
    if(node != NULL){
        return node->client.SubscriptionStatus;    //if node found then we return the staus
     }
     return false;   //if not found then the client has no active subscription
}

void DisplayClients(List list){    //displaying all clients in the data base
    if(list == NULL){     //if the list is empty then we have no clients in the data base
        printf("\n No clients in the database .\n");
        return;
     }

     printf("\n*********** CLIENT LIST ***********\n");
     Node* temp = list;   //temporary pointer to traverse the list
     while (temp != NULL){   //looping while the list is not empty
        printf("Account Number: %d\n" , temp->client.AccountNumber);
        printf("Name: %s\n ", temp->client.Name);
        printf("Subscription Status: %s\n", temp->client.SubscriptionStatus ? "Active" : "Inactive");
        printf("Remaining Usages: %s\n",StackEmpty(temp->client.usages_restants) ? "0" : "Available");
        printf("--------------------------------\n");
        temp = temp->next;   //moving to the next node
     }
}

void AddPremiumService(Node* clientNode, int n){   //adding premium service to a client
    if(clientNode == NULL){   //if the client doesn't exist we can't add him a premium service
        printf("Client not found!\n");
        return;
    }

    clientNode->client.SubscriptionStatus = true;  //setting the subscription status to active  

    for(int i = 1; i <= n; i++){    //pushing n usages to the client's stack
        char usage[100];
        sprintf(usage , "usage Right #%d", i);
        Push(&clientNode->client.usages_restants , usage);
    }

    printf("Premium service with %d usages added successfully!\n", n);   //confirmation message
}

void UseService(Node* clientNode){    //function to allow the client to use the service
    if(clientNode == NULL){    //if the client doesn't exist in the data base we can't allow him to use the service
        printf("Client not found!\n");
        return;
    }

    char choice;   //variable to store the user's choice to consume another usage or not

    do{
        if(StackEmpty(clientNode->client.usages_restants)){   //if the stack is empty that means the clients consumed all his usages
            printf("\nThe client is not allowed to use this service (no remaining usages)\n");
            break;
        }

             //pop from stack
        char* usage = Pop(&clientNode->client.usages_restants);
        printf("\nThe client is allowed to use this service \n");
        printf("Consumed ; %s\n", usage);  //display the usage consumed 
         EnQueue(&clientNode->client.achats_en_attente, usage);   //Enqueue to queue
        free(usage);   //freeing the memory allocated for the usage string
        printf("\n Do you want to consume another usage ?"); //ask if user wants to consume another usage
        printf("Enter the letter 'Y' for yes \n");   
        scanf("%c" ,&choice);
    }while(choice == 'y' || choice == 'Y');   //looping while the client want to consume another usage

    //Display all consumed services from queue

    printf("\n*********CONSUMED SERVICES (in order)*********\n");
    int count = 1;
    while(!QueueEmpty(clientNode->client.achats_en_attente)){   //looping while the queue is not empty
        char* service = DeQueue(&clientNode->client.achats_en_attente);   //dequeueing the consumed service
        printf("%d. %s\n", count++ , service);   //displaying the consumed service
        free(service);     //freeing the memory allocated for the service string
    }
    printf("**********************************************\n");}


void FreeList(List *list) {
    Node *current = *list;
    
    while (current != NULL) {
        Node *temp = current;
        
        // Free stack
        char *info = Pop(&temp->client.usages_restants);
        while (info != NULL) {
            free(info);
            info = Pop(&temp->client.usages_restants);
        }
        
        // Free queue
        char *queueInfo = DeQueue(&temp->client.achats_en_attente);
        while (queueInfo != NULL) {
            free(queueInfo);
            queueInfo = DeQueue(&temp->client.achats_en_attente);
        }
        
        current = current->next;
        free(temp);
    }
    
    *list = NULL;
}
void ClearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
