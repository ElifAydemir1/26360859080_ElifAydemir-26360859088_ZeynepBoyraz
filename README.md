# 26360859080_ElifAydemir-26360859088_ZeynepBoyraz
# Isı ve Malzeme Laboratuvarı Simülasyonu

Algoritmalar ve Programlama dersi proje ödevi.

Konsol tabanlı bir C programı. Bir malzeme mühendisinin laboratuvarda sekiz farklı
malzeme üzerinde yaptığı dokuz ısıl deneyi taklit ediyor. Grafik arayüz veya görsel
kütüphane kullanılmadı, tüm etkileşim konsol üzerinden.

## Grup Üyeleri

| Ad Soyad | Öğrenci No |
|----------|------------|
| Elif Aydemir | 26360859080 |
| Zeynep Boyraz | 26360859088 |

## Nasıl Derlenir ve Çalıştırılır

Bilgisayarda `gcc` kurulu olmalı (macOS'ta `xcode-select --install` ile gelir).

```bash
# 1. Derle
gcc -Wall -o proje proje.c

# 2. Çalıştır
./proje
```

Windows'ta:

```bash
gcc -Wall -o proje.exe proje.c
proje.exe
```

### Giriş kuralları

- Ondalık ayırıcı **nokta** olmalı: `0.002` yazın, `0,002` yazmayın.
- Sıcaklıklar santigrat derece (°C), uzunluk/alan/hacim metre tabanlı (m, m², m³).
- Menüde `0` yazınca program oturum özetini yazdırıp kapanır.

## Kullanım

Program açılınca önce mühendisin adı ve laboratuvar sicil numarası istenir:

```
Muhendis ad soyad : Ornek Muhendis
Laboratuvar sicil no: 1234
```

Sonra dokuz deneyin listelendiği menü çıkar:

```
=========== DENEY MENUSU ===========
1. Isi Miktari Deneyi
2. Sicaklik Degisimi Deneyi
3. Kutle Olcum Deneyi
4. Isi Sigasi Deneyi
5. Boyca Uzama Deneyi
6. Hacimce Genlesme Deneyi
7. Isi Iletimi Deneyi
8. Isitici Suresi Deneyi
9. Isil Denge (Kalorimetre) Deneyi
0. Cikis
====================================
```

Deney seçilip değerler girildikten sonra sekiz malzemenin sonucu bir "deney tutanağı"
başlığı altında alt alta yazdırılır. Her deneyin sonunda en yüksek ve en düşük sonucu
veren malzeme ayrıca belirtilir.

### Örnek çıktı (Deney 1)

```
========== DENEY TUTANAGI ==========
Muhendis : Ornek Muhendis
Sicil No : 1234
Deney 1 : Isi Miktari
------------------------------------
Aluminyum  : Q = 27000.00 J
Bakir      : Q = 11550.00 J
Demir      : Q = 13500.00 J
Gumus      : Q = 7050.00 J
Altin      : Q = 3870.00 J
Kursun     : Q = 3840.00 J
Titanyum   : Q = 15690.00 J
Cam        : Q = 25200.00 J
------------------------------------
En yuksek : Aluminyum (27000.00 J)
En dusuk  : Kursun (3840.00 J)
Yorum: dT pozitif, cisim isi aldi.
```

## Malzemeler

Sekiz malzeme, aşağıdaki sırayla paralel dizilerde tutuluyor
(0. indis Alüminyum, 7. indis Cam).

| İndis | Malzeme | c (J/kg·K) | ρ (kg/m³) | α (1/K) | k (W/m·K) |
|-------|---------|-----------|-----------|---------|-----------|
| 0 | Alüminyum | 900 | 2700 | 23 × 10⁻⁶ | 237 |
| 1 | Bakır | 385 | 8960 | 17 × 10⁻⁶ | 401 |
| 2 | Demir | 450 | 7870 | 12 × 10⁻⁶ | 80 |
| 3 | Gümüş | 235 | 10490 | 19 × 10⁻⁶ | 429 |
| 4 | Altın | 129 | 19300 | 14 × 10⁻⁶ | 318 |
| 5 | Kurşun | 128 | 11340 | 29 × 10⁻⁶ | 35 |
| 6 | Titanyum | 523 | 4510 | 8,6 × 10⁻⁶ | 22 |
| 7 | Cam | 840 | 2500 | 9 × 10⁻⁶ | 1,0 |

Suyun özgül ısısı `C_SU = 4186.0 J/kg·K` olarak sabit tanımlı.

## Deneyler ve Formüller

| # | Deney | Formül | Çıktı birimi | Özel kural |
|---|-------|--------|--------------|------------|
| 1 | Isı Miktarı | Q = m·c·ΔT | J | ΔT < 0 ise "cisim ısı verdi" |
| 2 | Sıcaklık Değişimi | ΔT = Q / (m·c) | °C | m = 0 ise yeniden iste |
| 3 | Kütle Ölçüm | m = ρ·V | kg | — |
| 4 | Isı Sığası | C = ρ·V·c | J/K | Önce kütle bulunur |
| 5 | Boyca Uzama | ΔL = L₀·α·ΔT | ΔL: mm, L: m | Diziye ΔL (mm), L 6 basamak |
| 6 | Hacimce Genleşme | ΔV = V₀·(3α)·ΔT | cm³ | Katsayı 3α |
| 7 | Isı İletimi | P = k·A·(T₁−T₂)/d | W | d = 0 ise yeniden iste |
| 8 | Isıtıcı Süresi | t = m·c·ΔT/P | s (ve dk:sn) | P = 0 veya ΔT < 0 ise yeniden iste |
| 9 | Isıl Denge | T_son = (m₁·c·T₁ + m₂·c_su·T₂)/(m₁·c + m₂·c_su) | °C | m₁ = m₂ = 0 ise yeniden iste |

## Programın Yapısı

Kod dört katmandan oluşuyor:

1. **Malzeme verileri** — dört `double` dizi ve bir `const char *` dizi, paralel.
2. **Ortak yardımcı fonksiyonlar** — `pozitif()`, `yerAyir()`, `enBuyukEnKucuk()`,
   `satir()`, `baslik()`, `ozet()`.
3. **Deney fonksiyonları** — `deney1()` … `deney9()`, her deney ayrı fonksiyonda.
4. **Ana program** — `main()`, `menu()`, `secimAl()`.

Her deney fonksiyonu aynı altı adımı izliyor: yer ayır → NULL kontrolü → başlık →
sekiz malzeme için hesapla ve yazdır → en büyük/en küçük → `free`.

### Fonksiyonlar

| Fonksiyon | Görevi |
|-----------|--------|
| `main` | Girişleri alır, menü döngüsünü yönetir, deneyleri çağırır |
| `menu` | Deney menüsünü yazdırır |
| `secimAl` | 0–9 arası geçerli seçim alana kadar sorar |
| `pozitif` | Negatif değeri ternary operatörle pozitife çevirir |
| `yerAyir` | `malloc` ile 8 elemanlı dizi ayırır, NULL kontrolü yapar |
| `enBuyukEnKucuk` | En büyük ve en küçük değerin indisini bulur |
| `satir` | Tek satır sonuç yazdırır |
| `baslik` | Deney tutanağı başlığını yazar |
| `ozet` | En yüksek ve en düşük satırlarını yazar |
| `deney1` … `deney9` | İlgili deneyin hesabını yapar |

## Ödev Kurallarına Uyum

- **Paralel diziler, `struct` yok** — malzeme bilgileri aynı indisli dört ayrı dizide.
- **Pointer aritmetiği** — dizi elemanlarına erişim yalnızca `*(dizi + i)` biçiminde.
  `dizi[i]` biçimindeki köşeli parantezli erişim hiç kullanılmadı; köşeli parantez
  yalnızca dizi tanımlarında var.
- **Dinamik bellek** — her deneyde `malloc` ile 8 elemanlı sonuç dizisi ayrılıyor,
  NULL kontrolü yapılıyor, sonuçlar önce diziye yazılıyor, yazdırma bittikten sonra
  `free` ile serbest bırakılıyor.
- **Tek ortak fonksiyon** — en büyük/en küçük değer
  `enBuyukEnKucuk(const double *sonuc, int n, int *maxI, int *minI)` ile bulunuyor.
- **İşaretli karşılaştırma** — negatif sonuçlar doğru sıralanıyor (−1280 > −9000).
  Eşitlikte indisi küçük olan malzeme yazılıyor.
- **Negatif değerler** — kütle, uzunluk, alan, hacim, kalınlık ve güç değerleri
  `return (x < 0) ? -x : x;` ile düzeltiliyor. Bu iş için `if` veya `abs`/`fabs`
  kullanılmadı.
- **Sıfıra bölme koruması** — Deney 2'de m = 0, Deney 7'de d = 0, Deney 8'de P = 0,
  Deney 9'da m₁ = m₂ = 0 durumlarında program çökmüyor, uyarı verip değeri yeniden
  istiyor.
- **Menü kontrolü** — 0–9 dışı ve sayı olmayan girişler yakalanıyor:
  `while (scanf("%d", &s) != 1 || s < 0 || s > 9)`.
- **Çıktı biçimi** — sonuçlar birimleriyle ve 2 ondalık basamakla; Deney 5'te L 6
  basamakla; küçük değerler alt birime çevriliyor (ΔL → mm, ΔV → cm³).

## Hata Mesajları

| Durum | Mesaj |
|-------|-------|
| Menüde 0–9 dışı seçim | `Gecersiz secim! 0-9 arasinda bir sayi girin:` |
| Deney 2'de m = 0 | `Kutle 0 olamaz! m (kg):` |
| Deney 7'de d = 0 | `Kalinlik 0 olamaz! d (m):` |
| Deney 8'de P = 0 | `Guc 0 olamaz! P (W):` |
| Deney 9'da m₁ = m₂ = 0 | `m1 ve m2 birlikte 0 olamaz! Yeniden girin.` |
| Bellek ayrılamazsa | `HATA: Bellek ayrilamadi!` |

## Dosyalar

```
proje.c        Programın kaynak kodu
README.md      Bu dosya
```

## Notlar

- Programdaki tüm metinler ASCII karakterlerle yazıldı (Aluminyum, sicaklik gibi).
  Böylece farklı terminallerde Türkçe karakter bozulması olmuyor.
- Malzeme katsayıları sıcaklıktan bağımsız kabul edildi; ödevde verilen oda sıcaklığı
  yaklaşık değerleri kullanıldı.
- Kalorimetre deneyinde kabın ısı alışverişi ve hal değişimi ödevde istendiği gibi
  ihmal edildi.

## Kaynaklar

- The Engineering ToolBox. *Thermal Conductivity of Metals and Alloys*.
  https://www.engineeringtoolbox.com/thermal-conductivity-metals-d_858.html
- The Engineering ToolBox. *Specific Heat of some common Substances*.
  https://www.engineeringtoolbox.com/specific-heat-capacity-d_391.html
- OpenStax. *College Physics 2e*.
  https://openstax.org/books/college-physics-2e
