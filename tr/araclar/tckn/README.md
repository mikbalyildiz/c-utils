# tckn

[English](../../../en/tools/tckn/README.md)

T.C. Kimlik numaralarını doğrular ve test verisi için geçerli numaralar
üretir. Tek bir C99 dosyası, bağımlılık yok.

## Derleme

```sh
make          # ya da: cc -std=c99 -O2 tckn.c -o tckn
make test
```

## Kullanım

```sh
$ ./tckn check 10000000146 12345678901
10000000146: geçerli
12345678901: geçersiz: 10. hane tutmuyor

$ ./tckn gen 3                   # test veritabanını doldurmak için rastgele geçerli numaralar
$ ./tckn check < numaralar.txt   # her satırda bir numara; örneğin Excel'den alınmış bir sütun
```

Tüm numaralar geçerliyse çıkış kodu 0, değilse 1 olur; böylece kabuk
betiklerinde rahatça kullanılır:

```sh
./tckn check "$TCNO" > /dev/null || echo "kimlik numarasını kontrol edin"
```

`TCKN_SEED` değişkenine bir sayı verirseniz her çalıştırmada aynı numaralar
üretilir, test verileriniz değişmez:

```sh
TCKN_SEED=42 ./tckn gen 100 > fixtures/tckn.txt
```

## Kontrol nasıl çalışır

İlk hane 0 olamaz; son iki hane ilk dokuz haneden hesaplanır:

```
d10 = ((d1 + d3 + d5 + d7 + d9) * 7 - (d2 + d4 + d6 + d8)) mod 10
d11 = (d1 + d2 + ... + d10) mod 10
```

Kontrolden geçen numara yalnızca doğru biçimlidir; o numaraya sahip bir
kişinin var olduğu anlamına gelmez. Üretilen numaraları asla gerçek bir
kimliğin yerine kullanmayın.
