#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <arpa/inet.h>






#include <stdio.h>

void print_banner() {
    printf(" __  __             _____ _                       _       \n");
    printf("|  \\/  |           / ____| |                     | |      \n");
    printf("| \\  / | __ _  ___| |    | | ___  __ _ _ __ ___  | | ___  \n");
    printf("| |\\/| |/ _` |/ __| |    | |/ _ \\/ _` | '_ ` _ \\ | |/ _ \\ \n");
    printf("| |  | | (_| | (__| |____| |  __/ (_| | | | | | || |  __/ \n");
    printf("|_|  |_|\\__,_|\\___|\\_____|_|\\___|\\__,_|_| |_| |_|/ |\\___| \n");
    printf("                                             |__/          \n\n");
}











int main(int argc, char *argv[]) {
print_banner();
if (argc != 3) {
        printf("Usage: sudo %s <interface> <new-mac>\n", argv[0]);
        return 1;
    }
    char *iface = argv[1];
    char *new_mac = argv[2];

    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    struct ifreq ifr;
    memset(&ifr, 0, sizeof(ifr));
    strncpy(ifr.ifr_name, iface, IFNAMSIZ - 1);

    // Bring interface down
    if (ioctl(sock, SIOCGIFFLAGS, &ifr) < 0) {
        perror("SIOCGIFFLAGS");
        return 1;
    }
    ifr.ifr_flags &= ~IFF_UP;
    if (ioctl(sock, SIOCSIFFLAGS, &ifr) < 0) {
        perror("SIOCSIFFLAGS (down)");
        return 1;
    }

    // Set MAC address
    unsigned char mac[6];
    sscanf(new_mac, "%hhx:%hhx:%hhx:%hhx:%hhx:%hhx",
           &mac[0], &mac[1], &mac[2], &mac[3], &mac[4], &mac[5]);

    memcpy(ifr.ifr_hwaddr.sa_data, mac, 6);
    ifr.ifr_hwaddr.sa_family = ARPHRD_ETHER;

    if (ioctl(sock, SIOCSIFHWADDR, &ifr) < 0) {
        perror("SIOCSIFHWADDR");
        return 1;
    }

    // Bring interface up
    if (ioctl(sock, SIOCGIFFLAGS, &ifr) < 0) {
        perror("SIOCGIFFLAGS");
        return 1;
    }
    ifr.ifr_flags |= IFF_UP;
    if (ioctl(sock, SIOCSIFFLAGS, &ifr) < 0) {
        perror("SIOCSIFFLAGS (up)");
        return 1;
    }

    printf("MAC address changed to %s on %s\n", new_mac, iface);

    close(sock);
    return 0;
}
