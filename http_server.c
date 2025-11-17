#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "unistd.h"
#include "fcntl.h"
#include "errno.h"
#include "sys/socket.h"
#include "netinet/in.h"
#include "arpa/inet.h"
#include "ifaddrs.h"

#define BUFFER_SIZE 8192

void print_local_ips (int port)
{
	struct ifaddrs * ifaddr , * ifa;
	getifaddrs (&ifaddr);
	struct sockaddr_in * sa;
	char * ip = malloc (INET_ADDRSTRLEN);
	for (ifa = ifaddr ; ifa ; ifa = ifa -> ifa_next)
	{
		if (!ifa -> ifa_addr || ifa -> ifa_addr -> sa_family != AF_INET)
			continue;
		sa = (struct sockaddr_in *) ifa -> ifa_addr;
		inet_ntop (AF_INET , &(sa -> sin_addr) , ip , INET_ADDRSTRLEN);
		printf ("Listening on http://%s:%d\n" , ip , port);
	}
	freeifaddrs(ifaddr);
	free (ip);
}

int main (int argc , char ** argv)
{
	if (argc != 3)
	{
		fprintf (stderr , "[-] usage : %s <html_file> <port>\n", argv [0]);
		return -1;
	}
	char * filename = argv [1];
	int port = atoi (argv [2]) , html_fd = open (filename , O_RDONLY);
	if (html_fd < 0)
	{
		fprintf (stderr , "[-] ERROR in open the %s file.\n" , filename);
		return -1;
	}
	off_t html_size = lseek (html_fd , 0 , SEEK_END);
	lseek (html_fd , 0 , SEEK_SET);
	char * html_content = malloc (html_size + 1);
	if (!html_content)
	{
		fprintf (stderr , "[-] ERROR in allocation memory for %s file Buffer.\n" , filename);
		close (html_fd);
		return -1;
	}
	read (html_fd , html_content , html_size);
	html_content [html_size] = '\0';
	close (html_fd);
	int server_fd = socket (AF_INET , SOCK_STREAM , 0);
	if (server_fd < 0)
	{
		fprintf (stderr , "[-] ERROR in Socket Creation.\n");
		return -1;
	}
	int opt = 1;
	setsockopt (server_fd , SOL_SOCKET , SO_REUSEADDR , &opt , sizeof (opt));
	struct sockaddr_in addr;
	memset (&addr , 0 , sizeof (addr));
	addr.sin_family = AF_INET;
	addr.sin_addr.s_addr = INADDR_ANY;
	addr.sin_port = htons (port);
	if (bind (server_fd , (struct sockaddr *)&addr , sizeof (addr)) < 0)
	{
		fprintf (stderr , "[-] ERROR in Bind a Socket.\n");
		close (server_fd);
		return -1;
	}
	if (listen (server_fd , 10) < 0)
	{
		fprintf (stderr , "[-] ERROR in listen to Socket.\n");
		close (server_fd);
		return -1;
	}
	print_local_ips(port);
	int client_fd;
	char * buffer = malloc (BUFFER_SIZE) , header [1024];
	if (!buffer)
	{
		fprintf (stderr , "[-] ERROR in allocation memory.\n");
		return -1;
	}
	ssize_t bytes_read;
	while (1)
	{
		client_fd = accept (server_fd , NULL , NULL);
		if (client_fd < 0)
		{
			fprintf (stderr , "[-] ERROR in accept connection from %d Socket descriptor.\nSKIPING...\n" , client_fd);
			continue;
		}
		bytes_read = read (client_fd , buffer , BUFFER_SIZE - 1);
		if (bytes_read <= 0)
		{
			close (client_fd);
			continue;
		}
		buffer [bytes_read] = '\0';
		snprintf (header , sizeof (header) ,
				"HTTP/1.1 200 OK\r\n"
				"Content-Type: text/html\r\n"
				"Content-Length: %ld\r\n"
				"Connection: close\r\n"
				"\r\n", html_size);
		write (client_fd , header , strlen (header));
		write (client_fd , html_content , html_size);
		close (client_fd);
	}
	free (html_content);
	free (buffer);
	close (server_fd);
	return 0;
}
