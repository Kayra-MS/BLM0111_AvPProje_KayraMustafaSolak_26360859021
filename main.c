/* Algoritmalar ve Programlama - Proje Odevi
   Isil Deneyler Laboratuvari Simulasyonu
   Kayra Mustafa Solak - 26360859021 */

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 8          /* malzeme sayisi */
#define C_SU 4186.0  /* suyun ozgul isisi (J/kg.K) */

/* Yazi okur (ad, sicil no). Sondaki Enter'i siler. */
void metinOku(const char *mesaj, char *hedef, int boyut)
{
    printf("%s", mesaj);
    if (fgets(hedef, boyut, stdin) == NULL)
        exit(0);
    *(hedef + strcspn(hedef, "\n")) = '\0';
}

/* Sayi okur. Sayi girilmezse tekrar sorar. */
double oku(const char *mesaj)
{
    char satir[100];
    char fazla;
    double x;

    while (1) {
        printf("%s", mesaj);
        if (fgets(satir, 100, stdin) == NULL)
            exit(0);
        if (sscanf(satir, "%lf %c", &x, &fazla) == 1)
            return x;
        printf("Gecersiz giris! Bir sayi girin (ondalik icin nokta kullanin).\n");
    }
}

/* Negatif sayiyi pozitif yapar (ternary operator) */
double mutlak(double x)
{
    return (x < 0) ? -x : x;
}

/* Mutlak degerini alir, 0 girilirse tekrar sorar (sifira bolme olmasin diye) */
double sifirdanFarkli(const char *mesaj)
{
    double x;

    do {
        x = mutlak(oku(mesaj));
        if (x == 0)
            printf("Bu deger 0 olamaz, tekrar girin!\n");
    } while (x == 0);
    return x;
}

/* 0-9 arasi menu secimi okur, baska bir sey girilirse tekrar sorar */
int menuSecimi(void)
{
    double x;

    while (1) {
        x = oku("Seciminiz (0-9): ");
        if (x >= 0 && x <= 9 && x == (int)x)
            return (int)x;
        printf("Gecersiz secim! 0 ile 9 arasinda bir sayi girin.\n");
    }
}

void menuYaz(void)
{
    printf("\n========== DENEY MENUSU ==========\n");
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
    printf("==================================\n");
}

void baslik(const char *ad, const char *sicil)
{
    printf("\n========== DENEY TUTANAGI ==========\n");
    printf("Muhendis : %s\n", ad);
    printf("Sicil No : %s\n", sicil);
}

/* En buyuk ve en kucuk sonucun indisini bulur.
   Esitlikte kucuk indis kalir (sadece > ve < kullanildigi icin). */
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis)
{
    int i;

    *maxIndis = 0;
    *minIndis = 0;
    for (i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis))
            *maxIndis = i;
        if (*(sonuclar + i) < *(sonuclar + *minIndis))
            *minIndis = i;
    }
}

/* En yuksek ve en dusuk malzemeyi ekrana yazar */
void enYuksekEnDusuk(const char **adlar, const double *sonuc, const char *birim)
{
    int enB, enK;

    enBuyukEnKucuk(sonuc, N, &enB, &enK);
    printf("En yuksek : %s (%.2f %s)\n", *(adlar + enB), *(sonuc + enB), birim);
    printf("En dusuk  : %s (%.2f %s)\n", *(adlar + enK), *(sonuc + enK), birim);
}

/* Her deney ayni adimlari izler: malloc, hesapla, yazdir, en yuksek/en dusuk, yorum, free */

/* Deney 1: Q = m.c.dT */
void deney1(const char **adlar, const double *c, const double *m, const double *dT)
{
    int i;
    double *sonuc = (double *)malloc(N * sizeof(double));

    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    for (i = 0; i < N; i++)
        *(sonuc + i) = (*m) * (*(c + i)) * (*dT);

    printf("Deney 1 : Isi Miktari (m = %g kg, dT = %g C)\n", *m, *dT);
    printf("------------------------------------\n");
    for (i = 0; i < N; i++)
        printf("%-10s : Q = %.2f J\n", *(adlar + i), *(sonuc + i));
    printf("------------------------------------\n");
    enYuksekEnDusuk(adlar, sonuc, "J");

    if (*dT < 0)
        printf("Yorum: dT negatif oldugu icin Q negatif, cisim isi verdi.\n");
    else if (*dT > 0)
        printf("Yorum: Q pozitif, cisim isi aldi. Ozgul isisi buyuk olan daha cok isi alir.\n");
    else
        printf("Yorum: dT = 0, isi alisverisi olmadi.\n");

    free(sonuc);
}

/* Deney 2: dT = Q / (m.c) */
void deney2(const char **adlar, const double *c, const double *Q, const double *m)
{
    int i;
    double *sonuc = (double *)malloc(N * sizeof(double));

    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    for (i = 0; i < N; i++)
        *(sonuc + i) = (*Q) / ((*m) * (*(c + i)));

    printf("Deney 2 : Sicaklik Degisimi (Q = %g J, m = %g kg)\n", *Q, *m);
    printf("------------------------------------\n");
    for (i = 0; i < N; i++)
        printf("%-10s : dT = %.2f C\n", *(adlar + i), *(sonuc + i));
    printf("------------------------------------\n");
    enYuksekEnDusuk(adlar, sonuc, "C");

    printf("Yorum: ozgul isisi kucuk olan malzeme ayni isiyla daha cok isinir.\n");
    if (*Q < 0)
        printf("       Q negatif oldugu icin cisimler soguyor, dT negatif.\n");

    free(sonuc);
}

/* Deney 3: m = rho.V */
void deney3(const char **adlar, const double *rho, const double *V)
{
    int i;
    double *sonuc = (double *)malloc(N * sizeof(double));

    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    for (i = 0; i < N; i++)
        *(sonuc + i) = (*(rho + i)) * (*V);

    printf("Deney 3 : Kutle Olcumu (V = %g m^3)\n", *V);
    printf("------------------------------------\n");
    for (i = 0; i < N; i++) {
        printf("%-10s : m = %.2f kg", *(adlar + i), *(sonuc + i));
        if (*(sonuc + i) < 1)   /* 1 kg'dan kucukse gram olarak da yaz */
            printf("  (%.2f g)", *(sonuc + i) * 1000);
        printf("\n");
    }
    printf("------------------------------------\n");
    enYuksekEnDusuk(adlar, sonuc, "kg");

    printf("Yorum: ayni hacimde kutle ozkutleyle dogru orantilidir, en yogun malzeme en agirdir.\n");

    free(sonuc);
}

/* Deney 4: C = rho.V.c */
void deney4(const char **adlar, const double *rho, const double *c, const double *V)
{
    int i;
    double kutle;
    double *sonuc = (double *)malloc(N * sizeof(double));

    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    for (i = 0; i < N; i++) {
        kutle = (*(rho + i)) * (*V);        /* once kutle */
        *(sonuc + i) = kutle * (*(c + i));  /* sonra isi sigasi */
    }

    printf("Deney 4 : Isi Sigasi (V = %g m^3)\n", *V);
    printf("------------------------------------\n");
    for (i = 0; i < N; i++)
        printf("%-10s : C = %.2f J/K\n", *(adlar + i), *(sonuc + i));
    printf("------------------------------------\n");
    enYuksekEnDusuk(adlar, sonuc, "J/K");

    printf("Yorum: isi sigasi, sicakligi 1 K arttirmak icin gereken isidir.\n");
    printf("       Ayni hacimde rho.c carpimi buyuk olan malzeme en cok isiyi ister.\n");

    free(sonuc);
}

/* Deney 5: dL = L0.alfa.dT , L = L0 + dL */
void deney5(const char **adlar, const double *alfa, const double *L0, const double *dT)
{
    int i;
    double L;
    double *sonuc = (double *)malloc(N * sizeof(double));

    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    /* dL metre cikar, 1000 ile carpip mm yapiyoruz */
    for (i = 0; i < N; i++)
        *(sonuc + i) = (*L0) * (*(alfa + i)) * (*dT) * 1000;

    printf("Deney 5 : Boyca Uzama (L0 = %g m, dT = %g C)\n", *L0, *dT);
    printf("------------------------------------\n");
    for (i = 0; i < N; i++) {
        L = (*L0) + (*(sonuc + i)) / 1000;   /* son boy (m) */
        printf("%-10s : dL = %.2f mm, L = %.6f m\n", *(adlar + i), *(sonuc + i), L);
    }
    printf("------------------------------------\n");
    enYuksekEnDusuk(adlar, sonuc, "mm");

    if (*dT > 0)
        printf("Yorum: cubuk isindi ve uzadi, alfa buyuk olan daha cok uzar.\n");
    else if (*dT < 0)
        printf("Yorum: cubuk soguyup kisaldi (dL negatif).\n");
    else
        printf("Yorum: dT = 0, boy degismedi.\n");

    free(sonuc);
}

/* Deney 6: dV = V0.(3.alfa).dT */
void deney6(const char **adlar, const double *alfa, const double *V0, const double *dT)
{
    int i;
    double *sonuc = (double *)malloc(N * sizeof(double));

    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    /* m^3 -> cm^3 icin 1000000 ile carpiyoruz */
    for (i = 0; i < N; i++)
        *(sonuc + i) = (*V0) * (3 * (*(alfa + i))) * (*dT) * 1000000;

    printf("Deney 6 : Hacimce Genlesme (V0 = %g m^3, dT = %g C)\n", *V0, *dT);
    printf("------------------------------------\n");
    for (i = 0; i < N; i++)
        printf("%-10s : dV = %.2f cm^3\n", *(adlar + i), *(sonuc + i));
    printf("------------------------------------\n");
    enYuksekEnDusuk(adlar, sonuc, "cm^3");

    printf("Yorum: katilarda hacimce genlesme katsayisi yaklasik 3.alfa'dir.\n");
    if (*dT > 0)
        printf("       dT pozitif, hacim artti.\n");
    else if (*dT < 0)
        printf("       dT negatif, hacim azaldi.\n");
    else
        printf("       dT = 0, hacim degismedi.\n");

    free(sonuc);
}

/* Deney 7: P = k.A.(T1 - T2) / d */
void deney7(const char **adlar, const double *k, const double *A, const double *d,
            const double *T1, const double *T2)
{
    int i;
    double *sonuc = (double *)malloc(N * sizeof(double));

    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    for (i = 0; i < N; i++)
        *(sonuc + i) = (*(k + i)) * (*A) * ((*T1) - (*T2)) / (*d);

    printf("Deney 7 : Isi Iletimi (A = %g m^2, d = %g m, T1 = %g C, T2 = %g C)\n",
           *A, *d, *T1, *T2);
    printf("------------------------------------\n");
    for (i = 0; i < N; i++)
        printf("%-10s : P = %.2f W\n", *(adlar + i), *(sonuc + i));
    printf("------------------------------------\n");
    enYuksekEnDusuk(adlar, sonuc, "W");

    printf("Yorum: iyi iletken (k buyuk) malzeme daha cok isi gecirir, kalinlik artinca P azalir.\n");
    if (*T1 > *T2)
        printf("       T1 > T2 oldugu icin isi sicak taraftan soguk tarafa akar.\n");
    else if (*T1 < *T2)
        printf("       T1 < T2 oldugu icin P negatif, isi ters yonde akar.\n");
    else
        printf("       T1 = T2, sicaklik farki yok, isi gecmez.\n");

    free(sonuc);
}

/* Deney 8: t = m.c.dT / P */
void deney8(const char **adlar, const double *c, const double *m, const double *dT, const double *P)
{
    int i;
    int toplam;
    double *sonuc = (double *)malloc(N * sizeof(double));

    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    for (i = 0; i < N; i++)
        *(sonuc + i) = (*m) * (*(c + i)) * (*dT) / (*P);

    printf("Deney 8 : Isitici Suresi (m = %g kg, dT = %g C, P = %g W)\n", *m, *dT, *P);
    printf("------------------------------------\n");
    for (i = 0; i < N; i++) {
        printf("%-10s : t = %.2f s", *(adlar + i), *(sonuc + i));
        if (*(sonuc + i) < 2000000000) {          /* int tasmasin diye */
            toplam = (int)(*(sonuc + i) + 0.5);   /* en yakin saniye */
            printf("  (%d dk : %02d sn)", toplam / 60, toplam % 60);
        }
        printf("\n");
    }
    printf("------------------------------------\n");
    enYuksekEnDusuk(adlar, sonuc, "s");

    printf("Yorum: ozgul isisi buyuk olan malzeme ayni gucle daha gec isinir.\n");

    free(sonuc);
}

/* Deney 9: Tson = (m1.c.T1 + m2.c_su.T2) / (m1.c + m2.c_su) */
void deney9(const char **adlar, const double *c, const double *m1, const double *T1,
            const double *m2, const double *T2)
{
    int i;
    double s1, s2;   /* s1 = m1.c  ve  s2 = m2.c_su */
    double *sonuc = (double *)malloc(N * sizeof(double));

    if (sonuc == NULL) {
        printf("Bellek ayrilamadi!\n");
        return;
    }

    for (i = 0; i < N; i++) {
        s1 = (*m1) * (*(c + i));
        s2 = (*m2) * C_SU;
        *(sonuc + i) = (s1 * (*T1) + s2 * (*T2)) / (s1 + s2);
    }

    printf("Deney 9 : Isil Denge (m1 = %g kg, T1 = %g C, m2 = %g kg su, T2 = %g C)\n",
           *m1, *T1, *m2, *T2);
    printf("------------------------------------\n");
    for (i = 0; i < N; i++)
        printf("%-10s : T_son = %.2f C\n", *(adlar + i), *(sonuc + i));
    printf("------------------------------------\n");
    enYuksekEnDusuk(adlar, sonuc, "C");

    if (*T1 > *T2)
        printf("Yorum: malzeme isi verdi, su isi aldi.\n");
    else if (*T1 < *T2)
        printf("Yorum: su isi verdi, malzeme isi aldi.\n");
    else
        printf("Yorum: isi alisverisi olmadi.\n");
    printf("       T_son her zaman T1 ile T2 arasindadir.\n");

    free(sonuc);
}

int main(void)
{
    /* Malzeme verileri: 0 = Aluminyum ... 7 = Cam */
    const char *malzemeler[8] = {"Aluminyum", "Bakir", "Demir", "Gumus",
                                 "Altin", "Kursun", "Titanyum", "Cam"};
    const double ozgulIsi[8]   = {900, 385, 450, 235, 129, 128, 523, 840};
    const double ozkutle[8]    = {2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500};
    const double alfa[8]       = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};
    const double iletkenlik[8] = {237, 401, 80, 429, 318, 35, 22, 1.0};

    char ad[100];
    char sicil[100];
    int secim;
    int deneySayisi = 0;
    double m, dT, Q, V, V0, L0, A, d, T1, T2, P, m1, m2;

    printf("--- ISIL DENEYLER LABORATUVARI ---\n");
    metinOku("Muhendis adi soyadi: ", ad, 100);
    metinOku("Laboratuvar sicil no: ", sicil, 100);

    while (1) {
        menuYaz();
        secim = menuSecimi();
        if (secim == 0)
            break;

        switch (secim) {
        case 1:
            m = mutlak(oku("Kutle m (kg): "));
            dT = oku("Sicaklik degisimi dT (C): ");
            baslik(ad, sicil);
            deney1(malzemeler, ozgulIsi, &m, &dT);
            break;
        case 2:
            Q = oku("Verilen isi Q (J): ");
            m = sifirdanFarkli("Kutle m (kg): ");
            baslik(ad, sicil);
            deney2(malzemeler, ozgulIsi, &Q, &m);
            break;
        case 3:
            V = mutlak(oku("Numune hacmi V (m^3): "));
            baslik(ad, sicil);
            deney3(malzemeler, ozkutle, &V);
            break;
        case 4:
            V = mutlak(oku("Numune hacmi V (m^3): "));
            baslik(ad, sicil);
            deney4(malzemeler, ozkutle, ozgulIsi, &V);
            break;
        case 5:
            L0 = mutlak(oku("Cubugun ilk boyu L0 (m): "));
            dT = oku("Sicaklik degisimi dT (C): ");
            baslik(ad, sicil);
            deney5(malzemeler, alfa, &L0, &dT);
            break;
        case 6:
            V0 = mutlak(oku("Cismin ilk hacmi V0 (m^3): "));
            dT = oku("Sicaklik degisimi dT (C): ");
            baslik(ad, sicil);
            deney6(malzemeler, alfa, &V0, &dT);
            break;
        case 7:
            A = mutlak(oku("Levha alani A (m^2): "));
            d = sifirdanFarkli("Levha kalinligi d (m): ");
            T1 = oku("Sicak taraf sicakligi T1 (C): ");
            T2 = oku("Soguk taraf sicakligi T2 (C): ");
            baslik(ad, sicil);
            deney7(malzemeler, iletkenlik, &A, &d, &T1, &T2);
            break;
        case 8:
            m = mutlak(oku("Kutle m (kg): "));
            do {
                dT = oku("Istenen sicaklik artisi dT (C): ");
                if (dT < 0)
                    printf("Isitici sogutamaz, dT negatif olamaz!\n");
            } while (dT < 0);
            P = sifirdanFarkli("Isitici gucu P (W): ");
            baslik(ad, sicil);
            deney8(malzemeler, ozgulIsi, &m, &dT, &P);
            break;
        case 9:
            do {
                m1 = mutlak(oku("Malzeme kutlesi m1 (kg): "));
                m2 = mutlak(oku("Su kutlesi m2 (kg): "));
                if (m1 == 0 && m2 == 0)
                    printf("m1 ve m2 ayni anda 0 olamaz, ikisini de tekrar girin!\n");
            } while (m1 == 0 && m2 == 0);
            T1 = oku("Malzeme sicakligi T1 (C): ");
            T2 = oku("Su sicakligi T2 (C): ");
            baslik(ad, sicil);
            deney9(malzemeler, ozgulIsi, &m1, &T1, &m2, &T2);
            break;
        }
        deneySayisi++;
    }

    printf("\n--- OTURUM OZETI ---\n");
    printf("Muhendis : %s (Sicil No: %s)\n", ad, sicil);
    printf("Bu oturumda yapilan deney sayisi: %d\n", deneySayisi);
    return 0;
}
