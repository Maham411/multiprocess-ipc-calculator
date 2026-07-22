
// OS

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
int calculate(int num1, char operator, int num2)
 {
    
        if(operator == '+')
        { return num1 + num2;
        }
        else if (operator == '-')
        { return num1 - num2;
        }
        else if(operator == '*')
        {return num1 * num2;
        }
        else if(operator == '/')
        { 
            if (num2 == 0) {
                printf("Error: Division by zero!\n");
                exit(1); 
            }
            return num1 / num2;
         }
        else
        {
            printf("Error: Invalid operator\n");
            exit(1); 
        }
}

int main(int argc, char* argv[]) 
{
    if (argc != 4)
     {
        printf("Please use \"prg_name num1 operator num2\"\n");
        return 1;
    }
    int num1 = atoi(argv[1]);
    char operator = argv[2][0]; 
    int num2 = atoi(argv[3]);
    int fd1[2]; 
    int fd2[2];  
    if (pipe(fd1) == -1 || pipe(fd2) == -1)
     {
        printf("Pipe not created\n");
        return 1;
    }
    pid_t pid = fork();
    if (pid < 0) {
        printf("Fork fail\n");
        return 1;
    }

    if (pid > 0)
     { 
        close(fd1[0]);  
        close(fd2[1]);
        write(fd1[1], &num1, sizeof(num1));
        write(fd1[1], &operator, sizeof(operator));
        write(fd1[1], &num2, sizeof(num2));
        close(fd1[1]);  
        wait(NULL);
        int result;
        read(fd2[0], &result, sizeof(result));
        close(fd2[0]);  
        printf("Parent PID: %d\n", getpid());
        printf("Child PID: %d\n", pid);
        printf("Result: %d\n", result);

    } 
    else {  
        close(fd1[1]); 
        close(fd2[0]); 
        int r_num1, r_num2;
        char r_operator;
        read(fd1[0], &r_num1, sizeof(r_num1));
        read(fd1[0], &r_operator, sizeof(r_operator));
        read(fd1[0], &r_num2, sizeof(r_num2));
        close(fd1[0]);  
        int result = calculate(r_num1, r_operator, r_num2);
        write(fd2[1], &result, sizeof(result));
        close(fd2[1]); 
    }
    return 0;
}

