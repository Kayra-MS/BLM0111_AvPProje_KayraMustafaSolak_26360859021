# Isıl Deneyler Laboratuvarı Simülasyonu

## Proje Hakkında

Bu proje, Bursa Teknik Üniversitesi Bilgisayar Mühendisliği bölümü Algoritmalar ve Programlama dersi kapsamında hazırlanmıştır.

C programlama dili kullanılarak bir malzeme mühendisinin sekiz farklı malzeme üzerinde gerçekleştirdiği ısıl deneyleri simüle eden konsol tabanlı bir program geliştirilmiştir.

Program, kullanıcıdan mühendis bilgilerini alır ve seçilen deneyin hesaplamalarını sekiz malzemenin tamamı için gerçekleştirir.

## Kullanılan Teknolojiler

- C Programlama Dili
- Standart C kütüphaneleri
- Dinamik bellek yönetimi
- Pointer aritmetiği

## Kullanılan Malzemeler

1. Alüminyum
2. Bakır
3. Demir
4. Gümüş
5. Altın
6. Kurşun
7. Titanyum
8. Cam

## Programda Bulunan Deneyler

1. Isı Miktarı Deneyi
2. Sıcaklık Değişimi Deneyi
3. Kütle Ölçüm Deneyi
4. Isı Sığası Deneyi
5. Boyca Uzama Deneyi
6. Hacimce Genleşme Deneyi
7. Isı İletimi Deneyi
8. Isıtıcı Süresi Deneyi
9. Isıl Denge (Kalorimetre) Deneyi

## Programın Özellikleri

- Kullanıcıdan mühendis adı ve laboratuvar sicil numarası alınır.
- Dokuz farklı deney seçeneği sunulur.
- Hesaplamalar sekiz malzeme için ayrı ayrı yapılır.
- Sonuçlar birimleriyle birlikte ekrana yazdırılır.
- En yüksek ve en düşük sonuç veren malzemeler belirlenir.
- Hatalı ve geçersiz girişler kontrol edilir.
- Pointer aritmetiği kullanılır.
- Dinamik bellek yönetimi için `malloc` ve `free` kullanılır.
- Ternary operatörü ile negatif değerlerin kontrolü yapılır.
- Kullanıcı istediği zaman menüye dönebilir ve 0 ile programı sonlandırabilir.

## Kullanılan C Konuları

- Değişkenler ve sabitler
- Diziler
- Fonksiyonlar
- Pointerlar
- Koşullu ifadeler
- Döngüler
- Switch-case
- Ternary operatörü
- Dinamik bellek yönetimi

## Programın Çalıştırılması

Kaynak kod dosyası `main.c` olarak kaydedilmiştir.

GCC kullanılarak derlemek için:

```bash
gcc main.c -o avp_proje
```

Programı çalıştırmak için:

```bash
./avp_proje
```

Windows ortamında oluşturulan `avp_proje.exe` dosyası çalıştırılabilir.

## Geliştirici

- Ad Soyad: Kayra Mustafa Solak
- Öğrenci Numarası: 26360859021
- Üniversite: Bursa Teknik Üniversitesi
- Bölüm: Bilgisayar Mühendisliği
- Ders: Algoritmalar ve Programlama

## Açıklama

Bu proje eğitim amacıyla hazırlanmış bir ısıl deney simülasyonudur. Hesaplamalarda proje dokümanında belirtilen malzeme verileri ve fiziksel formüller kullanılmıştır.
