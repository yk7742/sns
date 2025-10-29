#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
void main()
{
int csd,len;
char sendmsg[30],recvmsg[30];
struct sockaddr_in server;
csd=socket(AF_INET,SOCK_STREAM,0);
server.sin_family=AF_INET;
server.sin_addr.s_addr=htonl(INADDR_ANY);
server.sin_port=htons(55500);
connect(csd,(struct sockaddr*)&server,sizeof(server));
do
{
printf("\nEnter the message: ");
fgets(sendmsg,30,stdin);
len=strlen(sendmsg);
sendmsg[len-1]='\0';
send(csd,sendmsg,30,0);
recv(csd,recvmsg,30,0);
printf("Server says :%s",recvmsg);
}
 while (strcmp(sendmsg,"bye")!=0);
}
