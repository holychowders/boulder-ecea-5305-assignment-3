#include "systemcalls.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <wait.h>
#include <errno.h>
#include <fcntl.h>
#include <string.h>

/**
 * @param cmd the command to execute with system()
 * @return true if the command in @param cmd was executed
 *   successfully using the system() call, false if an error occurred,
 *   either in invocation of the system() call, or if a non-zero return
 *   value was returned by the command issued in @param cmd.
*/
bool do_system(const char *cmd)
{

/*
 * TODO  add your code here
 *  Call the system() function with the command set in the cmd
 *   and return a boolean true if the system() call completed with success
 *   or false() if it returned a failure
*/
    int result = system(cmd);

    if (!cmd) return true ? result : false; // if cmd is empty, return whether shell is available or not

    if      (result ==  0)   return true;
    else if (result == -1)   perror("Error [system()]");
    else if (result ==  127) fprintf(stderr, "Error [system()]: Shell could not be executed in the child process");
    return false;
}

/**
* @param count -The numbers of variables passed to the function. The variables are command to execute.
*   followed by arguments to pass to the command
*   Since exec() does not perform path expansion, the command to execute needs
*   to be an absolute path.
* @param ... - A list of 1 or more arguments after the @param count argument.
*   The first is always the full path to the command to execute with execv()
*   The remaining arguments are a list of arguments to pass to the command in execv()
* @return true if the command @param ... with arguments @param arguments were executed successfully
*   using the execv() call, false if an error occurred, either in invocation of the
*   fork, waitpid, or execv() command, or if a non-zero return value was returned
*   by the command issued in @param arguments with the specified arguments.
*/

bool do_exec(int count, ...)
{
    // Structure arguments for exec
    va_list args;
    va_start(args, count);
    char * command[count+1];
    for(int i=0; i<count; i++) command[i] = va_arg(args, char *);
    command[count] = NULL;
    va_end(args);

/*
 * TODO:
 *   Execute a system command by calling fork, execv(),
 *   and wait instead of system (see LSP page 161).
 *   Use the command[0] as the full path to the command to execute
 *   (first argument to execv), and use the remaining arguments
 *   as second argument to the execv() command.
 *
*/

    if (!strchr(command[0], '/')) {
        fprintf(stderr, "ERROR: The provided path is not an absolute path: '%s'\n", command[0]);
        return false;
    }

    pid_t pid = fork();
    if (pid == -1) /* error */ {
        perror("ERROR [fork]");
        return false;
    }
    if (pid == 0) /* child */ {
        execv(command[0], command);
        perror("ERROR [execv]");
        _exit(EXIT_FAILURE);
        //return false;
    }
    else /* parent */ {
        while (true) {
            int wstatus;
            pid_t child_pid = wait(&wstatus);
            if (child_pid == -1) /* error */ {
                if (errno == EINTR) /* wait was interrupted */ { continue; }
                perror("ERROR [wait]");
                exit(EXIT_FAILURE);
                return false;
            }
            if (WIFEXITED(wstatus)) {
                int status = WEXITSTATUS(wstatus);
                printf("Child exited with code: %d", status);
                return true ? !status : false;
            }
            if (WIFSIGNALED(wstatus)) {
                printf("Child terminated by signal: %d", WTERMSIG(wstatus));
                return false;
            }
        }
    }
}

/**
* @param outputfile - The full path to the file to write with command output.
*   This file will be closed at completion of the function call.
* All other parameters, see do_exec above
*/
bool do_exec_redirect(const char *outputfile, int count, ...)
{
    va_list args;
    va_start(args, count);
    char * command[count+1];
    for(int i=0; i<count; i++) command[i] = va_arg(args, char *);
    command[count] = NULL;
    // this line is to avoid a compile warning before your implementation is complete
    // and may be removed
    command[count] = command[count];
    va_end(args);

/*
 * TODO
 *   Call execv, but first using https://stackoverflow.com/a/13784315/1446624 as a refernce,
 *   redirect standard out to a file specified by outputfile.
 *   The rest of the behaviour is same as do_exec()
 *
*/

    if (!strchr(command[0], '/')) {
        fprintf(stderr, "ERROR: The provided path is not an absolute path: '%s'\n", command[0]);
        return false;
    }

    pid_t pid = fork();
    if (pid == -1) /* error */ {
        perror("ERROR [fork]");
        return false;
    }
    if (pid == 0) /* child */ {
        int outfd = open(outputfile, O_CREAT|O_WRONLY); // TODO: Handle error
        dup2(outfd, STDOUT_FILENO); // TODO: Handle error
        execv(command[0], command);
        perror("ERROR [execv]");
        _exit(EXIT_FAILURE);
    }
    else /* parent */ {
        while (true) {
            int wstatus;
            pid_t child_pid = wait(&wstatus);
            if (child_pid == -1) /* error */ {
                if (errno == EINTR) /* wait was interrupted */ { continue; }
                perror("ERROR [wait]");
                return false;
            }
            if (WIFEXITED(wstatus)) {
                int status = WEXITSTATUS(wstatus);
                printf("Child exited with code: %d", status);
                return true ? !status : false;
            }
            if (WIFSIGNALED(wstatus)) {
                printf("Child terminated by signal: %d", WTERMSIG(wstatus));
                return false;
            }
        }
    }
}
