#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "unistd.h"
#include "fcntl.h"
#include "errno.h"
#include "signal.h"
#include "pthread.h"
#include "sys/socket.h"
#include "netinet/in.h"
#include "arpa/inet.h"
#include "ifaddrs.h"

#define BUFFER_SIZE 8192

volatile int keep_running = 1;
int request_count = 0;
char * html_content = NULL;
off_t html_size = 0;
int server_fd = -1;

void print_local_ips (int port) 
{
	struct ifaddrs * ifaddr , * ifa;
	getifaddrs (&ifaddr);
	struct sockaddr_in *sa;
	char * ip = malloc (INET_ADDRSTRLEN);
	for (ifa = ifaddr ; ifa ; ifa = ifa -> ifa_next)
	{
		if (!ifa -> ifa_addr || ifa -> ifa_addr -> sa_family != AF_INET)
			continue;
		sa = (struct sockaddr_in *) ifa -> ifa_addr;
		inet_ntop (AF_INET , &(sa -> sin_addr) , ip , INET_ADDRSTRLEN);
		printf ("Listening on http://%s:%d\n" , ip , port);
	}
	freeifaddrs (ifaddr);
	free (ip);
}

void * input_thread_func (void * arg)
{
	char ch;
	while ((ch = getchar()) != EOF)
	{
		if (ch == 'q' || ch == 'Q')
		{
			keep_running = 0;
			shutdown (server_fd , SHUT_RDWR);
			close (server_fd);
			break;
		}
	}
	return NULL;
}

int main (int argc , char ** argv)
{
	if (argc != 3)
	{
		fprintf (stderr , "[-] usage : %s <html_file> <port>\n", argv [0]);
		return -1;
	}
	char * filename = argv [1];
	int port = atoi (argv [2]);
	int html_fd = open (filename , O_RDONLY);
	if (html_fd < 0)
	{
		fprintf (stderr , "[-] ERROR in open the %s file\n" , filename);
		return -1;
	}
	html_size = lseek (html_fd , 0 , SEEK_END);
	lseek (html_fd , 0 , SEEK_SET);
	html_content = malloc (html_size + 1);
	if (!html_content)
	{
		fprintf (stderr , "[-] ERROR in allocate the Memory\n");
		close (html_fd);
		return -1;
	}
	read (html_fd , html_content , html_size);
	html_content [html_size] = '\0';
	close (html_fd);
	server_fd = socket (AF_INET , SOCK_STREAM , 0);
	if (server_fd < 0)
	{
		fprintf (stderr , "ERROR in Create Socket\n");
		free (html_content);
		return -1;
	}
	int opt = 1;
	setsockopt (server_fd , SOL_SOCKET , SO_REUSEADDR , &opt , sizeof (opt));
	struct sockaddr_in addr;
	memset (&addr , 0 , sizeof (addr));
	addr.sin_family = AF_INET;
	addr.sin_addr.s_addr = INADDR_ANY;
	addr.sin_port = htons (port);
	if (bind (server_fd , (struct sockaddr *)&addr , sizeof(addr)) < 0)
	{
		fprintf (stderr , "[-] ERROR in Bind Socket\n");
		free (html_content);
		close (server_fd);
		return -1;
	}
	if (listen (server_fd , 10) < 0)
	{
		fprintf (stderr , "[-] ERROR in Listen Socket\n");
		free (html_content);
		close (server_fd);
		return -1;
	}
	print_local_ips (port);
	printf ("Press 'q' to quit.\n");
	pthread_t input_thread;
	pthread_create (&input_thread , NULL , input_thread_func , NULL);
	char client_ip [INET_ADDRSTRLEN] , header [1024] , buffer [BUFFER_SIZE];
	int client_fd , lost = 0;
	struct sockaddr_in client_addr;
	socklen_t client_len = sizeof (client_addr);
	ssize_t bytes_read;
	while (keep_running)
	{
		client_fd = accept (server_fd , (struct sockaddr *)&client_addr , &client_len);
		if (client_fd < 0)
		{
			if (!keep_running)
				break;
			printf ("%d Accept Lost.\n" , ++lost);
			continue;
		}
		inet_ntop (AF_INET , &client_addr.sin_addr , client_ip , sizeof (client_ip));
		printf ("Request #%d from %s\n" , request_count + 1 , client_ip);
		request_count ++;
		bytes_read = read (client_fd , buffer , BUFFER_SIZE - 1);
		if (bytes_read <= 0) 
		{
			close (client_fd);
			continue;
		}
		buffer [bytes_read] = '\0';
		snprintf (header , sizeof (header),
				"HTTP/1.1 200 OK\r\n"
				"Content-Type: text/html\r\n"
				"Content-Length: %ld\r\n"
				"Connection: close\r\n"
				"\r\n", html_size);
		write (client_fd , header , strlen (header));
		write (client_fd , html_content , html_size);
		close (client_fd);
	}
	pthread_join (input_thread , NULL);
	printf ("Server stopped. Total requests handled: %d\n", request_count);
	free (html_content);
	printf ("Thank you\nMehmet_Lotfi\ngoodbye.\n");
	return 0;
}
