
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <stdio.h>

int main2(){
key_t key = ftok("shmfile",10);
int id = shmget(key, 1225*sizeof(int),0777 | IPC_CREAT);
int *arr = (int*) shmat(id, NULL, 0);
//int arr[1225];
FILE *f = fopen("ptr.txt", "r");
if (f == NULL)printf("error file\n");
int c;
for(int i =0;i<1225;i++){
c = fgetc(f);
arr[i]=c-'0';
}
fclose(f);
shmdt(arr);
}