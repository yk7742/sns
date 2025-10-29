#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
void main()
{
int sd,nsd,len,clilen;
char sendmsg[30],recvmsg[30];
struct sockaddr_in server,client;
sd=socket(AF_INET,SOCK_STREAM,0);
server.sin_family=AF_INET;
server.sin_addr.s_addr=htonl(INADDR_ANY);
server.sin_port=htons(55500);
bind(sd,(struct
sockaddr*)&server,sizeof(server));
clilen=sizeof(client);
listen(sd,5);
nsd=accept(sd,(struct
sockaddr*)&client,&clilen);
do
{
recv(nsd,recvmsg,30,0);
printf("Client says : %s",recvmsg);
printf("Enter the message: ");
fgets(sendmsg,30,stdin);
len=strlen(sendmsg);
sendmsg[len-1]='0';
send(nsd,sendmsg,30,0);
} 
while (strcmp("bye",recvmsg)!=0);
}
