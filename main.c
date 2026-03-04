//gcc main.c -o main -lm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>
#include<unistd.h>
#include <arpa/inet.h>
#include <signal.h>
#include <sys/wait.h>
#include <termios.h>
#include <pthread.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#define PORT 1337
#define BUFFER_SIZE 2048
volatile bool running = true;
struct termios old_t;
 int DlinaChisla(int a);
 void vivod(int y, int x, int arr[y][x]);
 void zapolnenie(int y, int x, int arr[y][x]);
 void shag(int y, int x, int arr[y][x]);
 void avto(int y, int x, int arr[y][x]);
 void localpattern(int y, int x, int arr[y][x]);
 void gotovie(int y, int x, int arr[y][x],int sock);
 int supershag(int y, int x, int arr[y][x],int i,int j,int arr2[y][x]);
 void error();
 void start();
 void* keyboard_thread(void* arg);
 void disable_buffered_input();
int main(){
    /////server
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE];
    char message[BUFFER_SIZE];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("Socket creation failed");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Connect to localhost (127.0.0.1)
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        perror("Invalid address");
        close(sock);
        exit(1);
    }

    if (connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Connection failed");
        close(sock);
        exit(1);
    }





    /////server
    start();
    printf("Y = ");
    int x,y;
    scanf("%i", &y);
    printf("X = ");
    scanf("%i", &x);
    
    int arr[y][x];
    for(int i=0; i<y;i++){
    for (int j = 0; j<x;j++){
        arr[i][j]=0;
       // printf(" %i",arr[i][j]);
    }
    //printf("\n");35
    }
        printf("\033c\n");
    while(true){
    vivod( y,  x, arr);
    int c;
    printf(" selest option:\n 1 - Enter coordinates\n 2 - step\n 3 - AutoStep\n 4 - Online Patterns(only for 35*35 or more)\n 5 - local pattern\n ");
    scanf("%i",&c);
    if (c==1){zapolnenie(y, x, arr);}
    if (c==2){shag(y,x,arr);}
    if (c==3){avto(y,x,arr);}
    if (c==4){gotovie(y,x,arr,sock);}
    if (c==5){localpattern(y,x,arr);}
    else{printf("\033c");}
    }
    


}
void vivod(int y, int x, int arr[y][x]){
    // arr[0][0]=1;
    // arr[0][15]=1;
    // arr[15][15]=1;
    // arr[16][15]=1;
    // arr[17][15]=1;
    // arr[18][15]=1;
    // arr[15][14]=1;
    // arr[16][14]=1;
    // arr[19][19]=1;
    // arr[19][0]=1;
     for (int i = DlinaChisla(x)-1; i>-1;i--){
        printf("   ");
        for(int j = 0;j<DlinaChisla(y+1);j++){printf(" ");}
        for (int j = 1; j<x+1;j++){
            int c = j;
            int k = pow(10,i);
            c = c/k;
            c = c%10;
            if(DlinaChisla(j)==1 && c==0){
                printf("  ");
                continue;
            }
            printf("%i ",c );
        }
        printf("\n");
    }
    printf("  ");
    for(int j = 0;j<DlinaChisla(y+1);j++){printf(" ");}
    for (int i = 0 ; i<x; i++){
       printf(" _"); 
    }
    printf(" ");
    printf(" \n");
    for (int i = 0 ; i<y; i++){
        for(int j = 0;j<DlinaChisla(y+1)-DlinaChisla(i+1);j++){
            printf(" ");}
         printf(" %i|",i+1);
        for (int j = 0 ; j<x;j++){
            if(arr[i][j]==0){
                printf("  ");
            }
            else{
                printf(" #");
            }
        }
    printf(" |%i\n",i+1);
    }
    printf("  ");
    for(int j = 0;j<DlinaChisla(y+1);j++){printf(" ");}
    for (int i = 0 ; i<x; i++){
       printf(" ¯"); 
    }
    printf(" ");
    printf(" \n");
    for (int i = DlinaChisla(x)-1; i>-1;i--){
        printf("   ");
        for(int j = 0;j<DlinaChisla(y+1);j++){printf(" ");}
        for (int j = 1; j<x+1;j++){
            int c = j;
            int k = pow(10,i);
            c = c/k;
            c = c%10;
            if(DlinaChisla(j)==1 && c==0){
                printf("  ");
                continue;
            }
            printf("%i ",c );
        }
        printf("\n");
    }
}
 void zapolnenie(int y, int x, int arr[y][x]){
       // printf("\nvvedite kordinati\n");
    printf("\ny = ");
    int y2,x2;
    scanf("%i", &y2);
    printf("x = ");
    scanf("%i", &x2);
    if (y2<1 || y2>y || x2<1 || x2>x){
            printf("\033c\n");
        error();
    }
    else{
        if(arr[y2-1][x2-1]==1){
            arr[y2-1][x2-1]=0;
        }
        else{
            arr[y2-1][x2-1]=1;
        }
        printf("\033c\n");
    }
 }
  void shag(int y, int x, int arr[y][x]){
      int arr2[y][x];
      for(int i = 0; i<y;i++){
          for(int j = 0; j<x;j++){
            arr2[i][j]=arr[i][j];
              
          }
      }
      for(int i = 0; i<y;i++){
          for(int j = 0; j<x;j++){
              int kol = 0;
              if(i==0 || j==0 || i==y-1 || j==x-1){
                  
                  kol=supershag(y,x,arr,i,j,arr2);
              }
              else{
              if(arr[i-1][j-1]==1){kol++;}
              if(arr[i-1][j+1]==1){kol++;}
              if(arr[i-1][j]==1){kol++;}
              if(arr[i][j+1]==1){kol++;}
              if(arr[i][j-1]==1){kol++;}
              if(arr[i+1][j-1]==1){kol++;}
              if(arr[i+1][j+1]==1){kol++;}
              if(arr[i+1][j]==1){kol++;}
              }
              //if (kol!=0){ printf("\n y = %i x = %i kol = %i",i,j,kol);}
              if(arr[i][j]==0 && kol==3){
                  arr2[i][j]=1;
                  continue;
              }
              if(arr[i][j]==0){continue;}
              if (kol<2){arr2[i][j]=0;}
              if (kol>3){arr2[i][j]=0;}
      }
  }
 for(int i = 0; i<y;i++){
          for(int j = 0; j<x;j++){
            arr[i][j]=arr2[i][j];
              
          }
      }
      printf("\033c\n");
  }
  int supershag(int y, int x, int arr[y][x],int i,int j,int arr2[y][x]){
     int kol = 0;
      if(i == 0 && j == 0){
          if(arr[i][j+1]==1){kol++;}
          if(arr[i+1][j]==1){kol++;}
          if(arr[i+1][j+1]==1){kol++;}
          return kol;
      }
      if(i == y-1 && j == 0){
          if(arr[i][j+1]==1){kol++;}
          if(arr[i-1][j]==1){kol++;}
          if(arr[i-1][j+1]==1){kol++;}
          return kol;
      }
      if(i == y-1 && j == x-1){
          if(arr[i][j-1]==1){kol++;}
          if(arr[i-1][j]==1){kol++;}
          if(arr[i-1][j-1]==1){kol++;}
          return kol;
      }
      if(i == 0 && j == x-1){
          if(arr[i][j-1]==1){kol++;}
          if(arr[i+1][j]==1){kol++;}
          if(arr[i+1][j-1]==1){kol++;}
          return kol;
      }
      if (i==0){
              if(arr[i+1][j-1]==1){kol++;}
              if(arr[i+1][j+1]==1){kol++;}
              if(arr[i+1][j]==1){kol++;}
              if(arr[i][j+1]==1){kol++;}
              if(arr[i][j-1]==1){kol++;}
              return kol;
      }
      if (i==y-1){
              if(arr[i-1][j-1]==1){kol++;}
              if(arr[i-1][j+1]==1){kol++;}
              if(arr[i-1][j]==1){kol++;}
              if(arr[i][j+1]==1){kol++;}
              if(arr[i][j-1]==1){kol++;}
              return kol;
      }
            if (j==0){
              if(arr[i-1][j]==1){kol++;}
              if(arr[i+1][j]==1){kol++;}
              if(arr[i][j+1]==1){kol++;}
              if(arr[i-1][j+1]==1){kol++;}
              if(arr[i+1][j+1]==1){kol++;}
              return kol;
      }
      if (j==x-1){
              if(arr[i-1][j]==1){kol++;}
              if(arr[i+1][j]==1){kol++;}
              if(arr[i][j-1]==1){kol++;}
              if(arr[i-1][j-1]==1){kol++;}
              if(arr[i+1][j-1]==1){kol++;}
              return kol;
              
      }
  }
  void avto(int y, int x, int arr[y][x]){
    disable_buffered_input();
    pthread_t t;
    pthread_create(&t, NULL, keyboard_thread, NULL);   
      printf("\033c");
               int s=0;
      while(running){
        char c;
         shag(y,x,arr);
         vivod(y,x, arr);
         s=0;
         for(int i = 0;i<y;i++){
             for (int j = 0;j<x;j++){
                if(arr[i][j]==1){
                    s=1;
                    break;
                }
             }
         if (s==1){break;}
         }
          if (s==0){break;}
                  sleep(1);
                  
          
      }

         printf("\033c");
        // vivod( y,  x, arr);
    tcsetattr(STDIN_FILENO, TCSANOW, &old_t);
    running = true;
    pthread_join(t, NULL);

  }
   void gotovie(int y, int x, int arr[y][x],int sock){
       int c = -1;
       char buffer[BUFFER_SIZE]={};
       for(int i =0;i<BUFFER_SIZE;i++)buffer[i]='\0';
       char b='\0';
       send(sock,&c,sizeof(c),0);
       //printf(" 1 - Moi\n 2 - Glider\n 3 - 135-degree MWSS-to-G\n 4 - 25P3H1V0.1\n 5 - smiley\n 6 - revolver\n 7 - short keys\n 8 - diamon ring\n 9 - Achims p16\n " );
       //int valread = read(new_socket, a, sizeof(a));
    int pos=0;
//        while (read(sock, &b, 1) > 0) {
//     buffer[pos++] = b;
//     if (b == '\0') break;
// }
    read(sock,buffer,279);
    int kol=1;
    printf("(%i) ",kol);
    for(int i = 0;buffer[i]!='\0';i++){
        if(buffer[i]=='&')if(buffer[i+1]!='\0')printf("\n(%i) ",++kol);else printf("\n");
        else printf("%c",buffer[i]);


    }
    printf("Enter numer - ");
        //usleep(10000);
       scanf("%i", &c);
       send(sock,&c,sizeof(c),0);
       int intbuffer[1225]={};
       for(int i =0;i<1225;i++)intbuffer[i]=0;
       read(sock,intbuffer,1225*sizeof(int));
       int kol2=0;
       for(int i =0;i<35;i++)
       for(int j = 0;j<35;j++){arr[i][j]=intbuffer[kol2++];printf("%i ", intbuffer[kol2]);}



        

   }
 
int DlinaChisla(int a){
    int b=0;
    for (int i = 0; a != 0;i++){
        a=a/10;
        b++;
    }
    
 return b;
}
void error(){
        printf(" ___  ___  ___  ___  ___ \n");
    printf("| __>| . \\| . \\| . || . \\ \n");
    printf("| _> |   /|   /| | ||   / \n");
    printf("|___>|_\\_\\|_\\_\\`___'|_\\_\\ \n\n");

}
void start(){
    printf(" ______     ______    \n");
    printf("/\\  ___\\   /\\  __ \\   \n");
    printf("\\ \\ \\__ \\  \\ \\  __ \\  \n");
    printf(" \\ \\_____\\  \\ \\_\\ \\_\\ \n");
    printf("  \\/_____/   \\/_/\\/_/ \n");
    printf("                      \n");   
    sleep(1);
    printf("\033c");
     printf(" ______     ______     __    __     ______    \n");
    printf("/\\  ___\\   /\\  __ \\   /\\ \"-./  \\   /\\  ___\\   \n");
    printf("\\ \\ \\__ \\  \\ \\  __ \\  \\ \\ \\-./\\ \\  \\ \\  __\\   \n");
    printf(" \\ \\_____\\  \\ \\_\\ \\_\\  \\ \\_\\ \\ \\_\\  \\ \\_____\\ \n");
    printf("  \\/_____/   \\/_/\\/_/   \\/_/  \\/_/   \\/_____/ \n");
    printf("                                              \n");
    sleep(1);
    printf("\033c");
      printf(" ______     ______     __    __     ______        ______     ______     \n");
    printf("/\\  ___\\   /\\  __ \\   /\\ \"-./  \\   /\\  ___\\      /\\  __ \\   /\\  ___\\    \n");
    printf("\\ \\ \\__ \\  \\ \\  __ \\  \\ \\ \\-./\\ \\  \\ \\  __\\      \\ \\ \\/\\ \\  \\ \\  __\\    \n");
    printf(" \\ \\_____\\  \\ \\_\\ \\_\\  \\ \\_\\ \\ \\_\\  \\ \\_____\\     \\ \\_____\\  \\ \\_\\      \n");
    printf("  \\/_____/   \\/_/\\/_/   \\/_/  \\/_/   \\/_____/      \\/_____/   \\/_/      \n");
    printf("                                                                         \n");
    sleep(1);
    printf(" __         __    \n");
    printf("/\\ \\       /\\ \\   \n");
    printf("\\ \\ \\____  \\ \\ \\  \n");
    printf(" \\ \\_____\\  \\ \\_\\ \n");
    printf("  \\/_____/   \\/_/ \n");
    printf("                  \n");
    sleep(1);
    printf("\033c");
          printf(" ______     ______     __    __     ______        ______     ______     \n");
    printf("/\\  ___\\   /\\  __ \\   /\\ \"-./  \\   /\\  ___\\      /\\  __ \\   /\\  ___\\    \n");
    printf("\\ \\ \\__ \\  \\ \\  __ \\  \\ \\ \\-./\\ \\  \\ \\  __\\      \\ \\ \\/\\ \\  \\ \\  __\\    \n");
    printf(" \\ \\_____\\  \\ \\_\\ \\_\\  \\ \\_\\ \\ \\_\\  \\ \\_____\\     \\ \\_____\\  \\ \\_\\      \n");
    printf("  \\/_____/   \\/_/\\/_/   \\/_/  \\/_/   \\/_____/      \\/_____/   \\/_/      \n");
    printf("                                                                         \n");
    
    printf(" __         __     ______   ______    \n");
    printf("/\\ \\       /\\ \\   /\\  ___\\ /\\  ___\\   \n");
    printf("\\ \\ \\____  \\ \\ \\  \\ \\  __\\ \\ \\  __\\   \n");
    printf(" \\ \\_____\\  \\ \\_\\  \\ \\_\\    \\ \\_____\\ \n");
    printf("  \\/_____/   \\/_/   \\/_/     \\/_____/ \n");
    printf("                                      \n");
    
    
    
    
}

void disable_buffered_input() {
    struct termios new_t;
    tcgetattr(STDIN_FILENO, &old_t);
    new_t = old_t;
    new_t.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_t);
}


void* keyboard_thread(void* arg) {
    char c;
    while (1) {
        c = getchar();
        if (c == 's') {
            running = false;
            break;
        }
    }
    return NULL;
}


void localpattern(int y, int x, int arr[y][x]){
key_t key = ftok("shmfile",10);
int id = shmget(key, 1225*sizeof(int),0777 | IPC_CREAT);
int *arr2 = (int*) shmat(id, NULL, 0);
       int kol=0;
       for(int i =0;i<35;i++)
       for(int j = 0;j<35;j++){arr[i][j]=arr2[kol++];}


}