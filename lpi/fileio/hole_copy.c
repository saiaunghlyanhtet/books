#include <sys/stat.h>
#include <fcntl.h>
#include "tlpi_hdr.h"

#ifndef BUF_SIZE
#define BUF_SIZE 1024
#endif

int main(int argc, char *argv[])
{
	int inputFd, outputFd, openFlags;
	mode_t filePerms;
	ssize_t numRead;
	char buf[BUF_SIZE];
	int i;
	Boolean isHole;

	if (argc != 3 || strcmp(argv[1], "--help") == 0)
		usageErr("%s old-file new-file\n", argv[0]);

	inputFd = open(argv[1], O_RDONLY);
	if (inputFd == -1)
		errExit("opening file %s", argv[1]);

	openFlags = O_CREAT | O_WRONLY | O_TRUNC;
	filePerms = S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP |
			S_IROTH | S_IWOTH;

	outputFd = open(argv[2], openFlags, filePerms);
	if (outputFd == -1)
		errExit("opening file %s", argv[2]);

	while ((numRead = read(inputFd, buf, BUF_SIZE)) > 0) {
		/* Check if the entire buffer contains only null bytes */
		isHole = TRUE;
		for (i = 0; i < numRead; i++) {
			if (buf[i] != '\0') {
				isHole = FALSE;
				break;
			}
		}

		if (isHole) {
			/* Create a hole by seeking forward */
			if (lseek(outputFd, numRead, SEEK_CUR) == -1)
				errExit("lseek");
		} else {
			/* Write the data normally */
			if (write(outputFd, buf, numRead) != numRead)
				fatal("couldn't write whole buffer");
		}
	}

	if (numRead == -1)
		errExit("read");

	if (close(inputFd) == -1)
		errExit("close input");
	if (close(outputFd) == -1)
		errExit("close output");

	exit(EXIT_SUCCESS);
}
