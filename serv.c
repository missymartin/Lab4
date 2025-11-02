#include <netinet/in.h> //structure for storing address information 
#include <stdio.h> 
#include <string.h>
#include <stdlib.h> 
#include <sys/socket.h> //for socket APIs 
#include <unistd.h> //added to close sockets
#include <sys/types.h> 
#include "list.h"
#include <signal.h>


#define PORT 9001
#define ACK "ACK"

//creating global variables for signal cleanup
list_t *mylist = NULL;
int servSockD = -1;
int clientSocket = -1;

void signal_handler(int sig){
  if(mylist != NULL){list_free(mylist);}
  if(servSockD != -1){close(servSockD);}
  if(clientSocket != -1){close(clientSocket);}
  printf("Gracefully Terminated, m'lady! \n");
  exit(0);
}

int main(int argc, char const* argv[]) 
{ 
  
  signal(SIGINT,signal_handler);
	  int n, val, idx;
    // create server socket similar to what was done in 
    // client program 
    servSockD = socket(AF_INET, SOCK_STREAM, 0); 
  
    // string store data to recv/send to/from client 
    char buf[1024];
		char sbuf[1024];
    char* token;

    // define server address 
    struct sockaddr_in servAddr; 
  



    servAddr.sin_family = AF_INET; 
    servAddr.sin_port = htons(PORT); 
    servAddr.sin_addr.s_addr = INADDR_ANY; 
  
    // bind socket to the specified IP and port 
    bind(servSockD, (struct sockaddr*)&servAddr, 
         sizeof(servAddr)); 
  
    // listen for connections 
    listen(servSockD, 1); 
  
    // integer to hold client socket. 
    clientSocket = accept(servSockD, NULL, NULL); 

    mylist = list_alloc();  // create the list
    if(mylist == NULL){
      fprintf(stderr, "Failed to allocate list\n");
      exit(1);
     } //check if memory was actually allocated

    while(1){
        // recvs messages from client socket 
        n = recv(clientSocket, buf, sizeof(buf), 0);
        if (n <= 0) {
          fprintf(stderr, "Client disconnected or recv error\n");
          break; // or continue, or handle as needed
        }
				buf[n] = '\0';

        if(n > 0){
            token = strtok(buf, " ");
    
						if(strcmp(token,"exit") == 0){
							  list_free(mylist);
							  exit(1);
						}
            if(strcmp(token,"menu") == 0){
							  sprintf(sbuf, "Select from list above. \n");
						}
						else if(strcmp(token,"get_length") == 0){
								// Make a Call
								val = list_length(mylist);
								snprintf(sbuf, sizeof(sbuf), "%s%d", "Length = ", val);
						}
						else if(strcmp(token,"add_front") == 0){
							  token = strtok(NULL, " ");  // get next token (value)
                if (token == NULL) {
                  sprintf(sbuf, "Missing argument\n");
                  send(clientSocket, sbuf, sizeof(sbuf), 0);
                  continue;
                  }
								val = atoi(token);
								// Make a Call
								snprintf(sbuf, sizeof(sbuf), "%s%d", ACK, val);
								list_add_to_front(mylist,val);
						}
						else if(strcmp(token,"remove_position") == 0){
							  token = strtok(NULL, " ");
                if (token == NULL) {
                  sprintf(sbuf, "Missing argument\n");
                  send(clientSocket, sbuf, sizeof(sbuf), 0);
                  continue;
                  }
								idx = atoi(token);
								// Make a Call
								val = list_remove_at_index(mylist,idx);
								snprintf(sbuf, sizeof(sbuf), "%s%d", "Removed Value = ", val);
						}
						else if(strcmp(token,"print") == 0){
              char* listStr;
              listStr = listToString(mylist);
              if (listStr == NULL){
                snprintf(sbuf,sizeof(sbuf), "List is empty");
              }
              else{
                snprintf(sbuf,sizeof(sbuf),"%s", listStr);
              }
						}

						// ADD THE OTHER OPERATIONS
						else if(strcmp(token,"add_back") == 0){
							  token = strtok(NULL, " ");  // get next token (value)
                if (token == NULL) { // ensuring value is present
                  sprintf(sbuf, "Missing argument\n");
                  send(clientSocket, sbuf, strlen(sbuf), 0);
                  continue;
                  }
								val = atoi(token);
								// Make a Call
								snprintf(sbuf, sizeof(sbuf), "%s%d", ACK, val);
								list_add_to_back(mylist,val); 
						}
						else if(strcmp(token,"add_position") == 0){
              //get postion
              token = strtok(NULL, " ");
              if (token == NULL) {
                  sprintf(sbuf, "Missing argument\n");
                  send(clientSocket, sbuf, strlen(sbuf), 0);
                  continue;
                  }
							idx = atoi(token);
              //get value
              token = strtok(NULL, " ");
              if (token == NULL) {
                  sprintf(sbuf, "Missing argument\n");
                  send(clientSocket, sbuf, strlen(sbuf), 0);
                  continue;
                  }
							val = atoi(token);
							// Make a Call
							list_add_at_index(mylist,val,idx);
							snprintf(sbuf, sizeof(sbuf), "%s%d", ACK, val);
						}
						else if(strcmp(token,"remove_back") == 0){
								val = list_remove_from_back(mylist); 
								// Make a Call
								snprintf(sbuf,sizeof(sbuf),"%s%d", "Removed Value = ", val);
						}
						else if(strcmp(token,"remove_front") == 0){
							 	val = list_remove_from_front(mylist); 
								// Make a Call
								snprintf(sbuf,sizeof(sbuf),"%s%d", "Removed Value = ", val); 
						}
						else if(strcmp(token,"get") == 0){
							token = strtok(NULL, " ");
              if (token == NULL) {
                  sprintf(sbuf, "Missing argument\n");
                  send(clientSocket, sbuf, strlen(sbuf), 0);
                  continue;
                  }
							idx = atoi(token);
							val = list_get_elem_at(mylist,idx);
							snprintf(sbuf,sizeof(sbuf),"%s%d", "Value at Index = ", val);
						}
                // send's messages to client socket 
            send(clientSocket, sbuf, strlen(sbuf), 0);
        }
				memset(buf, '\0', 1024);
        memset(sbuf, '\0', 1024);

    }
  
    return 0; 
}
