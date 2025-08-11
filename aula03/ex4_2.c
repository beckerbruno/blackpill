// A ser conpilado e executado no host
// Programa para envio e recebimento de dados via serial

#include <stdio.h>
#include <fcntl.h>
#include <termios.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

#define READ_BUF_SIZE 128
#define WRITE_BUF_SIZE 128

void send_command(int serial, char *command, char *data)
{
	int bytes_read = 0;
	int bytes_written = 0;

	bytes_written = write(serial, command, strlen(command));
	sleep(1);
	bytes_read = read(serial, data, READ_BUF_SIZE);
	data[bytes_read] = '\0';
}

int main(int argc, char **argv)
{
	int fd;
	char read_buffer[READ_BUF_SIZE];
	char write_buffer[WRITE_BUF_SIZE];
	int val = 0;

	if (argc != 2)
	{
		printf("Usage: serial_host_cmd <port>\n");

		return -1;
	}

	fd = open(argv[1], O_RDWR | O_NOCTTY | O_NDELAY);

	if (fd == -1)
	{
		printf("\nError opening port");
		return -1;
	}

	read(fd, read_buffer, READ_BUF_SIZE);

	while (1)
	{
		printf("cmd: ");
		fgets(write_buffer, WRITE_BUF_SIZE, stdin);
		send_command(fd, write_buffer, read_buffer);
		printf("read: %s\n", read_buffer);
	}

	close(fd);

	return 0;
}