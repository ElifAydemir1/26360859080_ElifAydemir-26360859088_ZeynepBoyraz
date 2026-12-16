#include <stdio.h>
#include <stdlib.h>

#define N 8           
#define C_SU 4186.0    

const char *malzemeler[N] = {
    "Aluminyum", "Bakir", "Demir", "Gumus",
    "Altin", "Kursun", "Titanyum", "Cam"
};

const double c[N] = { 900, 385, 450, 235, 129, 128, 523, 840 };
const double rho[N] = { 2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500 };
const double alfa[N] = { 23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6 };
const double k[N] = { 237, 401, 80, 429, 318, 35, 22, 1.0 };

double pozitif(double x)
{
    return (x < 0) ? -x : x;
}

double *yerAyir(void)
{
    double *s = (double *) malloc(N * sizeof(double));
    if (s == NULL) {
        printf("\nHATA: Bellek ayrilamadi!\n");
    }
    return s;
}

void enBuyukEnKucuk(const double *sonuc, int n, int *maxI, int *minI)
{
    int i;
    *maxI = 0;
    *minI = 0;

    for (i = 1; i < n; i++) {
        if (*(sonuc + i) > *(sonuc + *maxI)) *maxI = i;
        if (*(sonuc + i) < *(sonuc + *minI)) *minI = i;
    }
}
void satir(const char *etiket, int i, double deger, const char *birim)
{
    printf("%-10s : %s = %.2f %s\n", *(malzemeler + i), etiket, deger, birim);
}
void baslik(int no, const char *ad, const char *muhendis, int sicil)
{
    printf("\n             DENEY TUTANAGI             \n");
    printf("Muhendis : %s\n", muhendis);
    printf("Sicil No : %d\n", sicil);
    printf("Deney %d : %s\n", no, ad);
}
void ozet(const double *sonuc, const char *etiket, const char *birim)
{
    int maxI, minI;
    enBuyukEnKucuk(sonuc, N, &maxI, &minI);

    printf("En yuksek : %s (%.2f %s)\n", *(malzemeler + maxI), *(sonuc + maxI), birim);
    printf("En dusuk  : %s (%.2f %s)\n", *(malzemeler + minI), *(sonuc + minI), birim);
    (void) etiket;
}

 //DENEYLER

// DENEY 1
void deney1(double m, double dT, const char *muhendis, int sicil)
{
    double *sonuc = yerAyir();
    int i;

    if (sonuc == NULL) return;

    baslik(1, "Isi Miktari", muhendis, sicil);

    for (i = 0; i < N; i++) {
        *(sonuc + i) = m * (*(c + i)) * dT;
        satir("Q", i, *(sonuc + i), "J");
    }
    ozet(sonuc, "Q", "J");

    if (dT < 0) {
        printf("Yorum: dT negatif, cisim isi verdi.\n");
    } else if (dT > 0) {
        printf("Yorum: dT pozitif, cisim isi aldi.\n");
    } else {
        printf("Yorum: isi alisverisi olmadi.\n");
    }
    free(sonuc);
}

// DENEY 2
void deney2(double Q, double m, const char *muhendis, int sicil)
{
    double *sonuc = yerAyir();
    int i;

    if (sonuc == NULL) return;
    baslik(2, "Sicaklik Degisimi", muhendis, sicil);

    for (i = 0; i < N; i++) {
        *(sonuc + i) = Q / (m * (*(c + i)));
        satir("dT", i, *(sonuc + i), "C");
    }
    ozet(sonuc, "dT", "C");
    printf("Yorum: ozgul isisi kucuk olan ayni isida daha cok isinir.\n");
    free(sonuc);
}

// DENEY 3
void deney3(double V, const char *muhendis, int sicil)
{
    double *sonuc = yerAyir();
    int i;

    if (sonuc == NULL) return;
    baslik(3, "Kutle Olcum", muhendis, sicil);

    for (i = 0; i < N; i++) {
        *(sonuc + i) = (*(rho + i)) * V;
        satir("m", i, *(sonuc + i), "kg");
    }
    ozet(sonuc, "m", "kg");
    printf("Yorum: ayni hacimde en agir malzeme en buyuk ozkutlelidir.\n");
    free(sonuc);
}

// DENEY 4
void deney4(double V, const char *muhendis, int sicil)
{
    double *sonuc = yerAyir();
    double kutle;
    int i;

    if (sonuc == NULL) return;
    baslik(4, "Isi Sigasi", muhendis, sicil);

    for (i = 0; i < N; i++) {
        kutle = (*(rho + i)) * V;
        *(sonuc + i) = kutle * (*(c + i));
        satir("C", i, *(sonuc + i), "J/K");
    }
    ozet(sonuc, "C", "J/K");
    printf("Yorum: isi sigasi buyuk olan cismi isitmak zordur.\n");
    free(sonuc);
}

// DENEY 5
void deney5(double L0, double dT, const char *muhendis, int sicil)
{
    double *sonuc = yerAyir();
    double dL;
    int i;

    if (sonuc == NULL) return;

    baslik(5, "Boyca Uzama", muhendis, sicil);

    for (i = 0; i < N; i++) {
        dL = L0 * (*(alfa + i)) * dT;
        *(sonuc + i) = dL * 1000.0;

        printf("%-10s : dL = %.2f mm, L = %.6f m\n",
               *(malzemeler + i), *(sonuc + i), L0 + dL);
    }
    ozet(sonuc, "dL", "mm");
    printf("Yorum: uzama katsayisi buyuk olan malzeme daha cok uzar.\n");
    free(sonuc);
}

// DENEY 6
void deney6(double V0, double dT, const char *muhendis, int sicil)
{
    double *sonuc = yerAyir();
    int i;

    if (sonuc == NULL) return;

    baslik(6, "Hacimce Genlesme", muhendis, sicil);
    for (i = 0; i < N; i++) {
        *(sonuc + i) = V0 * (3.0 * (*(alfa + i))) * dT * 1000000.0;   /* cm3 */
        satir("dV", i, *(sonuc + i), "cm3");
    }
    ozet(sonuc, "dV", "cm3");
    printf("Yorum: hacimce genlesme katsayisi yaklasik 3*alfa alinir.\n");
    free(sonuc);
}

// DENEY 7
void deney7(double A, double d, double T1, double T2, const char *muhendis, int sicil)
{
    double *sonuc = yerAyir();
    int i;

    if (sonuc == NULL) return;
    baslik(7, "Isi Iletimi", muhendis, sicil);

    for (i = 0; i < N; i++) {
        *(sonuc + i) = (*(k + i)) * A * (T1 - T2) / d;
        satir("P", i, *(sonuc + i), "W");
    }
    ozet(sonuc, "P", "W");
    printf("Yorum: isi iletkenligi buyuk levhadan daha cok isi gecer.\n");
    free(sonuc);
}

// DENEY 8
void deney8(double m, double dT, double P, const char *muhendis, int sicil)
{
    double *sonuc = yerAyir();
    int i, dk;

    if (sonuc == NULL) return;
    baslik(8, "Isitici Suresi", muhendis, sicil);

    for (i = 0; i < N; i++) {
        *(sonuc + i) = m * (*(c + i)) * dT / P;     
        dk = (int) (*(sonuc + i) / 60);

        printf("%-10s : t = %.2f s  (%d dk %d sn)\n",
               *(malzemeler + i), *(sonuc + i), dk, (int) (*(sonuc + i) - dk * 60));
    }

    ozet(sonuc, "t", "s");
    printf("Yorum: ozgul isisi buyuk olan malzeme daha gec isinir.\n");
    free(sonuc);
}

// DENEY 9
void deney9(double m1, double T1, double m2, double T2, const char *muhendis, int sicil)
{
    double *sonuc = yerAyir();
    double pay, payda;
    int i;

    if (sonuc == NULL) return;
    baslik(9, "Isil Denge", muhendis, sicil);

    for (i = 0; i < N; i++) {
        pay   = m1 * (*(c + i)) * T1 + m2 * C_SU * T2;
        payda = m1 * (*(c + i)) + m2 * C_SU;
        *(sonuc + i) = pay / payda;
        satir("Tson", i, *(sonuc + i), "C");
    }

    ozet(sonuc, "Tson", "C");

    if (T1 > T2) {
        printf("Yorum: malzeme isi verdi, su isi aldi.\n");
    } else if (T1 < T2) {
        printf("Yorum: su isi verdi, malzeme isi aldi.\n");
    } else {
        printf("Yorum: isi alisverisi olmadi.\n");
    }

    free(sonuc);
}

// MENU

void menu(void)
{
    printf("\n              DENEY MENUSU              \n");
    printf("1. Isi Miktari Deneyi\n");
    printf("2. Sicaklik Degisimi Deneyi\n");
    printf("3. Kutle Olcum Deneyi\n");
    printf("4. Isi Sigasi Deneyi\n");
    printf("5. Boyca Uzama Deneyi\n");
    printf("6. Hacimce Genlesme Deneyi\n");
    printf("7. Isi Iletimi Deneyi\n");
    printf("8. Isitici Suresi Deneyi\n");
    printf("9. Isil Denge (Kalorimetre) Deneyi\n");
    printf("0. Cikis\n");
}

int secimAl(void)
{
    int s;

    printf("\nSeciminiz: ");
    while (scanf("%d", &s) != 1 || s < 0 || s > 9) {
        while (getchar() != '\n') {
        }
        printf("Gecersiz secim! 0-9 arasinda bir sayi girin: ");
    }
    return s;
}

int main(void)
{
    char muhendis[50];
    int sicil, secim, sayac = 0;
    double a, b, x, y;

    printf("Muhendis ad soyad : ");
    scanf(" %[^\n]", muhendis);
    printf("Laboratuvar sicil no: ");
    scanf("%d", &sicil);

    do {
        menu();
        secim = secimAl();

        if (secim == 0) break;

        switch (secim) {
        case 1:
            printf("Kutle m (kg): ");              scanf("%lf", &a);
            a = pozitif(a);
            printf("Sicaklik degisimi dT (C): ");  scanf("%lf", &b);
            deney1(a, b, muhendis, sicil);
            break;

        case 2:
            printf("Verilen isi Q (J): ");         scanf("%lf", &a);
            printf("Kutle m (kg): ");              scanf("%lf", &b);
            b = pozitif(b);
            while (b == 0) {
                printf("Kutle 0 olamaz! m (kg): ");
                scanf("%lf", &b);
                b = pozitif(b);
            }
            deney2(a, b, muhendis, sicil);
            break;

        case 3:
            printf("Hacim V (m3): ");              scanf("%lf", &a);
            a = pozitif(a);
            deney3(a, muhendis, sicil);
            break;

        case 4:
            printf("Hacim V (m3): ");              scanf("%lf", &a);
            a = pozitif(a);
            deney4(a, muhendis, sicil);
            break;

        case 5:
            printf("Ilk boy L0 (m): ");            scanf("%lf", &a);
            a = pozitif(a);
            printf("Sicaklik degisimi dT (C): ");  scanf("%lf", &b);
            deney5(a, b, muhendis, sicil);
            break;

        case 6:
            printf("Ilk hacim V0 (m3): ");         scanf("%lf", &a);
            a = pozitif(a);
            printf("Sicaklik degisimi dT (C): ");  scanf("%lf", &b);
            deney6(a, b, muhendis, sicil);
            break;

        case 7:
            printf("Alan A (m2): ");               scanf("%lf", &a);
            a = pozitif(a);
            printf("Kalinlik d (m): ");            scanf("%lf", &b);
            b = pozitif(b);
            while (b == 0) {
                printf("Kalinlik 0 olamaz! d (m): ");
                scanf("%lf", &b);
                b = pozitif(b);
            }
            printf("Sicak taraf T1 (C): ");        scanf("%lf", &x);
            printf("Soguk taraf T2 (C): ");        scanf("%lf", &y);
            deney7(a, b, x, y, muhendis, sicil);
            break;

        case 8:
            printf("Kutle m (kg): ");              scanf("%lf", &a);
            a = pozitif(a);
            printf("Sicaklik artisi dT (C): ");    scanf("%lf", &b);
            b = pozitif(b);                        /* isitici sogutamaz */
            printf("Isitici gucu P (W): ");        scanf("%lf", &x);
            x = pozitif(x);
            while (x == 0) {
                printf("Guc 0 olamaz! P (W): ");
                scanf("%lf", &x);
                x = pozitif(x);
            }
            deney8(a, b, x, muhendis, sicil);
            break;

        case 9:
            printf("Malzeme kutlesi m1 (kg): ");   scanf("%lf", &a);
            a = pozitif(a);
            printf("Malzeme sicakligi T1 (C): ");  scanf("%lf", &b);
            printf("Su kutlesi m2 (kg): ");        scanf("%lf", &x);
            x = pozitif(x);
            printf("Su sicakligi T2 (C): ");       scanf("%lf", &y);
            while (a == 0 && x == 0) {
                printf("m1 ve m2 birlikte 0 olamaz! Yeniden girin.\n");
                printf("m1 (kg): "); scanf("%lf", &a); a = pozitif(a);
                printf("m2 (kg): "); scanf("%lf", &x); x = pozitif(x);
            }
            deney9(a, b, x, y, muhendis, sicil);
            break;

        default:
            break;
        }

        sayac++;

    } while (1);

    printf("\nOturum ozeti: %s (sicil %d)\n", muhendis, sicil);
    printf("Bu oturumda %d deney yapildi.\n", sayac);
    printf("Program kapatiliyor. Iyi gunler!\n");

    return 0;
}
