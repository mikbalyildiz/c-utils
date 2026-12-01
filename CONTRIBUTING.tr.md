# Katkıda bulunma

[English](CONTRIBUTING.md) | **Türkçe**

c-utils projesini geliştirmek için zaman ayırdığınız için teşekkürler. Hata
bildirimleri, düzeltmeler ve yeni yardımcılar memnuniyetle karşılanır.

## Pull request açmadan önce

1. Küçük bir düzeltmeden büyük her şey için önce bir issue açın; API
   üzerinde birlikte karar verelim.
2. Derleyip testleri çalıştırın:

   ```sh
   make test        # tüm modüller, -Werror ve sanitizer'larla
   make example     # örnekleri derler ve çalıştırır
   ```

3. Public bir fonksiyon ekler ya da değiştirirseniz modülün README'sini
   (hem `README.md` hem `README.tr.md`) güncelleyin.

## Kod stili

- Yalnızca C99, derleyici eklentisi yok; derleme `-Wall -Wextra -Wpedantic -Werror` ile yapılır.
- Her public fonksiyonu başlık dosyasında belgeleyin: ne döndürdüğünü ve belleği kimin serbest bıraktığını yazın.
- Fonksiyon adlarını modül adıyla başlatın (`str_`, `vec_`, `log_`).
- Yeni kod, modülün `tests/` klasöründe testleriyle birlikte gelir.
- Biçimlendirme `.editorconfig` dosyasına uyar.

## Commit mesajları

Modül adını kapsam olarak kullanan
[Conventional Commits](https://www.conventionalcommits.org/tr/) biçimi;
örneğin `feat(strutil): add str_title_case` ya da
`fix(log): flush the file on shutdown`.
