#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<signal.h>
#include<sys/wait.h>


pid_t child_pid = -1; 

void handle_signals(int signum)
{
    if(child_pid <= 0)
    return;

    if(signum == SIGINT)
    {
        printf("[Controller] Received SIGINT....Stopping Child process with child PID =  %d\n",child_pid);//signal to stop child process
        kill(child_pid, SIGINT);
    }
    else if(signum == SIGCONT)
    {
         printf("[Controller] Received SIGCONT....Restarting Child process with child PID =  %d\n",child_pid);  //signal to restart child process
         kill(child_pid, SIGCONT);
    }
    else if(signum == SIGTERM)
    {
         printf("[Controller] Received SIGTERM....Terminating child with child PID =  %d and exiting...\n",child_pid);  //signal to terminate the child process
         kill(child_pid, SIGCONT);
    }
    
}

int main()
{
 struct sigaction sa;
 sa.sa_handler = handle_signals;
 sa.sa_flags = 0;
 sigemptyset(&sa.sa_mask); //no other signals would be blockeed when sig handler is executing

 sigaction(SIGINT,&sa,NULL);
 sigaction(SIGCONT,&sa,NULL);
 sigaction(SIGTERM,&sa,NULL);

 child_pid = fork();
 if(child_pid < 0)
 {
    perror("fork failed");
    exit(1);
 }
else if(child_pid == 0)
{
    printf("[Child] process created with PID =  %d\n",getpid());   //inside child process
   while(1)
   {
    printf("[Child] Running....\n");
    sleep(1);
   }
}
else
{
      printf("[Controller] process created with PID =  %d\n",getpid()); 
      printf("[Controller] process managing child with PID =  %d\n",child_pid);  //inside parent process
      printf("Use: kill -SIGCONT %d or kill -SIGTERM  %d\n",getpid(),getpid());
      int status;
      waitpid(child_pid,&status,0);
      printf("[Controller] child exited with status = %d\n",status); 
}

 return 0;

}