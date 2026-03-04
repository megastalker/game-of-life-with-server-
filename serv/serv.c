#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <signal.h>
#include <sys/wait.h>
#include <time.h>
#define PORT 1337
#define BUFFER_SIZE 2048
int sek = 0;
void signalHandler(int sig) {
    sek++;
    //printf("%i\n",sek);
}
timer_t vytvorCasovac(int signal) {
    struct sigevent kam;
    kam.sigev_notify = SIGEV_SIGNAL;
    kam.sigev_signo = signal;
    timer_t casovac;
    timer_create(CLOCK_REALTIME, &kam, &casovac);
    return casovac;
}

void spustiCasovac(timer_t casovac, int sekundy) {
    struct itimerspec casik;
    casik.it_value.tv_sec = sekundy;
    casik.it_value.tv_nsec = 0;
    casik.it_interval.tv_sec = sekundy;
    casik.it_interval.tv_nsec = 0;
    timer_settime(casovac, 0, &casik, NULL);
}

void handle_sigchld(int sig) {
    int status;
    pid_t pid;

    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        printf("Parent: cleaned up child PID %d\n", pid);
    }
}
void handle_usr1(int sig) {
    printf("Parent: got SIGUSR1 from child!\n");
}
int HowMuchP(){
FILE *f = fopen("patterns.txt", "r");
if (f == NULL)printf("error file\n");
int kol=0;
int c;
while((c = fgetc(f)) !=EOF)if(c == '#')kol++;
fclose(f);
return kol;
}
char **name(){
    char **name;
    name = malloc(sizeof(char*)*HowMuchP());
    for(int i =0;i<HowMuchP();i++){
        *(name+i)= malloc(sizeof(char)*30);
        for(int j=0; j<30;j++)*(*(name+i)+j)='\0';
    }
FILE *f = fopen("patterns.txt", "r");
if (f == NULL)printf("error file\n");
int c;
int kol=0;
int kol2=0;
while((c = fgetc(f)) !=EOF){
    if(c == '#'){
        while((c = fgetc(f))!='&')
            {
                *(*(name+kol)+kol2)=(char)c;
                *(*(name+kol)+kol2+1)='&';
                kol2++;

            }
        kol2 = 0;
        //printf("%s\n",*(name+kol));
        kol++;
}
}
fclose(f);
return name;
}
char *PosName(int pos){
char *name=malloc(30*sizeof(char));
for(int i=0;i<30;i++)*(name+30)='\0';
FILE *f = fopen("patterns.txt", "r");
if (f == NULL)printf("error file\n");
int c;
int kol=1;
while((c = fgetc(f))!=EOF){
if(c == '#')
{
if(kol==pos){int kol2 =0;while((c = fgetc(f))!='&'){*(name+(kol2++))=c;}break;}
kol++;
}

}
return name;
}
int *CorPos(int pos){
int *name=malloc(1225*sizeof(int));
FILE *f = fopen("patterns.txt", "r");
if (f == NULL)printf("error file\n");
int c;
int kol=1;
while((c = fgetc(f))!=EOF){
if(c == '&')
{
if(kol==pos){int kol2 =0;while(((c = fgetc(f))!=EOF )&& kol2<1225){*(name+(kol2++))=c-'0';}break;}
kol++;
}

}
fclose(f);
return name;
}





int main(){
signal(SIGUSR1, handle_usr1);
signal(SIGCHLD, handle_sigchld);   

int sockfd = socket(AF_INET, SOCK_STREAM, 0);
if(sockfd==-1)printf("server error");
struct sockaddr_in serv;
struct sockaddr_in client_addr;
memset(&serv, 0, sizeof(serv));
memset(&client_addr, 0, sizeof(serv));
char buffer[BUFFER_SIZE];
socklen_t addr_len = sizeof(client_addr);
serv.sin_family = AF_INET;
serv.sin_port = htons(PORT);
serv.sin_addr.s_addr = INADDR_ANY;
if(bind(sockfd, (struct sockaddr*)&serv, sizeof(serv)) < 0)printf("error");
if(listen(sockfd, 5 )<0)printf("error");

while(1){
int new_socket = accept(sockfd, (struct sockaddr*)&client_addr, &addr_len);
if(new_socket < 0 )printf("error");
printf("Client connected!\n");

//////
pid_t pid = fork();
if(pid == 0){
close(sockfd);
signal(SIGALRM, signalHandler);
timer_t casovac = vytvorCasovac(SIGALRM);
spustiCasovac(casovac, 1);

while(1){
    int a;
    //memset(a, 0, sizeof(a/sizeof(int)));
    a = 0;
    int valread = read(new_socket, &a, sizeof(a));
    //printf("%s", buffer);
    //printf("\n%i\n",valread);
    if (valread <= 0) {
            printf("Client disconnected.\n");
            printf("client working %i seconds\n",sek);
            kill(getppid(), SIGUSR1);
        break;
    }
     printf("Child PID %d received: %d\n", getpid(), a);
     if(a > 0){
        if(a>HowMuchP())printf("error");
        int *val = CorPos(a);
        int value[1225];
        for(int i=0;i<1225;i++){value[i]=*(val+i);}//printf("%i ",value[i]);};
        int k = send(new_socket,value,sizeof(value),0);
        
     }
     if(a == -1){
        int k=0;
        char ** n = name();
        char name[31*HowMuchP()];
        for(int i = 0;i<31*HowMuchP();i++)name[i]='\0';
        for(int i = 0; i<HowMuchP();i++){
            for (int j = 0; j < 30; j++)
            {
                if(*(*(n + i)+j) == '\0')continue;else{name[k] = *(*(n + i)+j);
                k++;}
            }
            
        }
        int kk = send(new_socket,name,sizeof(name),0);
        printf("^^^server send %i",kk);
     }
     
    
}
close(new_socket);
exit(0);
}else if(pid>0){
    close(new_socket);
}else printf("error");
}
    
return 0;
}