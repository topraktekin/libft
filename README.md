*This project has been created as part of the 42 curriculum by totekin.*

# libft

## Description

libft, 42 müfredatının ilk projesidir. Amaç, C'nin standart kütüphanesindeki temel fonksiyonları sıfırdan yeniden yazarak nasıl çalıştıklarını öğrenmek ve sonraki projelerde kullanılacak kişisel bir kütüphane oluşturmaktır.

Proje derlendiğinde `libft.a` adında statik bir kütüphane üretir. Kütüphanede 43 fonksiyon vardır ve hepsi `libft.h` dosyasında tanımlıdır. Fonksiyonlar yalnızca `malloc`, `free` ve `write` kullanır.

Kütüphane üç bölümden oluşur.

### Part 1 – Libc fonksiyonları

Standart C kütüphanesindeki fonksiyonların aynı davranışı gösteren kopyalarıdır. Her birinin orijinali `man` sayfasında bulunur (örneğin `man strlcpy`).

#### Karakter kontrolü

Hepsi tek bir karakter alır; koşul sağlanıyorsa sıfırdan farklı bir değer, sağlanmıyorsa `0` döndürür.

| Prototip | Ne yapar? |
|---|---|
| `int ft_isalpha(int c)` | `c` bir harf mi (`a`–`z` ya da `A`–`Z`) diye bakar |
| `int ft_isdigit(int c)` | `c` bir rakam mı (`0`–`9`) diye bakar |
| `int ft_isalnum(int c)` | `c` harf ya da rakam mı diye bakar |
| `int ft_isascii(int c)` | `c` ASCII tablosunda mı (0–127) diye bakar |
| `int ft_isprint(int c)` | `c` yazdırılabilir bir karakter mi (32–126, boşluk dahil) diye bakar |

#### Karakter dönüşümü

| Prototip | Ne yapar? | Ne döndürür? |
|---|---|---|
| `int ft_toupper(int c)` | Küçük harfi büyük harfe çevirir | Büyük harf; `c` küçük harf değilse `c`'nin kendisi |
| `int ft_tolower(int c)` | Büyük harfi küçük harfe çevirir | Küçük harf; `c` büyük harf değilse `c`'nin kendisi |

#### String

| Prototip | Ne yapar? | Ne döndürür? |
|---|---|---|
| `size_t ft_strlen(const char *s)` | String'in sonundaki `\0`'a kadar olan karakterleri sayar | Karakter sayısı (`\0` hariç) |
| `char *ft_strchr(const char *s, int c)` | `c` karakterini string'in başından itibaren arar. `c` `\0` ise sondaki `\0`'ı bulur | Karakterin ilk geçtiği yerin adresi; yoksa `NULL` |
| `char *ft_strrchr(const char *s, int c)` | `ft_strchr` ile aynı, ama son geçtiği yeri bulur | Karakterin son geçtiği yerin adresi; yoksa `NULL` |
| `int ft_strncmp(const char *s1, const char *s2, size_t n)` | İki string'in en fazla ilk `n` karakterini karşılaştırır. Karakterler `unsigned char` olarak karşılaştırılır | Eşitse `0`; değilse ilk farklı karakterlerin farkı (negatif ya da pozitif) |
| `char *ft_strnstr(const char *big, const char *little, size_t len)` | `big`'in ilk `len` karakteri içinde `little` string'ini arar | `little`'ın başladığı yerin adresi; bulunamazsa `NULL`; `little` boşsa `big` |
| `size_t ft_strlcpy(char *dst, const char *src, size_t size)` | `src`'yi `dst`'ye kopyalar; en fazla `size - 1` karakter yazar ve sonuna `\0` koyar | `src`'nin uzunluğu. Sonuç `size`'dan büyük ya da eşitse kopya kesilmiş demektir |
| `size_t ft_strlcat(char *dst, const char *src, size_t size)` | `src`'yi `dst`'nin sonuna ekler; toplam boyut `size`'ı aşmaz ve sonuna `\0` koyar | Oluşturmaya çalıştığı string'in uzunluğu (`dst` + `src`). `size`, `dst`'nin uzunluğundan küçükse `size + ft_strlen(src)` |
| `int ft_atoi(const char *nptr)` | String'i tam sayıya çevirir. Baştaki boşlukları atlar, tek bir `+` ya da `-` işaretini okur, sonra rakam olmayan ilk karaktere kadar devam eder | Okunan sayı; hiç rakam yoksa `0` |

#### Bellek

Bu fonksiyonlar string'lerle değil, ham byte'larla çalışır; `\0` görünce durmazlar, verilen byte sayısı kadar ilerlerler.

| Prototip | Ne yapar? | Ne döndürür? |
|---|---|---|
| `void *ft_memset(void *s, int c, size_t n)` | `s`'nin ilk `n` byte'ını `c` değeriyle doldurur | `s` |
| `void ft_bzero(void *s, size_t n)` | `s`'nin ilk `n` byte'ını sıfırlar | Yok |
| `void *ft_memcpy(void *dest, const void *src, size_t n)` | `src`'den `dest`'e `n` byte kopyalar. İki bölge çakışıyorsa sonuç tanımsızdır | `dest` |
| `void *ft_memmove(void *dest, const void *src, size_t n)` | `ft_memcpy` ile aynı işi yapar, ama bölgeler çakışsa bile doğru kopyalar (gerekirse sondan başa doğru kopyalar) | `dest` |
| `void *ft_memchr(const void *s, int c, size_t n)` | `s`'nin ilk `n` byte'ı içinde `c` byte'ını arar | Byte'ın ilk geçtiği yerin adresi; yoksa `NULL` |
| `int ft_memcmp(const void *s1, const void *s2, size_t n)` | İki bellek bölgesinin ilk `n` byte'ını karşılaştırır | Eşitse `0`; değilse ilk farklı byte'ların farkı |

#### Bellek ayırma

Bu iki fonksiyon `malloc` kullanır; döndürdükleri adres işi bitince `free` ile serbest bırakılmalıdır.

| Prototip | Ne yapar? | Ne döndürür? |
|---|---|---|
| `void *ft_calloc(size_t nmemb, size_t size)` | `nmemb` adet, her biri `size` byte olan eleman için bellek ayırır ve tamamını sıfırlar. `nmemb * size` taşarsa bellek ayırmaz | Ayrılan belleğin adresi; hata ya da taşma olursa `NULL` |
| `char *ft_strdup(const char *s)` | `s` için yeni bellek ayırıp string'i oraya kopyalar | Kopyanın adresi; bellek ayrılamazsa `NULL` |

### Part 2 – Ek fonksiyonlar

Libc'de bulunmayan ya da farklı biçimde bulunan yardımcı fonksiyonlardır.

#### Yeni string üretenler

Hepsi `malloc` ile yeni bellek ayırır; sonucu `free` etmek çağıranın işidir. Bellek ayrılamazsa `NULL` döndürürler.

| Prototip | Ne yapar? | Örnek |
|---|---|---|
| `char *ft_substr(char const *s, unsigned int start, size_t len)` | `s`'nin `start` indeksinden başlayan, en fazla `len` karakterlik parçasını döndürür. `start` string'in dışındaysa boş string döndürür | `ft_substr("merhaba", 3, 2)` → `"ha"` |
| `char *ft_strjoin(char const *s1, char const *s2)` | `s1` ile `s2`'yi art arda ekleyip yeni bir string oluşturur | `ft_strjoin("42", "kocaeli")` → `"42kocaeli"` |
| `char *ft_strtrim(char const *s1, char const *set)` | `s1`'in başından ve sonundan, `set` içinde geçen karakterleri atar. Ortadaki karakterlere dokunmaz | `ft_strtrim("xxa xbxx", "x")` → `"a xb"` |
| `char **ft_split(char const *s, char c)` | `s`'yi `c` ayracına göre parçalara böler. Sonuç, `NULL` ile biten bir string dizisidir. Art arda gelen ayraçlar boş parça üretmez | `ft_split("a,,b", ',')` → `{"a", "b", NULL}` |
| `char *ft_itoa(int n)` | Tam sayıyı string'e çevirir. Negatif sayıları ve `INT_MIN`'i de destekler | `ft_itoa(-42)` → `"-42"` |
| `char *ft_strmapi(char const *s, char (*f)(unsigned int, char))` | `s`'nin her karakterini indeksiyle birlikte `f`'ye verir; `f`'nin döndürdüğü karakterlerden yeni bir string oluşturur. `s` değişmez | `f` harfi büyütüyorsa `"abc"` → `"ABC"` |

#### Yerinde değiştiren

| Prototip | Ne yapar? |
|---|---|
| `void ft_striteri(char *s, void (*f)(unsigned int, char*))` | `s`'nin her karakterinin indeksini ve adresini `f`'ye verir. `f` adres aldığı için karakteri doğrudan değiştirebilir; yeni bellek ayrılmaz |

#### Dosya tanımlayıcısına yazanlar

`fd`, çıktının nereye gideceğini belirler: `1` standart çıktı, `2` standart hata, ya da `open` ile açılmış bir dosya. Hepsi `write` kullanır ve değer döndürmez.

| Prototip | Ne yapar? |
|---|---|
| `void ft_putchar_fd(char c, int fd)` | `c` karakterini yazar |
| `void ft_putstr_fd(char *s, int fd)` | `s` string'ini yazar |
| `void ft_putendl_fd(char *s, int fd)` | `s` string'ini ve ardından bir satır sonu (`\n`) yazar |
| `void ft_putnbr_fd(int n, int fd)` | `n` tam sayısını rakam rakam yazar. Negatif sayıları ve `INT_MIN`'i de destekler |

### Part 3 – Bağlı liste

Bu bölüm `libft.h` içinde tanımlı `t_list` yapısını kullanır. Her düğüm bir veri (`content`) ve bir sonraki düğümün adresini (`next`) tutar. Son düğümün `next` değeri `NULL`'dır; boş liste de `NULL` ile gösterilir.

```c
typedef struct s_list
{
	void			*content;
	struct s_list	*next;
}	t_list;
```

`content` bir `void *` olduğu için liste her türden veriyi tutabilir. Bu yüzden içeriği silmesi ya da değiştirmesi gereken fonksiyonlar, bu işi yapacak fonksiyonu (`del`, `f`) parametre olarak alır.

| Prototip | Ne yapar? | Ne döndürür? |
|---|---|---|
| `t_list *ft_lstnew(void *content)` | `malloc` ile yeni bir düğüm oluşturur; `content`'i verilen değere, `next`'i `NULL`'a ayarlar | Yeni düğüm; bellek ayrılamazsa `NULL` |
| `void ft_lstadd_front(t_list **lst, t_list *new)` | `new` düğümünü listenin başına ekler ve liste başını `new` yapar | Yok |
| `void ft_lstadd_back(t_list **lst, t_list *new)` | `new` düğümünü listenin sonuna ekler. Liste boşsa `new` liste başı olur | Yok |
| `unsigned int ft_lstsize(t_list *lst)` | Listedeki düğümleri sayar | Düğüm sayısı; boş liste için `0` |
| `t_list *ft_lstlast(t_list *lst)` | Listenin sonuna kadar ilerler | Son düğüm; liste boşsa `NULL` |
| `void ft_lstdelone(t_list *lst, void (*del)(void *))` | Tek bir düğümü siler: içeriğini `del` ile, düğümün kendisini `free` ile serbest bırakır. Sonraki düğümlere dokunmaz | Yok |
| `void ft_lstclear(t_list **lst, void (*del)(void *))` | Verilen düğümü ve ondan sonraki tüm düğümleri `del` ve `free` ile siler, sonra liste başını `NULL` yapar | Yok |
| `void ft_lstiter(t_list *lst, void (*f)(void *))` | Listeyi baştan sona gezer ve her düğümün içeriğine `f`'yi uygular | Yok |
| `t_list *ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))` | Her düğümün içeriğine `f`'yi uygular ve sonuçlardan yeni bir liste oluşturur; eski liste değişmez. Arada bellek ayrılamazsa o ana kadar oluşturduğu yeni listeyi `del` ile temizler | Yeni liste; hata olursa `NULL` |

## Instructions

### Derleme

Proje, intra'daki proje sayfasında verilen git deposundan çekilip derlenir. Depo adresini proje sayfasından kopyalayıp aşağıdaki `<intra_depo_adresi>` yerine yazın:

```sh
git clone <intra_depo_adresi> libft
cd libft
make
```

Bu komut klasörün kökünde `libft.a` dosyasını oluşturur. Dosyalar `cc` ile ve `-Wall -Wextra -Werror` bayraklarıyla derlenir.

| Komut | Ne yapar? |
|---|---|
| `make` ya da `make all` | Kütüphaneyi derler |
| `make clean` | `.o` dosyalarını siler |
| `make fclean` | `.o` dosyalarını ve `libft.a` dosyasını siler |
| `make re` | Her şeyi silip baştan derler |

### Kullanım

Kendi programınızda başlık dosyasını ekleyin:

```c
#include "libft.h"

int	main(void)
{
	char	**words;
	size_t	i;

	words = ft_split("merhaba dunya 42", ' ');
	if (!words)
		return (1);
	i = 0;
	while (words[i])
	{
		ft_putendl_fd(words[i], 1);
		free(words[i]);
		i++;
	}
	free(words);
	return (0);
}
```

Derlerken `libft.a` dosyasını programınıza bağlayın:

```sh
cc -Wall -Wextra -Werror main.c libft.a -o program
./program
```

## Resources

### Kaynaklar

- `man` sayfaları (`man strlcpy`, `man memmove`, `man calloc` gibi): Part 1 fonksiyonlarının beklenen davranışı için
- Projenin subject dosyası: Part 2 ve Part 3 fonksiyonlarının tanımları için
- [Linked List in C – GeeksforGeeks](https://www.geeksforgeeks.org/c/linked-list-in-c/): bağlı liste temelleri, Part 3 için
- [C Pointer to Pointer – W3Schools](https://www.w3schools.com/c/c_pointer_to_pointer.php): çift pointer mantığı, `ft_split`'in `char **` dönüş değeri ve `t_list **` parametreleri için

### Yapay zekâ kullanımı

Bu projede Claude (Anthropic) bir öğretmen ve test aracı olarak kullanıldı.

- **Kavram anlatımı:** Fonksiyonların mantığı, pointer'lar, `size_t` taşması, fonksiyon işaretçileri ve bağlı listeler kod verilmeden, benzetmelerle açıklandı.
- **Test ve hata ayıklama:** Yazdığım her fonksiyon libc karşılığıyla ya da beklenen sonuçlarla karşılaştırıldı; AddressSanitizer ve `leaks` ile bellek hataları kontrol edildi. Hatalar bana gösterildi, düzeltmeleri ben yaptım.
- **Norm ve git:** Norminette hatalarının anlamı ve git komutlarının ne yaptığı açıklandı; komutları kendim yazdım.
- **Doğrudan yardım alınan yerler:** `Makefile` içindeki bazı kurallar, `ft_itoa` ve `ft_lstmap` için boşluk doldurmalı iskeletler, `ft_lstadd_front` fonksiyonu, `libft.h` içindeki prototiplerin hizalanması ve bu README dosyası.

Diğer fonksiyonların tamamını kendim yazdım.
