#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include "tlpi_hdr.h"

#ifndef BUF_SIZE
#define BUF_SIZE 1024
#endif

int main(int argc, char *argv[])
{
	int outputFd, openFlags;
	mode_t filePerms;
	ssize_t numRead;
	char buf[BUF_SIZE];
	int opt;
	Boolean appendMode = FALSE;

	while ((opt = getopt(argc, argv, "a")) != -1) {
		switch (opt) {
		case 'a':
			appendMode = TRUE;
			break;
		default:
			usageErr("%s [-a] file\n", argv[0]);
		}
	}

	/* Check that we have exactly one filename argument */
	if (optind >= argc)
		usageErr("%s [-a] file\n", argv[0]);

	/* Set up open flags based on whether we're appending or not */
	if (appendMode)
		openFlags = O_CREAT | O_WRONLY | O_APPEND;
	else
		openFlags = O_CREAT | O_WRONLY | O_TRUNC;

	filePerms = S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP |
			S_IROTH | S_IWOTH;

	outputFd = open(argv[optind], openFlags, filePerms);
	if (outputFd == -1)
		errExit("opening file %s", argv[optind]);

	/* Read from stdin and write to both stdout and the file */
	while ((numRead = read(STDIN_FILENO, buf, BUF_SIZE)) > 0) {
		if (write(STDOUT_FILENO, buf, numRead) != numRead)
			fatal("couldn't write whole buffer to stdout");
		
		if (write(outputFd, buf, numRead) != numRead)
			fatal("couldn't write whole buffer to file");
	}

	if (numRead == -1)
		errExit("read");

	if (close(outputFd) == -1)
		errExit("close output");

	exit(EXIT_SUCCESS);
}
