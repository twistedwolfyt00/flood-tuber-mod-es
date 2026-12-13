[🇪🇸 Español](README.es.md) | [🇬🇧 English](README.md) | [🇹🇷 Türkçe](README.tr.md)

# Flood Tuber Mod ES - OBS Eklentisi (justflood yapımı Flood Tuber tabanlıdır)

**Flood Tuber Mod ES**, orijinal olarak **justflood** tarafından geliştirilen yerel OBS Studio eklentisi **Flood Tuber**'ın ücretsiz, düzenlenmiş ve genişletilmiş bir çatalıdır (*fork*).

* **Bu modun amacı:** Orijinal eklentinin hafif yapısını koruyarak tam İspanyolca dil desteği, güncellenmiş çoklu dil seçenekleri ve yeni boşta animasyon mekanikleri (konuşmuyorken hareket efektleri ve çoklu rastgele boşta aksiyon yuvaları) eklemektir.
* **Kullanılan temel sürüm:** **Flood Tuber v1.3.0+** tabanlıdır (OBS Studio 33.0.0 ve üzeri sürümlerle uyumludur; kaynak koddan derlendiğinde eski sürümlerde de çalışır).
* **Orijinal projeye destek:** Resmi standart sürümü arıyorsanız veya orijinal yapımcıya doğrudan destek olmak istiyorsanız **https://github.com/justflood/flood-tuber** deposunu ziyaret etmenizi ve yıldız vermenizi öneririz.
* **Şeffaflık ve güvenlik (%100 Açık Kaynak):** Bu eklenti tamamen virüs, izleyici veya zararlı kod içermez. Değiştirilen tüm kaynak kodlar, herhangi bir kullanıcının veya geliştiricinin kendi başına inceleyip derleyebilmesi için **GNU GPLv2** lisansı altında bu depoda açık olarak yayınlanmıştır. *(Not: Ücretli ticari dijital sertifikaya sahip olmayan topluluk tabanlı açık kaynak bir proje olduğu için Windows SmartScreen ilk çalıştırmada "Bilinmeyen Yayıncı" uyarısı gösterebilir; bu durum açık kaynak yazılımlar için tamamen normaldir).*

---

## Bu Sürümdeki Yenilikler (`flood-tuber-mod-es`)

* **🇪🇸 Tam İspanyolca ve Çoklu Dil Desteği:** Arayüz ve ipuçları tamamen İspanyolcaya (`es-ES.ini`) çevrildi; ayrıca İngilizce (`en-US.ini`), Fransızca (`fr-FR.ini`), Japonca (`ja-JP.ini`), Türkçe (`tr-TR.ini`) ve Çince (`zh-CN.ini`) dil dosyaları güncellendi.
* **💤 Boşta Hareket Efektleri (Idle Motion):** Avatar **konuşmuyorken** çalışacak bağımsız görsel efektleri (`Zıplama`, `Titreme`, `Salınım` veya `Yok`), hız (%) ve güç (px) ayarlarıyla birlikte yapılandırabilirsiniz.
* **🎲 Çoklu Rastgele Boşta Aksiyon Yuvaları (1–10):** Dinamik olarak 1'den 10'a kadar boşta aksiyon yuvası açabilirsiniz. Avatar ayarlanan rastgele sessizlik süresi (örneğin 3–5 saniye) boyunca konuşmadığında, yüklü yuvalardan birini rastgele seçer ve oynatır.
* **🎞️ Numaralı Görsel Dizisi Desteği:** Hareketli dosyalara (**GIF**, **WebP** ve **APNG**) ek olarak her aksiyon yuvası, ardışık numaralandırılmış görsel listelerini veya klasörlerini (örneğin `anim_01.png`, `anim_02.png`...) milisaniye cinsinden kare süresi ayarı ve otomatik döngü süresi hesaplamasıyla yüklemenize olanak tanır.
* **ℹ️ Dahili "Hakkında" Paneli:** OBS içindeki eklenti özelliklerinden orijinal `justflood` deposuna, bu depoya ve proje destek sayfasına doğrudan erişim sağlar.

---

## Temel Özellikler

* **🎙️ Sese Duyarlı:** Mikrofonunuz için ayarlanan ses eşiğine (dB) ve bırakma gecikmesine göre Bekleme (*Idle*) ve Konuşma (*Talking*) durumları arasında otomatik geçiş yapar.
* **🖼️ 3-Kare Konuşma Animasyonu + Göz Kırpma:** Doğal dudak senkronizasyonu için `Talk A`, `Talk B` ve `Talk C` karelerinin yanı sıra kapalı göz varyasyonlarını (`talk_a_blink.png` vb.) destekler.
* **📚 Avatar Kütüphanesi ve Kısayollar (Hotkeys):** Tek tıkla veya OBS kısayol tuşlarıyla **10 adede kadar hızlı avatar yuvasını** (görseller + `settings.ini` ayarları) kaydedin, yükleyin ve değiştirin.
* **👀 Otomatik Göz Kırpma:** Ayarlanabilir rastgele minimum/maksimum aralıklar ve kırpma süresi sunar.
* **🌊 Bağımsız Hareket Efektleri (Konuşma ve Boşta):**
  * **Titreme (Shake):** Dinamik titreşim.
  * **Zıplama (Bounce):** Yumuşak dikey zıplama.
  * **Salınım (Oscillating):** Akıcı sinüs dalgası hareketi.
  * **Yok (None):** Sabit avatar.
* **🎞️ Akıllı Format Algılama:** **PNG**, **APNG**, **WebP**, **GIF**, **JPG**, **BMP**, **TGA** ve **Görsel Dizilerini** destekler; dosya uzantısı yanlış adlandırılmış olsa bile gerçek animasyonları otomatik algılar.
* **📐 Boyut Sabitleme ve Aynalama Modu:** Avatarlar arasında geçiş yaparken ekrandaki boyutun aynı kalması için ortak bir referans yüksekliği belirlemenize ve tek kutucukla yatay olarak çevirmenize olanak tanır.
## OBS'de Hızlı Kullanım

1. Sahnenize yeni bir **Flood Tuber Avatarı** kaynağı ekleyin.
2. **Ses Kaynağı** altından mikrofonunuzu seçin ve **Aktivasyon Eşiği (dB)** ayarını yapın.
3. Kütüphaneden bir avatar yükleyin veya görsellerinizi manuel olarak seçin (`idle.png` zorunludur).
4. **Konuşma Hareketi**, **Boşta Hareket** ve **Boşta Aksiyon Yuvaları (1–10)** ayarlarını yapılandırın.

## Kendi Avatarlarınızı Oluşturma

* **Web Aracı:** Dosya adı hataları olmadan `.zip` paketinizi oluşturmak için Mardios Lambda'nın [Package Builder](https://github.com/justflood/flood-tuber) aracını kullanın.
* **Manuel Klasör:** `avatars/` içinde `idle.png`, `talk_a.png` (`_b`, `_c`), `blink.png` ve `action.png` (`action_2.png` – `action_10.png`) dosyalarını içeren bir alt klasör oluşturun.

## Projeyi Destekle (Bağış)

Bu eklenti tamamen ücretsiz ve açık kaynaklıdır. Bu geliştirmeleri faydalı buluyorsanız ve devam eden geliştirme sürecine destek olmak isterseniz:

* **StreamElements üzerinden bağış yapın:** https://streamelements.com/twistedwolfyt00-f4f00/tip

## Katkıda Bulunanlar ve Lisans

* **Orijinal Yapımcı:** justflood — https://github.com/justflood/flood-tuber
* **Düzenleme (`flood-tuber-mod-es`):** twistedwolfyt00 — https://github.com/twistedwolfyt00/flood-tuber-mod-es

**GNU General Public License v2.0 (GPLv2)** lisansı altında dağıtılan türev bir çalışmadır. Ayrıntılar için `LICENSE` dosyasına bakın.
