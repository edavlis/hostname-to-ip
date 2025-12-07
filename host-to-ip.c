#include <netinet/in.h>
#include <string.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <stdio.h>
#include <sys/socket.h>
#include <netdb.h>


int main(int argc, char **argv) {
	
	struct addrinfo hints;
	struct addrinfo *serverinfo, *p; 
	int status;
	// err handlke here
	
	if (argc != 2) {
		printf("Usage:\n\t./host-to-ip <hostname>\nExample:\n\t./host-to-ip google.com\n");
		return 1;
	}
	
	hints.ai_family = AF_UNSPEC; // ipv4 or ipv6 we really dgaf
	hints.ai_socktype = SOCK_STREAM; // tcp 

	if ((status = getaddrinfo(argv[1],NULL,&(hints),&serverinfo)) != 0) {
		perror("getaddrinfo ");
		return 1;
	}

	struct sockaddr_in *ipv4SA;
	struct sockaddr_in6 *ipv6SA;
	char ipaddr[INET6_ADDRSTRLEN];
	void *addr;
	char *ipver;

	for (p = serverinfo; p != NULL; p = p->ai_next){ // looping though linked list
		if (p->ai_family == AF_INET){ // if ipv4
			ipv4SA = ( struct sockaddr_in *)p->ai_addr;
			addr = &(ipv4SA->sin_addr);
			ipver = "IPv4";
		}
		if (p->ai_family == AF_INET6) {
			ipv6SA = (struct sockaddr_in6 *)p->ai_addr;
			addr = &(ipv6SA->sin6_addr);
			ipver = "IPV6";
		}

		inet_ntop(p->ai_family,addr,ipaddr,sizeof ipaddr);
		printf("%s:\t%s\n", *argv,ipaddr);
	}


}
