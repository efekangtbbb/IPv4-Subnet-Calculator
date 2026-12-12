#include <stdio.h>
#include <stdint.h>

// 4 okteti 32-bitlik tek bir tam sayiya cevirir
uint32_t ip_to_u32(int a, int b, int c, int d) {
    return ((uint32_t)a << 24) | ((uint32_t)b << 16) | ((uint32_t)c << 8) | (uint32_t)d;
}

// 32-bitlik tam sayiyi ekrana IP formatinda yazar
void print_ip(uint32_t ip) {
    printf("%u.%u.%u.%u",
           (ip >> 24) & 0xFF,
           (ip >> 16) & 0xFF,
           (ip >> 8)  & 0xFF,
           ip & 0xFF);
}

int main(void) {
    int a, b, c, d, cidr;

    printf("IPv4 adresi girin (ornek 192.168.1.50): ");
    if (scanf("%d.%d.%d.%d", &a, &b, &c, &d) != 4) {
        printf("Hatali IP formati!\n");
        return 1;
    }

    if (a < 0 || a > 255 || b < 0 || b > 255 || c < 0 || c > 255 || d < 0 || d > 255) {
        printf("Oktet degerleri 0-255 araliginda olmalidir!\n");
        return 1;
    }

    printf("CIDR degerini girin (0-32 arasi, ornek 24): ");
    if (scanf("%d", &cidr) != 1 || cidr < 0 || cidr > 32) {
        printf("Hatali CIDR degeri!\n");
        return 1;
    }

    uint32_t ip = ip_to_u32(a, b, c, d);

    // Maske olusturma: cidr 0 ise maske 0, degilse soldan cidr kadar 1
    uint32_t mask = (cidr == 0) ? 0x00000000U : (0xFFFFFFFFU << (32 - cidr));
    uint32_t network = ip & mask;
    uint32_t broadcast = network | (~mask);

    uint32_t total_ips = (cidr == 32) ? 1U : (1U << (32 - cidr));
    uint32_t usable_hosts = 0;

    if (cidr < 31) {
        usable_hosts = total_ips - 2;
    } else if (cidr == 31) {
        // RFC 3021 nokta-nokta baglantilarinda 2 kullanilabilir adres vardir
        usable_hosts = 2;
    } else {
        // /32 tekil host maskesidir
        usable_hosts = 1;
    }

    printf("\n--- Alt Ag Analizi ---\n");
    printf("IP Adresi      : "); print_ip(ip);        printf("/%d\n", cidr);
    printf("Alt Ag Maskesi : "); print_ip(mask);      printf("\n");
    printf("Ag Adresi      : "); print_ip(network);   printf("\n");
    printf("Broadcast      : "); print_ip(broadcast); printf("\n");
    printf("Toplam IP      : %u\n", total_ips);
    printf("Kullanilabilir : %u\n", usable_hosts);

    return 0;
}
