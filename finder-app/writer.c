// Write a C application finder-app/writer.c which can be used as an alternative to the finder-app/writer.sh test script created in assignment1.
//
//   Creates a new file with name writefile with content writestr, overwriting any existing file. Assume the directory is created by the caller.
//
//   Accepts the following arguments:
//     - the first argument is a full path to a file (including filename) on the filesystem, referred to below as writefile;
//     - the second argument is a text string which will be written within this file, referred to below as writestr.
//
//   Exits with value 1 error and print statements if any of the arguments above were not specified.
//   Exits with value 1 and error print statement if the file could not be created.
//
//   writer.sh example: writer.sh /tmp/aesd/assignment1/sample.txt ios creates file /tmp/aesd/assignment1/sample.txt with content: ios
//
//   Setup syslog logging for your utility using the LOG_USER facility.
//     Use the syslog capability to write a message "Writing <string> to <file>"
//       - <string> is the text string written to file.
//       - <file> is the file created by the script.
//       - This should be written with LOG_DEBUG level.
//     Use the syslog capability to log any unexpected errors with LOG_ERR level.

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <syslog.h>
#include <assert.h>

void print_usage(const char *prg_name) {
    fprintf(stderr, "Usage:\n"
                    "  %s WRITEFILE WRITESTR\n\n"

                    "Description:\n"
                    "  Create a new file WRITEFILE containing WRITESTR\n"
                    "  If the file already exists, it will be overwritten\n"
                    "  The containing path is assumed to already exist\n\n"

                    "Required Arguments:\n"
                    "  WRITEFILE: Path of file to create\n"
                    "  WRITESTR : String to write into new file\n"

                    , prg_name
    );
}

int main(int argc, char** argv) {
    openlog("writer", LOG_PID|LOG_CONS, LOG_USER);

    if (argc != 3) {
        const char *emsg = "Error: This program takes two arguments\n";
        syslog(LOG_ERR, "%s", emsg); fprintf(stderr, "%s", emsg);
        print_usage(argv[0]);
        return 1;
    }
    const char *writefile = argv[1];
    const char *writestr  = argv[2];

    int fd = open(writefile, O_WRONLY|O_CREAT|O_TRUNC, 0744); assert(fd >= 0);

    char debug_msg[512]; snprintf(debug_msg, sizeof(debug_msg), "Writing %s to %s\n", writestr, writefile);
    syslog(LOG_DEBUG, "%s", debug_msg); printf("%s", debug_msg);
    ssize_t written = write(fd, writestr, strlen(writestr)); assert(written);

    int close_res = close(fd); assert(close_res==0);

    closelog();
}

